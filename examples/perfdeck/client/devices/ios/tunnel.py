"""HappyIOSTunnel 进程管理 — 检测/启动/通信"""

from __future__ import annotations

import os
import shutil
import stat
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import requests

from log import log
from notification import notify, StatusLevel
from paths import deps_dir, host_platform_tag

TUNNELD_URL = "http://127.0.0.1:49151"
_TUNNEL_BIN_STEM = "HappyIOSTunnel"
_OTHER_PLATFORM_DIRS = frozenset({"windows", "linux", "darwin"})

_TUNNEL_PERSISTENT_DIR = Path(tempfile.gettempdir()) / "HappyIOSTunnel"


def _tunnel_binary_names() -> tuple[str, ...]:
    # 只接受当前宿主可执行的文件名，避免 Mac 误命中仓库里的 HappyIOSTunnel.exe。
    if os.name == "nt":
        return (f"{_TUNNEL_BIN_STEM}.exe",)
    return (_TUNNEL_BIN_STEM,)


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


_tunnel_probe_logged = False


def _tunnel_candidates() -> list[Path]:
    tunnel_root = deps_dir() / "tunnel"
    names = _tunnel_binary_names()
    return [
        *(tunnel_root / host_platform_tag() / name for name in names),
        *(tunnel_root / name for name in names),
    ]


def log_tunnel_binary_probe() -> Path | None:
    """打印 HappyIOSTunnel 的查找路径与命中结果（进程内只打一次）。"""
    global _tunnel_probe_logged
    candidates = _tunnel_candidates()
    found = next((path for path in candidates if path.is_file()), None)
    if _tunnel_probe_logged:
        return found
    _tunnel_probe_logged = True
    tag = host_platform_tag()
    expected = deps_dir() / "tunnel" / tag / _tunnel_binary_names()[0]
    log(
        f"HappyIOSTunnel 查找: platform={tag} "
        f"sys.platform={sys.platform} deps={deps_dir()}"
    )
    for path in candidates:
        state = "OK" if path.is_file() else "MISS"
        log(f"  [{state}] {path}")
    if found is None:
        log(f"HappyIOSTunnel 未找到，Mac 期望: {expected}")
    else:
        log(f"HappyIOSTunnel 命中: {found}")
    return found


def find_tunnel_binary() -> Path | None:
    """查找当前宿主平台的 HappyIOSTunnel。优先 deps/tunnel/<os>/，兼容旧的扁平路径。"""
    return log_tunnel_binary_probe()


def find_tunnel_exe() -> Path | None:
    """兼容旧名，等价于 find_tunnel_binary()。"""
    return find_tunnel_binary()


def _prepare_tunnel_binary() -> Path | None:
    """将 tunnel 二进制（及同目录文件）复制到持久化临时目录，避免锁定 _MEI。"""
    src_exe = find_tunnel_binary()
    if src_exe is None:
        return None

    dst_dir = _TUNNEL_PERSISTENT_DIR
    dst_exe = dst_dir / src_exe.name

    if dst_exe.is_file() and dst_exe.stat().st_size == src_exe.stat().st_size:
        _ensure_executable(dst_exe)
        return dst_exe

    if dst_dir.exists():
        shutil.rmtree(dst_dir, ignore_errors=True)
    dst_dir.mkdir(parents=True, exist_ok=True)

    for item in src_exe.parent.iterdir():
        if item.name in _OTHER_PLATFORM_DIRS:
            continue
        dest_item = dst_dir / item.name
        if item.is_dir():
            shutil.copytree(str(item), str(dest_item))
        else:
            shutil.copy2(str(item), str(dest_item))

    _ensure_executable(dst_exe)
    return dst_exe if dst_exe.is_file() else None


def is_tunnel_running() -> bool:
    """检查 tunneld HTTP 服务是否在线"""
    try:
        resp = requests.get(TUNNELD_URL, timeout=2)
        return resp.status_code == 200
    except Exception:
        return False


