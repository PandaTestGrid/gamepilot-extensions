"""iOS 按 IP 直连隧道：查询 127.0.0.1:49152，或在本进程内建 TUN（需管理员）。"""

from __future__ import annotations

import asyncio
import ctypes
import ipaddress
import json
import os
import socket
import subprocess
import sys
import threading
import time
import warnings
from contextlib import suppress
from pathlib import Path
from typing import Any
from urllib.error import URLError
from urllib.parse import urlencode
from urllib.request import urlopen

from log import log
from notification import StatusLevel, notify
from paths import default_database_dir

DIRECT_TUNNEL_HOST = "127.0.0.1"
DIRECT_TUNNEL_PORT = 49152
DIRECT_TUNNEL_URL = f"http://{DIRECT_TUNNEL_HOST}:{DIRECT_TUNNEL_PORT}/"
_UNPLUG_TIMEOUT_SECONDS = 60.0


def normalize_udid(udid: str) -> str:
    return str(udid or "").replace("-", "").upper()


def _ip_store_path() -> Path:
    return default_database_dir().parent / "ios_direct_ips.json"


def load_saved_ip(udid: str) -> str:
    try:
        data = json.loads(_ip_store_path().read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return ""
    if not isinstance(data, dict):
        return ""
    raw = str(udid or "").strip()
    return str(data.get(raw) or data.get(normalize_udid(raw)) or "")


def save_ip(udid: str, ip: str) -> None:
    path = _ip_store_path()
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
        if not isinstance(data, dict):
            data = {}
    except (OSError, ValueError):
        data = {}
    data[str(udid).strip()] = str(ip).strip()
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(data, indent=2), encoding="utf-8")
    except OSError:
        pass


def list_direct_tunnels(timeout: float = 1.0) -> dict[str, list[dict]] | None:
    try:
        with urlopen(DIRECT_TUNNEL_URL, timeout=timeout) as resp:
            payload = json.loads(resp.read().decode("utf-8"))
    except (URLError, OSError, TimeoutError, ValueError):
        return None
    return payload if isinstance(payload, dict) else {}


def get_direct_tunnel(udid: str, timeout: float = 1.0) -> dict | None:
    tunnels = list_direct_tunnels(timeout=timeout)
    if not tunnels:
        return None
    target = normalize_udid(udid)
    for key, entries in tunnels.items():
        if normalize_udid(key) == target and entries:
            return dict(entries[0])
    return None


def get_direct_rsd_address(udid: str, timeout: float = 1.0) -> tuple[str, int] | None:
    entry = get_direct_tunnel(udid, timeout=timeout)
    if not entry or not entry.get("tunnel-address"):
        return None
    try:
        return str(entry["tunnel-address"]), int(entry["tunnel-port"])
    except (KeyError, TypeError, ValueError):
        return None


def _daemon_get(path: str, timeout: float = 3.0) -> dict | None:
    try:
        with urlopen(f"{DIRECT_TUNNEL_URL}{path.lstrip('/')}", timeout=timeout) as resp:
            payload = json.loads(resp.read().decode("utf-8"))
    except (URLError, OSError, TimeoutError, ValueError):
        return None
    return payload if isinstance(payload, dict) else {}


def _is_admin() -> bool:
    if sys.platform != "win32":
        return os.geteuid() == 0 if hasattr(os, "geteuid") else True
    try:
        return bool(ctypes.windll.shell32.IsUserAnAdmin())
    except Exception:
        return False


_inprocess_thread: threading.Thread | None = None


def _start_inprocess_daemon(udid: str, ip: str) -> None:
    global _inprocess_thread
    from .direct_serve import DirectTunnelDaemon

    async def _run() -> None:
        await DirectTunnelDaemon({udid: ip}).run()

    def _worker() -> None:
        try:
            _run_async(_run())
        except Exception as exc:
            log(f"直连隧道线程退出: {exc}")

    _inprocess_thread = threading.Thread(target=_worker, name="ios-direct-tunnel", daemon=True)
    _inprocess_thread.start()
    log(f"本进程内启动直连隧道 {udid}@{ip}")


