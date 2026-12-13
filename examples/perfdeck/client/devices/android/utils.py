from __future__ import annotations

import os
import re
import socket
import stat
import subprocess
import time
from pathlib import Path
from typing import Any
from log import log, log_detail
from notification import StatusLevel, notify

CREATION_FLAGS = subprocess.CREATE_NO_WINDOW if hasattr(subprocess, "CREATE_NO_WINDOW") else 0

# ADB 服务默认端口
ADB_SERVER_PORT = 5037


# 检查本机 ADB 服务是否已在运行（尝试连接 5037 端口）
def _is_adb_server_running() -> bool:
    try:
        with socket.create_connection(("127.0.0.1", ADB_SERVER_PORT), timeout=1.0):
            pass
        return True
    except (socket.error, OSError):
        return False


def _adb_binary_name() -> str:
    return "adb.exe" if os.name == "nt" else "adb"


def _ensure_executable(path: Path) -> None:
    if os.name == "nt":
        return
    try:
        mode = path.stat().st_mode
        if mode & stat.S_IXUSR:
            return
        path.chmod(mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
    except OSError:
        pass


def _bundled_adb_candidates() -> list[Path]:
    from paths import deps_dir, host_platform_tag

    deps = deps_dir()
    name = _adb_binary_name()
    return [
        deps / "adb" / host_platform_tag() / name,
        deps / "adb" / name,
        deps / name,
    ]


# 若 ADB 服务未运行，则启动（优先 deps 下当前平台的 adb）
def start_adb_server_if_needed() -> None:
    if _is_adb_server_running():
        return
    try:
        subprocess.run(
            [get_adb_exe(), "start-server"],
            timeout=10,
            capture_output=True,
            creationflags=CREATION_FLAGS,
        )
    except Exception:
        pass


# 确保 libs 在 sys.path 中
def _ensure_libs_in_path() -> None:
    try:
        from paths import setup_libs_path
        setup_libs_path()
    except Exception:
        pass


# 获取 ppadb Client
def get_ppadb_client() -> Any:
    _ensure_libs_in_path()
    try:
        from ppadb.client import Client as AdbClient
        return AdbClient(host="127.0.0.1", port=ADB_SERVER_PORT)
    except ImportError:
        return None


# 返回 adb 可执行文件路径（优先 deps/adb/<os>/，否则 PATH）
def get_adb_exe() -> str:
    try:
        for adb in _bundled_adb_candidates():
            if adb.is_file():
                _ensure_executable(adb)
                return str(adb)
    except Exception:
        pass
    return "adb"


def run_adb(
    *args: str | int,
    capture_output: bool = True,
    text: bool = False,
    timeout: int = 15,
) -> subprocess.CompletedProcess[Any]:
    adb = get_adb_exe()
    cmd = [adb] + [str(a) for a in args]
    result = subprocess.run(
        cmd,
        capture_output=capture_output,
        text=text,
        timeout=timeout,
        creationflags=CREATION_FLAGS,
    )
    return result

_WIFI_SERIAL_RE = re.compile(r"^\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}:\d{1,5}$")
_READY_ADB_STATE = "device"


def parse_adb_devices_output(text: str) -> list[tuple[str, str]]:
    """解析 ``adb devices`` 文本，返回 (serial, state)，不访问设备。"""
    rows: list[tuple[str, str]] = []
    for raw_line in (text or "").splitlines():
        line = raw_line.strip()
        if not line or line.startswith("List of devices"):
            continue
        parts = line.split()
        if len(parts) >= 2:
            rows.append((parts[0], parts[1]))
    return rows


def iter_adb_device_states() -> list[tuple[str, str]]:
    """读取当前 adb 设备及状态。offline/unauthorized 也会返回，但不会对设备发命令。"""
    try:
        result = run_adb("devices", text=True)
    except Exception:
        return []
    return parse_adb_devices_output(f"{result.stdout or ''}\n{result.stderr or ''}")


def list_ready_adb_serials() -> list[str]:
    return [serial for serial, state in iter_adb_device_states() if state == _READY_ADB_STATE]


# 列举 adb devices 下的设备序列号列表。
# usb 连接时格式为 serial_number；远程连接时格式为 ip:port。
# 默认只返回 state=device 的条目，避免对 offline/unauthorized 调 get-serialno。
def list_adb_device_serials(client: Any, *, ready_only: bool = True) -> list[str]:
    del client  # 保留签名兼容旧调用，状态以 adb devices 为准
    if ready_only:
        return list_ready_adb_serials()
    return [serial for serial, _state in iter_adb_device_states()]


def _device_adb_serial(device: Any) -> str:
    serial = getattr(device, "serial", None)
    if serial:
        return str(serial)
    return str(device.get_serial_no())


def is_wifi_serial(serial: str | None) -> bool:
    return bool(serial) and _WIFI_SERIAL_RE.match(str(serial)) is not None


# 根据设备序列号判断设备是否为 WiFi 连接
# 远程连接时，设备序列号格式为 ip:port
def is_device_wifi_connected(device: Any) -> bool:
    return is_wifi_serial(_device_adb_serial(device))

# 根据设备属性获取设备序列号
# 优先获取 ro.serialno，如果为空，则获取 ro.boot.serialno
def get_device_serial_no_from_properties(device: Any) -> str:
    serialno = device.get_properties().get("ro.serialno")
    if serialno is None or serialno == "":
        return device.get_properties().get("ro.boot.serialno")
    return serialno

# 在指定设备上执行 shell 命令，返回 stdout 内容
def shell(adapter: Any, cmd: str) -> str:
    result = adapter._device.shell(cmd)
    log_detail(adapter._case_name, adapter._device_id, f"shell: {{{cmd}}} result: {result}")
    return result

def is_package_installed(adapter: Any, package_name: str) -> bool:
    result = adapter._device.is_installed(package_name)
    log_detail(adapter._case_name, adapter._device_id, f"is_installed {package_name} result: {result}")
    return result

def get_package_version_name(adapter: Any, package_name: str) -> str:
    result = adapter._device.get_package_version_name(package_name)
    log_detail(adapter._case_name, adapter._device_id, f"get_package_version_name {package_name} result: {result}")
    return result

# 将本地文件推送到设备
def push(adapter: Any, local_path: str, remote_path: str, timeout: int = 60) -> None:
    result = adapter._device.push(local_path, remote_path)
    log_detail(adapter._case_name, adapter._device_id, f"push {local_path} {remote_path} result: {result}")
    return result

# 在设备上安装 APK
def install_apk(adapter: Any, apk_path: str, reinstall: bool = True, timeout: int = 120) -> None:
    result = adapter._device.install(apk_path)
    log_detail(adapter._case_name, adapter._device_id, f"install {apk_path} result: {result}")
    return result

def _device_shell_ok(device: Any) -> bool:
    try:
        out = device.shell("echo perfdeck_ping")
        return "perfdeck_ping" in str(out or "")
    except Exception:
        return False


# 在设备上开启 adb-over-TCP，监听指定端口（如 6666）
def set_device_tcpip(adapter: Any, port: int = 6666) -> None:
    serial = _device_adb_serial(adapter._device)
    run_adb("-s", serial, "tcpip", str(port), capture_output=False, text=True)
    log_detail(adapter._case_name, adapter._device_id, f"adb -s {serial} tcpip {port}")
    # adbd 切到 TCP 后，部分机型 USB 序号会直接消失，不能当成初始化失败。
    if not sleep_until_device_available(adapter, timeout=8.0, raise_on_timeout=False):
        log_detail(
            adapter._case_name,
            adapter._device_id,
            "tcpip 后 USB 未恢复，继续通过 WiFi 连接",
        )

# 通过 adb shell ifconfig wlan0 获取设备 WiFi IPv4
def get_device_wifi_ip_ifconfig(adapter: Any) -> str | None:
    deadline = time.monotonic() + 10.0
    while time.monotonic() < deadline:
        try:
            out = shell(adapter, "ifconfig wlan0 2>/dev/null")
            if out:
                m = re.search(r"inet\s+(?:addr:)?(\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3})", out)
                if m:
                    return m.group(1)
        except Exception:
            pass
        time.sleep(0.5)
    return None

# 端口映射：host local_spec -> device remote_spec（如 host:6100 -> device:7100）
def device_forward(adapter: Any, local_spec: str, remote_spec: str) -> None:
    adapter._device.forward(local_spec, remote_spec)
    sleep_until_device_available(adapter)
    log_detail(adapter._case_name, adapter._device_id, f"forward {local_spec} {remote_spec}")

def _usb_transport_present(device_id: str) -> bool:
    """USB 传输仍在且可用。offline/unauthorized/消失都视为已断开。"""
    for serial, state in iter_adb_device_states():
        if serial == device_id and state == _READY_ADB_STATE:
            return True
    return False


# 轮询 adb devices，直到 USB 序列号不再处于 device 状态（拔线或掉成 offline）
def wait_for_device_disconnect(
    adapter: Any,
    poll_interval: float = 1.0,
    timeout: float = 60.0,
) -> None:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if not _usb_transport_present(adapter._device_id):
            return
        time.sleep(poll_interval)
    msg = (
        f"在 {timeout:.0f} 秒内未检测到设备 {adapter._device_id} 断开 USB，请拔掉数据线后重试"
    )
    log_detail(adapter._case_name, adapter._device_id, msg)
    notify(StatusLevel.ERROR, msg)
    raise RuntimeError(msg)


def sleep_until_device_available(
    adapter: Any,
    timeout: float = 20.0,
    poll_interval: float = 1,
    *,
    raise_on_timeout: bool = True,
) -> bool:
    log_detail(adapter._case_name, adapter._device_id, "耗时操作，稍等...")
    serial = _device_adb_serial(adapter._device)
    deadline = time.monotonic() + timeout
    unauthorized_notified = False
    while time.monotonic() < deadline:
        state = dict(iter_adb_device_states()).get(serial)
        if state == "unauthorized" and not unauthorized_notified:
            notify(StatusLevel.INFO, "请在手机上确认 USB 调试授权", auto_clear_ms=10000)
            unauthorized_notified = True
        if state == _READY_ADB_STATE:
            client = getattr(adapter, "_client", None)
            if client is not None:
                refreshed = client.device(serial)
                if refreshed is not None:
                    adapter._device = refreshed
            if _device_shell_ok(adapter._device):
                return True
        time.sleep(poll_interval)
    msg = f"设备在 {timeout:.0f} 秒内未恢复可用状态"
    log_detail(adapter._case_name, adapter._device_id, msg)
    if raise_on_timeout:
        raise RuntimeError(msg)
    return False


def _wait_serial_ready(serial: str, timeout: float = 10.0) -> bool:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if dict(iter_adb_device_states()).get(serial) == _READY_ADB_STATE:
            return True
        time.sleep(0.4)
    return False


# 执行 adb connect <ip>:<port>，并检查设备是否出现在 adb devices 中
def connect_device_tcp(adapter: Any, ip: str, port: int = 6666) -> bool:
    serial = f"{ip}:{int(port)}"
    connected = False
    try:
        connected = bool(adapter._client.remote_connect(ip, int(port)))
    except Exception:
        connected = False
    if not connected:
        result = run_adb("connect", serial, text=True)
        out = f"{result.stdout or ''} {result.stderr or ''}".lower()
        connected = "connected" in out and "unable" not in out and "failed" not in out
        log_detail(adapter._case_name, adapter._device_id, f"adb connect {serial}")
    if not connected:
        return False
    return _wait_serial_ready(serial)


def bind_wifi_device(adapter: Any, ip: str, port: int) -> bool:
    """adb connect 成功后把 adapter._device 切到 ip:port。"""
    if not connect_device_tcp(adapter, ip, port):
        return False
    serial = f"{ip}:{int(port)}"
    new_device = adapter._client.device(serial)
    if new_device is None:
        log_detail(adapter._case_name, adapter._device_id, f"adb connect 后未找到设备 {serial}")
        return False
    adapter._device = new_device
    adapter._is_wifi_connected = True
    return True


def ensure_wifi_adb_alive(adapter: Any) -> bool:
    """WiFi ADB 掉线时重新 adb connect，并刷新 adapter._device。"""
    device = adapter._device
    if device is None:
        return False
    serial = _device_adb_serial(device)
    if not is_wifi_serial(serial):
        return True
    if dict(iter_adb_device_states()).get(serial) == _READY_ADB_STATE and _device_shell_ok(device):
        return True
    ip, _, port_s = serial.partition(":")
    log_detail(adapter._case_name, adapter._device_id, f"WiFi ADB 已断开，尝试重连 {serial}")
    return bind_wifi_device(adapter, ip, int(port_s))

def get_android_sdk_version(adapter: Any) -> int:
    return int(adapter._device.get_properties().get("ro.build.version.sdk"))


def _gpu_renderer_from_gles_line(line: str) -> str | None:
    if "GLES:" not in line:
        return None
    first = line.find(",")
    if first < 0:
        return None
    start = first + 1
    while start < len(line) and line[start].isspace():
        start += 1
    second = line.find(",", start)
    if second < 0 or second <= start:
        return None
    end = second
    while end > start and line[end - 1].isspace():
        end -= 1
    if end <= start:
        return None
    return line[start:end]


# 通过 dumpsys SurfaceFlinger 中 GLES 行截取 GPU 型号（第一个逗号到第二个逗号之间）
def get_gpu_model(adapter: Any) -> str | None:
    try:
        out = shell(adapter, "dumpsys SurfaceFlinger | grep GLES")
    except Exception as e:
        log_detail(adapter._case_name, adapter._device_id, f"get_gpu_model shell failed: {e}")
        return None
    for line in out.splitlines():
        if "GLES:" in line:
            info = _gpu_renderer_from_gles_line(line)
            log_detail(adapter._case_name, adapter._device_id, f"GPU GLES: {line.strip()}")
            if info:
                log_detail(adapter._case_name, adapter._device_id, f"GPU model: {info}")
            return info
    log_detail(adapter._case_name, adapter._device_id, "get_gpu_model: no GLES line in dumpsys SurfaceFlinger")
    return None


# 查询 forward 列表，返回 设备ID -> 本地 tcp 端口列表。
# 若指定 remote_port，则仅返回远端为该端口的映射；否则返回所有映射。
def list_forward_device_ports(client: Any, remote_port: int | None = None) -> dict[str, list[int]]:
    result: dict[str, list[int]] = {}
    if client is None:
        return result
    try:
        # ppadb Client.list_forward() 典型结构：
        # {
        #   "<serial>": {"tcp:10001": "tcp:9999", ...},
        #   ...
        # }
        raw = client.list_forward()
    except Exception as e:
        log(f"查询 forward 列表失败: {e}")
        return result

    if not isinstance(raw, dict):
        return result

    expected_remote = f"tcp:{remote_port}" if remote_port is not None else None

    for serial, mapping in raw.items():
        if not isinstance(serial, str) or not isinstance(mapping, dict):
            continue
        ports: list[int] = []
        for local_spec, remote_spec in mapping.items():
            if not isinstance(local_spec, str):
                continue
            if expected_remote is not None and remote_spec != expected_remote:
                continue
            m = re.fullmatch(r"tcp:(\d+)", local_spec)
            if not m:
                continue
            p = int(m.group(1))
            if p not in ports:
                ports.append(p)
        if ports:
            result[serial] = ports

    return result

# 确保当前设备存在到指定远端端口的 forward 映射，并返回本地端口
# 若当前设备已存在 local->remote_port 映射，直接复用；
# 否则收集已占用本地端口，在 [local_port_start, local_port_end] 里依次尝试；
# 若某端口 forward 失败（如端口占用），继续尝试下一个。
def _kill_device_forward(adapter: Any, local_port: int) -> None:
    local_spec = f"tcp:{int(local_port)}"
    try:
        adapter._device.killforward(local_spec)
        log_detail(adapter._case_name, adapter._device_id, f"移除端口映射: {local_spec}")
    except Exception as e:
        log_detail(adapter._case_name, adapter._device_id, f"移除端口映射失败: {local_spec}, reason={e}")


def ensure_device_forward_port(
    adapter: Any,
    *,
    remote_port: int,
    local_port_start: int,
    local_port_end: int,
    recreate: bool = False,
) -> int:
    if local_port_start > local_port_end:
        raise ValueError("local_port_start 不能大于 local_port_end")

    serial = _device_adb_serial(adapter._device)
    remote_spec = f"tcp:{int(remote_port)}"

    ports_by_device = list_forward_device_ports(adapter._client, remote_port=remote_port)
    existing_local_ports = ports_by_device.get(serial, [])
    if existing_local_ports and recreate:
        for local_port in existing_local_ports:
            _kill_device_forward(adapter, local_port)
        existing_local_ports = []
    if existing_local_ports:
        chosen = min(existing_local_ports)
        adapter._host_forward_port = chosen
        log_detail(adapter._case_name, adapter._device_id, f"复用已有端口映射: tcp:{chosen} -> {remote_spec}")
        return chosen

    # 收集全局已占用的本地 tcp 端口（包含所有远端的映射，避免端口冲突）
    all_ports_by_device = list_forward_device_ports(adapter._client)
    occupied_local_ports: set[int] = set()
    for ports in all_ports_by_device.values():
        occupied_local_ports.update(ports)

    # 在端口范围里依次尝试新建映射
    for local_port in range(int(local_port_start), int(local_port_end) + 1):
        if local_port in occupied_local_ports:
            continue
        local_spec = f"tcp:{local_port}"
        try:
            device_forward(adapter, local_spec, remote_spec)
            adapter._host_forward_port = local_port
            log_detail(adapter._case_name, adapter._device_id, f"新建端口映射成功: {local_spec} -> {remote_spec}")
            return local_port
        except Exception as e:
            log_detail(
                adapter._case_name,
                adapter._device_id,
                f"端口映射失败，尝试下一个端口: {local_spec} -> {remote_spec}, reason={e}",
            )
            continue

    raise RuntimeError(
        f"无法为设备 {serial} 建立端口映射，范围 {local_port_start}-{local_port_end} 均不可用"
    )


def start_foreground_service(adapter: Any, service_name: str) -> None:
    sdk_version = get_android_sdk_version(adapter)
    if sdk_version >= 26:
        shell(adapter, f"am start-foreground-service -n {service_name}")
    else:
        shell(adapter, f"am startservice -n {service_name}")