def get_tunnel_devices() -> dict:
    """查询已建立隧道的设备列表"""
    try:
        resp = requests.get(TUNNELD_URL, timeout=3)
        return resp.json()
    except Exception:
        return {}


def _device_in_tunnels(device_id: str, tunnels: dict | None) -> bool:
    from .direct import normalize_udid

    if not device_id:
        return True
    target = normalize_udid(device_id)
    for key, details in (tunnels or {}).items():
        if normalize_udid(str(key)) == target and details:
            return True
    return False


def wait_for_device_tunnel(device_id: str, *, timeout: float = 40.0) -> bool:
    """tunneld HTTP 已起来之后，等指定设备出现在隧道表里。"""
    if not device_id:
        return is_tunnel_running()
    deadline = time.time() + timeout
    last_keys: list[str] = []
    while time.time() < deadline:
        tunnels = get_tunnel_devices()
        last_keys = list((tunnels or {}).keys())
        if _device_in_tunnels(device_id, tunnels):
            log(f"HappyIOSTunnel 已挂上设备 {device_id}")
            return True
        time.sleep(1.0)
    log(f"HappyIOSTunnel 在 {timeout:.0f}s 内未挂上 {device_id}，当前列表: {last_keys}")
    return False


def ensure_tunnel(device_id: str = "") -> bool:
    """确保隧道服务运行中。如果设备已在隧道列表中返回 True。"""
    if is_tunnel_running():
        tunnels = get_tunnel_devices()
        if _device_in_tunnels(device_id, tunnels):
            return True
        log("tunneld 在线但未找到设备隧道，等待设备连接...")
        return wait_for_device_tunnel(device_id, timeout=40.0)

    if not start_tunnel():
        return False
    if not device_id:
        return True
    log("隧道服务已就绪，等待设备进入 HappyIOSTunnel...")
    return wait_for_device_tunnel(device_id, timeout=40.0)


def start_tunnel() -> bool:
    """启动 HappyIOSTunnel（Windows UAC / POSIX sudo）"""
    exe_path = _prepare_tunnel_binary()
    if exe_path is None:
        expected = "/".join(
            ("deps", "tunnel", host_platform_tag(), _tunnel_binary_names()[0])
        )
        log(f"未找到 HappyIOSTunnel，请确保其位于 HappyClient/{expected}")
        return False

    log(f"启动隧道服务: {exe_path}")
    try:
        if sys.platform == "win32":
            import ctypes
            ret = ctypes.windll.shell32.ShellExecuteW(
                None, "runas", str(exe_path), "", str(exe_path.parent), 0
            )
            if ret <= 32:
                log("启动隧道服务失败: UAC 被拒绝")
                return False
        else:
            _ensure_executable(exe_path)
            subprocess.Popen(["sudo", str(exe_path)])
    except Exception as e:
        log(f"启动隧道服务失败: {e}")
        return False

    # 等待隧道服务就绪
    for _ in range(15):
        time.sleep(2)
        if is_tunnel_running():
            log("iOS隧道服务已就绪")
            notify(StatusLevel.INFO, "iOS隧道服务已就绪")
            return True
        else:
            log("正在启动iOS隧道服务")
            notify(StatusLevel.INFO, "正在启动iOS隧道服务")

    log("隧道服务启动超时")
    return False


def _lookup_rsd(tunnels: dict, device_id: str) -> tuple[str, int] | None:
    from .direct import normalize_udid

    target = normalize_udid(device_id)
    for key, details in (tunnels or {}).items():
        if normalize_udid(str(key)) == target and details:
            try:
                return str(details[0]["tunnel-address"]), int(details[0]["tunnel-port"])
            except (KeyError, TypeError, ValueError, IndexError):
                return None
    return None


def get_rsd_address(device_id: str) -> tuple[str, int] | None:
    """获取指定设备的 RSD 隧道地址。优先直连守护进程（49152），其次 HappyIOSTunnel（49151）。"""
    from .direct import get_direct_rsd_address

    direct = get_direct_rsd_address(device_id)
    if direct:
        return direct
    return _lookup_rsd(get_tunnel_devices(), device_id)