def _start_direct_daemon(udid: str, ip: str) -> None:
    if not _is_admin():
        raise RuntimeError("WiFi 直连隧道需要管理员权限，请右键以管理员身份重新启动 PerfDeck")
    _start_inprocess_daemon(udid, ip)


def request_direct_tunnel(udid: str, ip: str, *, wait_seconds: float = 45.0) -> dict:
    """确保 ``udid`` 经 ``ip`` 的直连隧道就绪并返回隧道条目。"""
    udid, ip = str(udid or "").strip(), str(ip or "").strip()
    if not udid or not ip:
        raise RuntimeError("直连隧道需要 UDID 和 IP")

    if list_direct_tunnels() is None:
        _start_direct_daemon(udid, ip)
    elif _daemon_get("add?" + urlencode({"udid": udid, "ip": ip})) is None:
        raise RuntimeError("直连隧道守护进程无响应")

    deadline = time.time() + wait_seconds
    while time.time() < deadline:
        entry = get_direct_tunnel(udid)
        if entry and str(entry.get("ip") or "") == ip and entry.get("tunnel-address"):
            save_ip(udid, ip)
            return entry
        time.sleep(0.5)
    status = _daemon_get("status", timeout=1.0) or {}
    detail = (status.get(udid) or {}).get("error") or "守护进程未就绪"
    raise RuntimeError(f"{wait_seconds:.0f}s 内未建立到 {ip} 的直连隧道：{detail}")


def _run_async(coro):
    if sys.platform == "win32":
        with warnings.catch_warnings():
            warnings.simplefilter("ignore", category=DeprecationWarning)
            asyncio.set_event_loop_policy(asyncio.WindowsSelectorEventLoopPolicy())
    try:
        loop = asyncio.get_running_loop()
    except RuntimeError:
        loop = None
    if loop and loop.is_running():
        new_loop = asyncio.new_event_loop()
        try:
            return new_loop.run_until_complete(coro)
        finally:
            new_loop.close()
    return asyncio.run(coro)


async def _maybe_await(value: Any) -> Any:
    return await value if inspect_isawaitable(value) else value


def inspect_isawaitable(value: Any) -> bool:
    import inspect
    return inspect.isawaitable(value)


def has_remote_pair_record(udid: str) -> bool:
    try:
        from pymobiledevice3.common import get_home_folder
        from pymobiledevice3.pair_records import get_remote_pairing_record_filename

        path = get_home_folder() / f"{get_remote_pairing_record_filename(udid)}.plist"
        return path.is_file()
    except Exception:
        return Path.home().joinpath(".pymobiledevice3", f"remote_{udid}.plist").is_file()


async def connect_usb_rsd(udid: str):
    """连 USB 侧 RSD。先按规范化 UDID 查 tunneld 地址，再回退官方 API。"""
    from pymobiledevice3.remote.remote_service_discovery import RemoteServiceDiscoveryService
    from pymobiledevice3.tunneld.api import TUNNELD_DEFAULT_ADDRESS, get_tunneld_device_by_udid
    from .tunnel import get_rsd_address

    addr = get_rsd_address(udid)
    if addr:
        rsd = RemoteServiceDiscoveryService(addr)
        await rsd.connect()
        return rsd

    for candidate in (udid, normalize_udid(udid)):
        try:
            rsd = await asyncio.wait_for(
                get_tunneld_device_by_udid(candidate, TUNNELD_DEFAULT_ADDRESS), timeout=8.0,
            )
        except Exception:
            rsd = None
        if rsd is not None:
            return rsd
    return None


async def ensure_remote_pair_via_lockdown(udid: str) -> bool:
    """USB lockdown 控制通道写 RemotePairing 记录，不依赖 HappyIOSTunnel。"""
    if has_remote_pair_record(udid):
        return True
    try:
        from pymobiledevice3.exceptions import RemotePairingCompletedError
        from pymobiledevice3.lockdown import create_using_usbmux
        from pymobiledevice3.remote.tunnel_service import RemotePairingLockdownService
    except ImportError as exc:
        log(f"当前 pymobiledevice3 无 RemotePairingLockdownService: {exc}")
        return False

    lockdown = await create_using_usbmux(serial=udid)
    try:
        service = await RemotePairingLockdownService.create(lockdown)
        try:
            with suppress(RemotePairingCompletedError):
                await service.connect(autopair=True)
        finally:
            with suppress(Exception):
                await _maybe_await(service.close())
    except Exception as exc:
        log(f"经 USB lockdown 写 RemotePairing 记录失败: {exc}")
        return has_remote_pair_record(udid)
    finally:
        with suppress(Exception):
            await _maybe_await(lockdown.close())
    ok = has_remote_pair_record(udid)
    if ok:
        log(f"经 USB lockdown 写入 RemotePairing 记录 {udid}")
    return ok


