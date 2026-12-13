from __future__ import annotations

import base64
import json
from typing import Any

from log import log

from ..app_entry import AppEntry
from . import init as android_init

_DEVICE_DEX_PATH = android_init.REMOTE_DEX_PATH
_MAIN_CLASS = "com.happyperf.automation.Main"
_APPS_LIST_TIMEOUT_S = 90
_VISIBLE_TYPES = {"User", "System"}


def list_android_app_entries(adapter: Any) -> list[AppEntry]:
    """推送 perfdeck.dex 后跑 ``Main apps list``，失败再回退包名。"""
    if not android_init.ensure_perfdeck_dex(adapter):
        log("未找到 perfdeck.dex，应用列表回退为包名")
        return _fallback_packages(adapter)
    try:
        return _run_apps_list(adapter, raster_only=False)
    except Exception as exc:
        if not _is_native_crash(str(exc)):
            log(f"Android apps list 失败，回退包名: {exc}")
            return _fallback_packages(adapter)
        log(f"Android apps list 原生崩溃，改走 raster: {exc}")
    try:
        return _run_apps_list(adapter, raster_only=True)
    except Exception as exc:
        log(f"Android apps list raster 失败，回退包名: {exc}")
        return _fallback_packages(adapter)


def _run_apps_list(adapter: Any, *, raster_only: bool) -> list[AppEntry]:
    cmd = (
        f"CLASSPATH={_DEVICE_DEX_PATH} ANDROID_DATA=/data/local/tmp "
        f"app_process /system/bin {_MAIN_CLASS} apps list"
    )
    if raster_only:
        cmd += " raster"
    raw = _shell_quiet(adapter, cmd, timeout=_APPS_LIST_TIMEOUT_S)
    items = parse_apps_list_output(raw)
    if not items:
        raise RuntimeError("apps list 返回空")
    return items


def parse_apps_list_output(text: str) -> list[AppEntry]:
    lines = [line.strip() for line in str(text or "").splitlines() if line.strip()]
    if not lines or not lines[0].startswith("OK"):
        detail = lines[0] if lines else "empty output"
        raise RuntimeError(f"apps list failed: {detail}")
    entries: list[AppEntry] = []
    for line in lines[1:]:
        try:
            raw = json.loads(line)
        except json.JSONDecodeError:
            continue
        if not isinstance(raw, dict):
            continue
        package_name = str(raw.get("package_name") or "").strip()
        if not package_name:
            continue
        app_type = str(raw.get("application_type") or "").strip()
        if app_type and app_type not in _VISIBLE_TYPES:
            continue
        icon_png = _decode_icon(raw.get("icon_base64"))
        entries.append(
            AppEntry(
                id=package_name,
                name=str(raw.get("name") or "").strip(),
                icon_png=icon_png,
                app_type=app_type,
            )
        )
    entries.sort(key=lambda item: item.sort_key())
    log(f"Android apps list {len(entries)} 个")
    return entries


def _decode_icon(value: object) -> bytes | None:
    text = str(value or "").strip()
    if not text:
        return None
    try:
        data = base64.b64decode(text)
    except Exception:
        return None
    return data or None


def _fallback_packages(adapter: Any) -> list[AppEntry]:
    device = getattr(adapter, "_device", None)
    if device is None:
        return []
    try:
        packages = list(device.list_packages() or [])
    except Exception as exc:
        log(f"pm list packages 失败: {exc}")
        return []
    return [AppEntry.from_package(pkg) for pkg in packages if str(pkg).strip()]


def _is_native_crash(detail: str) -> bool:
    text = detail.lower()
    return (
        "segmentation fault" in text
        or "sigsegv" in text
        or "fatal signal" in text
    )


def _shell_quiet(adapter: Any, cmd: str, timeout: int) -> str:
    device = adapter._device
    try:
        result = device.shell(cmd, timeout=timeout)
    except TypeError:
        result = device.shell(cmd)
    return str(result or "")
