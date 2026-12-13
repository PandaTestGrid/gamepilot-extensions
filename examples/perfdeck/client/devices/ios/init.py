"""iOS 设备初始化"""

from __future__ import annotations

import asyncio
import time
from contextlib import suppress
from typing import TYPE_CHECKING

from log import log
from notification import notify, StatusLevel
from test_spec import TestMode

if TYPE_CHECKING:
    from .adapter import IOSAdapter


def _run_async(coro):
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


async def _aclose(closable) -> None:
    close = getattr(closable, "close", None)
    if close is None:
        return
    result = close()
    if asyncio.iscoroutine(result):
        await result


def _wants_wifi(adapter: "IOSAdapter") -> bool:
    mode = getattr(adapter, "_test_mode", None)
    if mode is None:
        mode = (adapter._config or {}).get("test_mode")
    if hasattr(mode, "value"):
        mode = mode.value
    return str(mode or "").strip().lower() == TestMode.WIFI.value


def _parse_ios_version(adapter: "IOSAdapter"):
    from packaging.version import Version

    raw = str(adapter._ios_version or (adapter._device_info or {}).get("ios_version") or "")
    raw = raw.strip().split()[0] if raw.strip() else ""
    if not raw:
        return None
    try:
        return Version(raw)
    except Exception:
        return None


def init_ios_device(adapter: "IOSAdapter") -> None:
    """
    初始化 iOS 设备：
    1. lockdown 连接获取基本信息（USB；WiFi 模式允许已拔线）
    2. USB：iOS 17+ 走 HappyIOSTunnel；17 以下走 lockdown + 开发者镜像
    3. WiFi：17+ 插着 USB 时先拉 HappyIOSTunnel（读 IP / 写 RemotePairing），再走直连隧道；
       17 以下走 IP:62078 经典无线 lockdown
    """
    device_id = adapter.device_id
    if not device_id:
        raise RuntimeError("iOS 设备 ID 为空")

    want_wifi = _wants_wifi(adapter)
    log(f"iOS 设备正在初始化: {device_id} mode={'wifi' if want_wifi else 'usb'}")
    notify(StatusLevel.INFO, f"iOS 设备正在初始化: {device_id}", auto_clear_ms=0)

    usb_ok = _fill_from_usbmux(adapter, device_id)
    if not usb_ok and not want_wifi:
        raise RuntimeError(f"无法连接 iOS 设备 {device_id}（USB 未连接）")

    if want_wifi:
        _init_wifi(adapter, usb_connected=usb_ok)
    else:
        _init_usb(adapter)

    log(f"iOS 设备初始化完成: {device_id}")
    notify(StatusLevel.INFO, f"iOS 设备初始化完成: {device_id}")


def _fill_from_usbmux(adapter: "IOSAdapter", device_id: str) -> bool:
    from pymobiledevice3.lockdown import create_using_usbmux

    async def _get_info():
        lockdown = await create_using_usbmux(serial=device_id)
        try:
            return {
                "serial_no": device_id,
                "name": lockdown.display_name,
                "model": lockdown.product_type,
                "brand": "Apple",
                "ios_version": lockdown.product_version,
            }
        finally:
            with suppress(Exception):
                await _aclose(lockdown)

    try:
        info = _run_async(_get_info())
    except Exception as exc:
        log(f"usbmux 连接失败: {exc}")
        if not adapter._device_info:
            adapter._device_info = {"serial_no": device_id, "brand": "Apple"}
        return False

    # lockdown 绑在已关闭的临时 loop 上，不能跨 _run_async 复用。
    adapter._lockdown = None
    adapter._ios_version = info.get("ios_version", "")
    adapter._device_info = info
    return True