async def ensure_remote_pair_record(udid: str) -> bool:
    """USB 下写出 ``remote_{UDID}.plist``。先试 RSD，再试 lockdown 控制通道。"""
    if has_remote_pair_record(udid):
        return True
    from pymobiledevice3.remote.tunnel_service import create_core_device_tunnel_service_using_rsd

    rsd = await connect_usb_rsd(udid)
    if rsd is not None:
        try:
            service = await create_core_device_tunnel_service_using_rsd(rsd, autopair=True)
            ident = str(getattr(service, "remote_identifier", "") or "")
            log(f"经 USB RSD 写入 RemotePairing 记录 ident={ident or udid}")
            with suppress(Exception):
                await service.close()
        except Exception as exc:
            log(f"经 USB RSD 写 RemotePairing 记录失败: {exc}")
            with suppress(Exception):
                await rsd.close()
        if has_remote_pair_record(udid):
            return True
    else:
        log("USB RSD 暂不可用，改走 lockdown RemotePairing")
    return await ensure_remote_pair_via_lockdown(udid)


def ensure_remote_pair_record_sync(udid: str) -> bool:
    try:
        return bool(_run_async(ensure_remote_pair_record(udid)))
    except Exception as exc:
        log(f"补写 RemotePairing 记录失败: {exc}")
        return False


def _patch_tcp_service_timeout() -> None:
    """pymobiledevice3 直连业务端口默认只等 1 秒，WiFi 上几乎必超时。"""
    from pymobiledevice3.lockdown import TcpLockdownClient
    from pymobiledevice3.service_connection import ServiceConnection

    if getattr(TcpLockdownClient, "_perfdeck_svc_timeout", False):
        return

    async def create_service_connection(self, port: int):
        return await ServiceConnection.create_using_tcp(
            self.hostname, port, keep_alive=self._keep_alive,
            create_connection_timeout=10,
        )

    TcpLockdownClient.create_service_connection = create_service_connection
    TcpLockdownClient._perfdeck_svc_timeout = True


async def create_tcp_lockdown(udid: str, ip: str):
    """用已有配对记录连 ``ip:62078``。不打 17.0 补丁，供 iOS 17 以下使用。"""
    from pymobiledevice3.lockdown import create_using_tcp
    from .direct_serve import load_pair_record

    _patch_tcp_service_timeout()
    record = load_pair_record(udid)
    if record is None:
        raise RuntimeError(f"找不到 {udid} 的配对记录，请先用 USB 连接并信任此电脑")
    lockdown = await _maybe_await(create_using_tcp(
        hostname=ip, identifier=udid, autopair=False, pair_record=record,
    ))
    if not getattr(lockdown, "paired", False):
        with suppress(Exception):
            await _maybe_await(lockdown.close())
        raise RuntimeError(f"配对记录被 {udid} @ {ip} 拒绝")
    return lockdown


async def probe_tcp_lockdown_version(udid: str, ip: str) -> str:
    """在同一 loop 里连 IP:62078 读版本，避免跨 loop 复用 lockdown。"""
    lockdown = await create_tcp_lockdown(udid, ip)
    try:
        return str(getattr(lockdown, "product_version", "") or "")
    finally:
        with suppress(Exception):
            await _maybe_await(lockdown.close())


