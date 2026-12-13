from __future__ import annotations

import socket
import time
from typing import TYPE_CHECKING, Any

from test_spec import TestMode
from log import log_detail, log_daemon
from notification import StatusLevel, notify

from . import utils
from protocol_util import MSG_VERSION_CHECK_REQ, MSG_VERSION_CHECK_RSP, read_frame, send_packet, recv_until_expected
from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2

if TYPE_CHECKING:
    from .adapter import AndroidAdapter

# 每次修改需要发布的 daemon 需要在 HappyAndroidDaemon/constants.h 中修改 kDaemonVersion，并同步修改 PERFDECK_DAEMON_VERSION，防止不主动更新 daemon
PERFDECK_DAEMON_VERSION = "1.10"
REMOTE_DAEMON_PATH = "/data/local/tmp/perfdeck_daemon"
REMOTE_START_SH_PATH = "/data/local/tmp/start_perfdeck_daemon.sh"
REMOTE_DEX_PATH = "/data/local/tmp/happy_perf.dex"

DEFAULT_TCPIP_PORT = 5555


def init_android_device(adapter: "AndroidAdapter") -> None:

    notify(StatusLevel.INFO, "开始初始化设备，请稍等...", auto_clear_ms=0)

    from paths import deps_dir
    case_name = adapter._case_name
    device_id = adapter._device_id

    # 检查 daemon 是否在运行，运行则做版本检查，不匹配则退出当前 daemon
    out = utils.shell(adapter, "pgrep -f perfdeck_daemon")
    daemon_running = bool(out)
    if daemon_running:
        # 版本检查前先做端口映射，确保本地可连到设备 daemon
        utils.ensure_device_forward_port(
            adapter,
            remote_port=adapter._device_daemon_port,
            local_port_start=adapter._forward_local_port_start,
            local_port_end=adapter._forward_local_port_end,
        )
        runtime_version = _query_daemon_version(adapter)
        if runtime_version != PERFDECK_DAEMON_VERSION:
            log_detail(
                case_name,
                device_id,
                f"daemon 版本异常（当前: {runtime_version or '无响应'}，期望: {PERFDECK_DAEMON_VERSION}），准备重启 daemon",
            )
            _kill_daemon_process(adapter, out)
            daemon_running = False
        else:
            log_detail(case_name, device_id, f"daemon 已运行，版本: {runtime_version}")
    
    # 未运行则推送 daemon 与启动脚本
    if not daemon_running:
        device_abi = None
        abilist = adapter._device.get_properties().get("ro.product.cpu.abilist")
        if abilist is None:
            msg = "无法获取设备 ABI 列表，请确认设备已连接 USB 并重新尝试"
            log_detail(case_name, device_id, msg)
            raise RuntimeError(msg)
        else:
            if "arm64-v8a" in abilist:
                device_abi = "arm64-v8a"
            elif "armeabi-v7a" in abilist:
                device_abi = "armeabi-v7a"
            else:
                msg = f"暂不支持的设备 ABI: {abilist}"
                log_detail(case_name, device_id, msg)
                raise RuntimeError(msg)

        daemon_dir = deps_dir() / "daemon" / device_abi
        sh_dir = deps_dir() / "daemon"
        local_daemon = daemon_dir / "perfdeck_daemon"
        local_start_sh = sh_dir / "start_perfdeck_daemon.sh"
        if not local_daemon.is_file():
            raise FileNotFoundError(
                f"未找到 {local_daemon}，请先执行 HappyAndroidDaemon/build.bat 生成"
            )
        if not local_start_sh.is_file():
            raise FileNotFoundError(
                f"未找到 {local_start_sh}，请确认启动脚本在 client/deps/daemon 下"
            )
        utils.push(adapter, str(local_daemon), REMOTE_DAEMON_PATH)
        utils.push(adapter, str(local_start_sh), REMOTE_START_SH_PATH)
        utils.shell(adapter, f"chmod +x {REMOTE_START_SH_PATH}")
        log_detail(case_name, device_id, "推送 daemon 成功")

    # dex 由 daemon 通过 app_process 启动，不依赖 APK。
    if ensure_perfdeck_dex(adapter):
        log_detail(case_name, device_id, "推送 dex 成功")
    else:
        raise RuntimeError("未找到 dex 文件，PerfDeck 无法提供内存和功耗数据")

    # 测试模式为 WiFi 且当前 adb 仍是 USB：tcpip、先连 WiFi、再等拔线。
    # 以 adb serial 是否为 ip:port 为准，不能看 _is_wifi_connected（假“远程连接”入口会误标）。
    reset_connect_mode = False
    if adapter._test_mode == TestMode.WIFI and not utils.is_device_wifi_connected(adapter._device):
        reset_connect_mode = True
        # tcpip 会重启 adbd，USB 可能立刻消失，IP 必须先在 USB 上取到。
        device_ip = utils.get_device_wifi_ip_ifconfig(adapter)
        if not device_ip:
            msg = "无法解析设备 IP（请确认设备已连 WiFi）。"
            log_detail(case_name, device_id, msg)
            raise RuntimeError(msg)
        utils.set_device_tcpip(adapter, DEFAULT_TCPIP_PORT)
        # 先在 USB 还在时 connect，拔线后部分机型 tcpip 监听会掉，后面再保活一次。
        if utils.bind_wifi_device(adapter, device_ip, DEFAULT_TCPIP_PORT):
            log_detail(case_name, device_id, f"已通过 WiFi 连接设备 {device_ip}:{DEFAULT_TCPIP_PORT}")
        else:
            log_detail(case_name, device_id, "USB 仍连接时 adb connect 未成功，将在拔线后重试")
        msg = "等待设备断开 USB..."
        log_detail(case_name, device_id, msg)
        notify(StatusLevel.INFO, msg, auto_clear_ms=0)
        utils.wait_for_device_disconnect(adapter)
        if not utils.is_device_wifi_connected(adapter._device) or not utils.ensure_wifi_adb_alive(adapter):
            if not utils.bind_wifi_device(adapter, device_ip, DEFAULT_TCPIP_PORT):
                msg = "adb connect 失败，WiFi 模式需要设备与电脑在同一局域网，请检查后重试。"
                log_detail(case_name, device_id, msg)
                raise RuntimeError(msg)
            log_detail(case_name, device_id, f"已通过 WiFi 连接设备 {device_ip}:{DEFAULT_TCPIP_PORT}")

    # 启动 daemon 和 app
    if not daemon_running or reset_connect_mode:
        utils.shell(adapter, f"sh {REMOTE_START_SH_PATH}")
        time.sleep(1)
        log_detail(case_name, device_id, "启动 daemon 成功")
    
    # 端口映射
    utils.ensure_device_forward_port(
        adapter,
        remote_port=adapter._device_daemon_port,
        local_port_start=adapter._forward_local_port_start,
        local_port_end=adapter._forward_local_port_end,
    )
    log_detail(case_name, device_id, "端口映射成功")

    notify(StatusLevel.INFO, "设备初始化完成")