def _attach_usb_rsd(adapter: "IOSAdapter", device_id: str, *, required: bool) -> bool:
    """插着 USB 时拉起 HappyIOSTunnel，拿到 RSD。WiFi 17+ 探测 IP / 写配对都靠它。"""
    from .tunnel import ensure_tunnel, get_rsd_address

    notify(StatusLevel.INFO, "正在准备 HappyIOSTunnel...", auto_clear_ms=0)
    if not ensure_tunnel(device_id):
        msg = (
            "iOS 17+ 隧道未就绪。请确保 HappyIOSTunnel 可访问，"
            "并已授权管理员权限（Windows UAC / POSIX sudo）。"
        )
        if required:
            raise RuntimeError(msg)
        log(msg)
        return False
    rsd_addr = get_rsd_address(device_id)
    if not rsd_addr:
        log("等待设备隧道建立...")
        for _ in range(10):
            time.sleep(1)
            rsd_addr = get_rsd_address(device_id)
            if rsd_addr:
                break
    if not rsd_addr:
        msg = "隧道已建立但未找到设备 RSD 地址"
        if required:
            raise RuntimeError(msg)
        log(msg)
        return False
    adapter._rsd_address = rsd_addr
    log(f"隧道就绪: {rsd_addr[0]}:{rsd_addr[1]}")
    return True


def _init_usb(adapter: "IOSAdapter") -> None:
    from packaging.version import Version

    ios_version = adapter._ios_version or "0"
    if Version(ios_version) < Version("17.0"):
        async def _mount():
            from pymobiledevice3.exceptions import AlreadyMountedError
            from pymobiledevice3.lockdown import create_using_usbmux
            from pymobiledevice3.services.mobile_image_mounter import auto_mount

            lockdown = await create_using_usbmux(serial=str(adapter.device_id))
            try:
                await auto_mount(lockdown)
            except AlreadyMountedError:
                pass
            finally:
                with suppress(Exception):
                    await _aclose(lockdown)

        try:
            _run_async(_mount())
        except Exception as exc:
            log(f"挂载开发者镜像失败（可忽略若此前已挂过）: {exc}")
        adapter._service_provider = None
        return

    _attach_usb_rsd(adapter, str(adapter.device_id), required=True)
    adapter._service_provider = None


def _init_wifi(adapter: "IOSAdapter", *, usb_connected: bool) -> None:
    from . import direct
    from packaging.version import Version

    device_id = str(adapter.device_id)
    cfg = adapter._config or {}
    ip = str(cfg.get("device_ip") or "").strip() or direct.load_saved_ip(device_id)
    version = _parse_ios_version(adapter)

    if version is not None and version < Version("17.0"):
        _init_wifi_legacy(adapter, usb_connected=usb_connected, ip=ip)
        return

    if version is None and ip:
        use_legacy = False
        try:
            probed = _run_async(direct.probe_tcp_lockdown_version(device_id, ip)) or ""
            if probed:
                adapter._ios_version = probed
                info = dict(adapter._device_info or {})
                info["ios_version"] = probed
                adapter._device_info = info
                use_legacy = Version(probed.split()[0]) < Version("17.0")
        except Exception as exc:
            log(f"按 IP 探测 iOS 版本失败，按 17+ 直连处理: {exc}")
        if use_legacy:
            _init_wifi_legacy(adapter, usb_connected=usb_connected, ip=ip)
            return

    existing = direct.get_direct_tunnel(device_id)
    if existing and existing.get("tunnel-address"):
        _apply_direct_tunnel(adapter, existing)
        log(f"复用已有直连隧道 {existing.get('ip')} --rsd {adapter._rsd_address}")
        return

    if usb_connected:
        ios_version = adapter._ios_version or "17.0"
        ver = Version(str(ios_version).split()[0])
        # 17+ 经 USB lockdown 读不了 DVT IP（InvalidService），必须先有 USB RSD。
        # 17.0-17.3 写 RemotePairing 也依赖这条 RSD。
        if ver >= Version("17.0"):
            need_rsd = (not ip) or (
                ver < Version("17.4") and not direct.has_remote_pair_record(device_id)
            )
            _attach_usb_rsd(adapter, device_id, required=need_rsd)
        try:
            direct.ensure_remote_pair_record_sync(device_id)
        except Exception as exc:
            log(f"写 RemotePairing 记录失败（拔线后可能无法直连）: {exc}")
        if not ip:
            notify(StatusLevel.INFO, "正在读取手机 WiFi IP...", auto_clear_ms=0)
            ip = direct.detect_direct_ip_sync(device_id)
        if not ip:
            raise RuntimeError(
                "无法获取手机 WiFi IP。"
                "请确认手机已连 WiFi，或使用 --device-ip 指定。"
                "iOS 17.0-17.4 还需 HappyIOSTunnel 能看到这台设备。"
            )
        if ver < Version("17.4") and not direct.has_remote_pair_record(device_id):
            raise RuntimeError(
                "iOS 17.0-17.3 尚未写出 RemotePairing 记录，拔线后无法建桥。"
                "请保持 USB 连接，确认 HappyIOSTunnel 窗口里能看到这台设备后重试。"
            )
    elif not ip:
        raise RuntimeError(
            "设备未插 USB 且没有已知 IP。请先 USB 连接一次，或使用 --device-ip。"
        )

    notify(StatusLevel.INFO, f"正在建立 WiFi 直连隧道 {ip}...", auto_clear_ms=0)
    log(f"request_direct_tunnel {device_id}@{ip}")
    entry = direct.request_direct_tunnel(device_id, ip)

    if usb_connected and direct.usb_attached(device_id):
        msg = "WiFi 隧道已就绪，请拔掉 USB..."
        log(msg)
        notify(StatusLevel.INFO, msg, auto_clear_ms=0)
        direct.wait_for_usb_disconnect(device_id)

    _apply_direct_tunnel(adapter, entry)
    log(f"WiFi 直连就绪 via {ip} --rsd {adapter._rsd_address}")