async def prepare_legacy_wifi(udid: str, *, seconds: float = 4.0) -> str:
    """iOS 17 以下：同一 loop 新建 USB lockdown，开无线、挂镜像、探 IP。"""
    from pymobiledevice3.lockdown import create_using_usbmux

    lockdown = await create_using_usbmux(serial=udid)
    ip = ""
    wifi_mac = ""
    try:
        wifi_mac = str(getattr(lockdown, "wifi_mac_address", "") or "")
        await enable_wifi_connections(lockdown)
        log("已打开 EnableWifiConnections")
        try:
            from pymobiledevice3.exceptions import AlreadyMountedError
            from pymobiledevice3.services.mobile_image_mounter import auto_mount

            await auto_mount(lockdown)
        except AlreadyMountedError:
            pass
        except Exception as exc:
            log(f"挂载开发者镜像失败（可忽略若此前已挂过）: {exc}")
        try:
            ip = await detect_wifi_ip_via_provider(lockdown, seconds=seconds)
        except Exception as exc:
            log(f"经 USB lockdown 探测 IP 失败: {exc}")
    finally:
        with suppress(Exception):
            await _maybe_await(lockdown.close())

    if not ip:
        ip = await detect_wifi_ip_via_bonjour(udid)
    if not ip and wifi_mac:
        ip = detect_wifi_ip_via_arp(wifi_mac)
    return ip


async def verify_legacy_wifi_lockdown(udid: str, ip: str) -> None:
    """同一 loop 验证 IP:62078。"""
    lockdown = await create_tcp_lockdown(udid, ip)
    with suppress(Exception):
        await _maybe_await(lockdown.close())


async def enable_wifi_connections(lockdown) -> None:
    """打开设备的无线 lockdown（EnableWifiConnections）。"""
    setter = getattr(lockdown, "set_enable_wifi_connections", None)
    if setter is not None:
        result = setter(True)
        if asyncio.iscoroutine(result):
            await result
        return
    result = lockdown.set_value(
        True, "com.apple.mobile.wireless_lockdown", "EnableWifiConnections",
    )
    if asyncio.iscoroutine(result):
        await result


async def heartbeat_loop(lockdown, udid: str = "") -> None:
    service = await lockdown.start_lockdown_service("com.apple.mobile.heartbeat")
    try:
        while True:
            await service.recv_plist()
            await service.send_plist({"Command": "Polo"})
    finally:
        with suppress(Exception):
            await _maybe_await(service.close())


_WINDOWS_ICS_NET = ipaddress.ip_network("192.168.137.0/24")


def _usable_ipv4(address: str) -> bool:
    try:
        ip = ipaddress.ip_address(address)
    except ValueError:
        return False
    return ip.version == 4 and not (
        ip.is_unspecified or ip.is_loopback or ip.is_link_local or ip.is_multicast
    )


def _host_ipv4_networks() -> list[ipaddress.IPv4Network]:
    nets: list[ipaddress.IPv4Network] = []
    try:
        for info in socket.getaddrinfo(socket.gethostname(), None, socket.AF_INET):
            addr = info[4][0]
            if _usable_ipv4(addr):
                nets.append(ipaddress.ip_network(f"{addr}/24", strict=False))
    except Exception:
        pass
    return nets


def _pick_preferred_ip(candidates: list[str]) -> str:
    """本机网段优先，避开 Windows ICS（192.168.137.0/24）。"""
    usable = [ip for ip in candidates if _usable_ipv4(ip)]
    if not usable:
        return ""
    if len(usable) == 1:
        return usable[0]
    host_nets = _host_ipv4_networks()
    same: list[str] = []
    other: list[str] = []
    ics: list[str] = []
    for ip in usable:
        addr = ipaddress.ip_address(ip)
        if addr in _WINDOWS_ICS_NET:
            ics.append(ip)
        elif any(addr in net for net in host_nets):
            same.append(ip)
        else:
            other.append(ip)
    for group in (same, other, ics):
        if group:
            if ics and group is not ics:
                log(f"WiFi IP 选用 {group[0]}，忽略 Windows ICS {ics}")
            return group[0]
    return usable[0]


def detect_wifi_ip_via_arp(mac: str) -> str:
    """用 WiFi MAC 对一下本机 ARP 表。同网段时常常能对上。"""
    compact = str(mac or "").replace(":", "").replace("-", "").upper()
    if len(compact) != 12:
        return ""
    try:
        output = subprocess.check_output(["arp", "-a"], text=True, timeout=5, errors="ignore")
    except Exception as exc:
        log(f"读取 ARP 表失败: {exc}")
        return ""
    matches: list[str] = []
    for raw in output.splitlines():
        parts = raw.split()
        if len(parts) < 2:
            continue
        ip, hw = parts[0].strip("()"), parts[1]
        if hw.replace(":", "").replace("-", "").upper() != compact:
            continue
        if _usable_ipv4(ip):
            matches.append(ip)
    picked = _pick_preferred_ip(matches)
    if picked:
        log(f"经 ARP 匹配到 WiFi IP {picked} (mac={mac})")
    return picked