def ensure_perfdeck_dex(adapter: "AndroidAdapter") -> bool:
    """覆盖推送本机 perfdeck.dex，供 Memory/Power 和应用列表共用。"""
    from paths import deps_dir

    local_dex = deps_dir() / "dex" / "perfdeck.dex"
    if not local_dex.is_file():
        return False
    utils.push(adapter, str(local_dex), REMOTE_DEX_PATH)
    utils.shell(adapter, f"chmod +x {REMOTE_DEX_PATH}")
    return True


def _query_daemon_version(adapter: "AndroidAdapter") -> str | None:
    host = "127.0.0.1"
    port = adapter._host_forward_port
    try:
        with socket.create_connection((host, port), timeout=2.0) as sock:
            sock.settimeout(2.0)
            req = perfdeck_pb2.VersionCheckReq()
            send_packet(sock, MSG_VERSION_CHECK_REQ, req.SerializeToString())
            response = recv_until_expected(
                sock,
                MSG_VERSION_CHECK_RSP,
                lambda level, text: log_daemon(adapter._device_id, level, text),
            )
            if response is None:
                return None
            rsp = perfdeck_pb2.VersionCheckRsp()
            rsp.ParseFromString(response)
            if not rsp.HasField("version"):
                return None
            return rsp.version.version
    except OSError:
        return None


def _kill_daemon_process(adapter: "AndroidAdapter", pgrep_output: str) -> None:
    pids = [line.strip() for line in pgrep_output.splitlines() if line.strip().isdigit()]
    for pid in pids:
        utils.shell(adapter, f"kill -9 {pid}")