def _init_wifi_legacy(adapter: "IOSAdapter", *, usb_connected: bool, ip: str) -> None:
    """iOS 17 以下：开启无线 lockdown，按 IP:62078 连接，不建 TUN。"""
    from . import direct

    device_id = str(adapter.device_id)
    if usb_connected:
        notify(StatusLevel.INFO, "正在读取手机 WiFi IP...", auto_clear_ms=0)
        try:
            found = _run_async(direct.prepare_legacy_wifi(device_id)) or ""
            if found:
                ip = found
        except Exception as exc:
            log(f"USB 准备无线 lockdown 失败: {exc}")
            if not ip:
                ip = direct.detect_direct_ip_sync(device_id)
    elif not ip:
        try:
            ip = _run_async(direct.detect_wifi_ip_via_bonjour(device_id)) or ""
        except Exception as exc:
            log(f"Bonjour 探测 WiFi IP 失败: {exc}")

    if not ip:
        raise RuntimeError(
            "无法获取手机 WiFi IP。请确认手机已连 WiFi，或使用 --device-ip 指定。"
        )

    notify(StatusLevel.INFO, f"正在通过 WiFi lockdown 连接 {ip}...", auto_clear_ms=0)
    log(f"legacy wifi lockdown {device_id}@{ip}")
    _run_async(direct.verify_legacy_wifi_lockdown(device_id, ip))

    if usb_connected and direct.usb_attached(device_id):
        msg = "WiFi lockdown 已就绪，请拔掉 USB..."
        log(msg)
        notify(StatusLevel.INFO, msg, auto_clear_ms=0)
        direct.wait_for_usb_disconnect(device_id)
        if not _run_async(direct.wait_for_network_usbmux(device_id, timeout=3.0)):
            log("拔线后 usbmux 未见 Network，使用 TCP lockdown")
            _run_async(direct.verify_legacy_wifi_lockdown(device_id, ip))

    direct.save_ip(device_id, ip)
    _apply_legacy_wifi(adapter, ip)
    log(f"iOS 17 以下 WiFi lockdown 就绪 via {ip}")


def _apply_legacy_wifi(adapter: "IOSAdapter", ip: str) -> None:
    adapter._is_wifi_connected = True
    adapter._legacy_wifi_ip = ip
    adapter._rsd_address = None
    adapter._service_provider = None
    if adapter._config is not None:
        adapter._config["device_ip"] = ip
    info = dict(adapter._device_info or {})
    info["connection"] = "wifi"
    info["ip"] = ip
    info["tunnel_mode"] = "lockdown"
    adapter._device_info = info


def _apply_direct_tunnel(adapter: "IOSAdapter", entry: dict) -> None:
    adapter._is_wifi_connected = True
    adapter._rsd_address = (str(entry["tunnel-address"]), int(entry["tunnel-port"]))
    adapter._service_provider = None
    info = dict(adapter._device_info or {})
    info["connection"] = "wifi"
    info["ip"] = str(entry.get("ip") or "")
    if entry.get("mode"):
        info["tunnel_mode"] = str(entry["mode"])
    adapter._device_info = info