async def detect_wifi_ip_via_bonjour(udid: str, *, timeout: float = 6.0) -> str:
    """扫 mobdev2 / RemotePairing 广播，用配对记录验证是不是这台 UDID。"""
    from pymobiledevice3.bonjour import browse_mobdev2, browse_remotepairing
    from pymobiledevice3.lockdown import get_mobdev2_lockdowns

    target = normalize_udid(udid)
    found: list[str] = []
    try:
        async for ip, lockdown in get_mobdev2_lockdowns(only_paired=True, timeout=timeout):
            actual = normalize_udid(str(getattr(lockdown, "udid", "") or ""))
            with suppress(Exception):
                await _maybe_await(lockdown.close())
            if actual == target and _usable_ipv4(ip) and ip not in found:
                log(f"经 mobdev2 发现 WiFi IP {ip}")
                found.append(ip)
    except Exception as exc:
        log(f"mobdev2 枚举失败: {exc}")

    if not found:
        for name, browser in (("mobdev2", browse_mobdev2), ("remotepairing", browse_remotepairing)):
            try:
                answers = await browser(timeout=timeout)
            except Exception as exc:
                log(f"浏览 {name} 失败: {exc}")
                continue
            for answer in answers or []:
                for address in getattr(answer, "addresses", []) or []:
                    ip = str(getattr(address, "full_ip", "") or getattr(address, "ip", "") or "")
                    if not _usable_ipv4(ip) or ip in found:
                        continue
                    try:
                        lockdown = await create_tcp_lockdown(udid, ip)
                    except Exception:
                        continue
                    with suppress(Exception):
                        await _maybe_await(lockdown.close())
                    log(f"经 {name} 验证 WiFi IP {ip}")
                    found.append(ip)

    picked = _pick_preferred_ip(found)
    if picked:
        log(f"经 Bonjour 选用 WiFi IP {picked} (候选 {found})")
    return picked


async def detect_wifi_ip_via_provider(provider, *, seconds: float = 4.0) -> str:
    candidates = await _detect_wifi_ips(provider, seconds=seconds)
    if candidates:
        log(f"经 lockdown 探测到 WiFi IP 候选: {candidates}")
        return candidates[0]
    return ""


async def _detect_wifi_ips(rsd, *, seconds: float = 4.0) -> list[str]:
    from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
    from pymobiledevice3.services.dvt.instruments.network_monitor import NetworkMonitor

    wifi_indexes: set[int] = set()
    seen: dict[str, tuple[int, int]] = {}
    deadline = time.monotonic() + seconds

    async def _collect() -> None:
        async with DvtProvider(rsd) as dvt, NetworkMonitor(dvt) as monitor:
            async for event in monitor:
                kind = type(event).__name__
                if kind == "InterfaceDetectionEvent":
                    if str(getattr(event, "name", "")) == "en0":
                        wifi_indexes.add(int(event.interface_index))
                elif kind == "ConnectionDetectionEvent":
                    data = getattr(getattr(event, "local_address", None), "data", None)
                    address = str(getattr(data, "address", "") or "")
                    if _usable_ipv4(address):
                        count, _ = seen.get(address, (0, 0))
                        seen[address] = (count + 1, int(event.interface_index))
                if time.monotonic() >= deadline:
                    return

    with suppress(asyncio.TimeoutError):
        await asyncio.wait_for(_collect(), timeout=seconds + 5.0)
    ranked = [ip for _count, ip in sorted(
        ((count, ip) for ip, (count, index) in seen.items() if index in wifi_indexes),
        reverse=True,
    )]
    picked = _pick_preferred_ip(ranked)
    return [picked] + [ip for ip in ranked if ip != picked] if picked else ranked


async def detect_direct_ip(udid: str, *, seconds: float = 4.0) -> str:
    """USB 下尽量拿到 WiFi IPv4：RSD/DVT → Bonjour → ARP。失败返回空串。"""
    from pymobiledevice3.lockdown import create_using_usbmux

    ip = ""
    wifi_mac = ""
    rsd = await connect_usb_rsd(udid)
    if rsd is not None:
        try:
            found = await _detect_wifi_ips(rsd, seconds=seconds)
            if found:
                ip = found[0]
        finally:
            with suppress(Exception):
                await _maybe_await(rsd.close())

    lockdown = None
    try:
        lockdown = await create_using_usbmux(serial=udid)
        wifi_mac = str(getattr(lockdown, "wifi_mac_address", "") or "")
        with suppress(Exception):
            await enable_wifi_connections(lockdown)
        if not ip:
            try:
                found = await _detect_wifi_ips(lockdown, seconds=seconds)
                if found:
                    ip = found[0]
            except Exception as exc:
                log(f"经 USB lockdown DVT 探测 WiFi IP 失败（iOS 17+ 常见）: {exc}")
    except Exception as exc:
        log(f"USB lockdown 打开失败: {exc}")
    finally:
        if lockdown is not None:
            with suppress(Exception):
                await _maybe_await(lockdown.close())

    if not ip:
        await asyncio.sleep(1.5)
        ip = await detect_wifi_ip_via_bonjour(udid)
    if not ip and wifi_mac:
        ip = detect_wifi_ip_via_arp(wifi_mac)

    try:
        await asyncio.wait_for(ensure_remote_pair_record(udid), timeout=20.0)
    except Exception as exc:
        log(f"RemotePairing 记录未创建: {exc}")
    if ip:
        log(f"探测到 WiFi IP: {ip}")
        return ip
    return ""


def detect_direct_ip_sync(udid: str) -> str:
    try:
        return str(_run_async(detect_direct_ip(udid)) or "")
    except Exception as exc:
        log(f"自动探测 WiFi IP 失败: {exc}")
        return ""


def usb_attached(udid: str) -> bool:
    try:
        from pymobiledevice3.usbmux import list_devices as usbmux_list_devices
    except ImportError:
        return False

    async def _check() -> bool:
        target = normalize_udid(udid)
        for dev in await usbmux_list_devices():
            serial = str(getattr(dev, "serial", "") or "")
            if normalize_udid(serial) != target:
                continue
            if getattr(dev, "is_usb", None) is True:
                return True
            if str(getattr(dev, "connection_type", "") or "").lower() == "usb":
                return True
        return False

    try:
        return bool(_run_async(_check()))
    except Exception:
        return False


async def wait_for_network_usbmux(udid: str, *, timeout: float = 20.0) -> bool:
    """拔线后等设备出现在 usbmux Network，installation_proxy 才能走 mux。"""
    from pymobiledevice3.usbmux import list_devices as usbmux_list_devices

    deadline = time.monotonic() + timeout
    target = normalize_udid(udid)
    last_desc = ""
    while time.monotonic() < deadline:
        try:
            devices = await usbmux_list_devices()
        except Exception as exc:
            log(f"列出 usbmux 失败: {exc}")
            devices = []
        found = False
        hits: list[str] = []
        for dev in devices:
            serial = str(getattr(dev, "serial", "") or "")
            ctype = str(getattr(dev, "connection_type", "") or "")
            hits.append(f"{serial}/{ctype}")
            if normalize_udid(serial) == target and ctype == "Network":
                found = True
        desc = ", ".join(hits) or "(空)"
        if desc != last_desc:
            log(f"等待 usbmux Network，当前设备: {desc}")
            last_desc = desc
        if found:
            log(f"usbmux Network 已出现: {udid}")
            return True
        await asyncio.sleep(1.0)
    log(f"等待 usbmux Network 超时: {udid}")
    return False


def wait_for_usb_disconnect(udid: str, *, timeout: float = _UNPLUG_TIMEOUT_SECONDS) -> None:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if not usb_attached(udid):
            log(f"已检测到 {udid} 断开 USB")
            return
        time.sleep(1.0)
    msg = f"{timeout:.0f}s 内未检测到 {udid} 断开 USB，请拔掉数据线后重试"
    notify(StatusLevel.ERROR, msg)
    raise RuntimeError(msg)
