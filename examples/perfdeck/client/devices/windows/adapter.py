"""Windows 本机适配器：ctypes 轮询 HappyWindowsDll。"""

from __future__ import annotations

import re
import sys
import threading
import time
import traceback
from typing import Any, Optional

from log import log
from metric import (
    WINDOWS_CONFIG_ALIASES,
    WINDOWS_KEY_TO_HPW_GROUPS,
    WINDOWS_STATIC_METRICS,
    build_cpu_core_metric_defs,
    parse_windows_snapshot_to_samples,
)
from metric.android import core_ids_from_samples
from metric.windows import HPW_METRIC_CPU

from ..base import Device, DeviceAdapter, DevicePlatform
from .native import HappyWindowsNative

_PROCESS_DISPLAY_RE = re.compile(r"^(?P<name>.+)\((?P<pid>\d+)\)$")
_DEFAULT_QUERY_INTERVAL_S = 1.0


def _parse_pid(value: Any) -> Optional[int]:
    if value is None:
        return None
    try:
        pid = int(value)
    except (TypeError, ValueError):
        text = str(value).strip()
        m = _PROCESS_DISPLAY_RE.match(text)
        if not m:
            if text.isdigit():
                pid = int(text)
            else:
                return None
        else:
            pid = int(m.group("pid"))
    return pid if pid > 0 else None


class WindowsAdapter(DeviceAdapter):

    def __init__(
        self,
        device_id: Optional[str] = None,
        config: Optional[dict[str, Any]] = None,
    ) -> None:
        super().__init__(device_id, config)
        self._native: Optional[HappyWindowsNative] = None
        self._context = None
        self._session = None
        self._enabled_keys: set[str] = set()
        self._enabled_groups: set[int] = set()
        self._target_pid: Optional[int] = _parse_pid((config or {}).get("pid"))
        self._collection_thread: Optional[threading.Thread] = None
        self._stop_event = threading.Event()
        self._query_interval_s = float(
            (config or {}).get("query_interval_seconds", _DEFAULT_QUERY_INTERVAL_S)
        )
        self._session_lock = threading.Lock()
        self._cpu_core_ids: list[int] = []

        if self._device_id:
            try:
                self._ensure_native()
                self._fetch_basic_info()
            except RuntimeError:
                raise
            except Exception as e:
                log(f"Windows 设备信息预取失败: {e}")

    @property
    def platform(self) -> DevicePlatform:
        return DevicePlatform.WINDOWS

    @staticmethod
    def list_devices() -> list[Device]:
        if sys.platform != "win32":
            return []
        try:
            native = HappyWindowsNative()
            context = native.create_context()
            try:
                info = native.get_device_info(context)
            finally:
                native.destroy_context(context)
            device_id = (info.get("device_id") or "").strip()
            model_name = (info.get("name") or device_id or "Windows").strip()
            if not device_id:
                device_id = model_name
            return [
                Device(
                    platform=DevicePlatform.WINDOWS,
                    device_id=device_id,
                    model=model_name,
                    name=model_name,
                    brand="Windows",
                    is_wifi=False,
                    extra=info,
                )
            ]
        except Exception as e:
            log(f"列举 Windows 设备失败: {e}")
            return []

    def _ensure_native(self) -> HappyWindowsNative:
        if self._native is None:
            self._native = HappyWindowsNative()
        return self._native

    def _ensure_context(self):
        native = self._ensure_native()
        if self._context is None:
            self._context = native.create_context()
            native.set_log_callback(self._context, self._on_native_log)
        return self._context

    def _on_native_log(self, level: int, message: str) -> None:
        log(f"[perfdeck_windows][{level}] {message}")

    def _fetch_basic_info(self) -> None:
        native = self._ensure_native()
        ctx = self._ensure_context()
        info = native.get_device_info(ctx)
        local_id = (info.get("device_id") or "").strip()
        model_name = (info.get("name") or local_id or "Windows").strip()
        if not local_id:
            local_id = model_name

        requested = (self._device_id or "").strip()
        if requested and requested != local_id:
            raise RuntimeError(
                f"Windows 设备序列号不匹配: 请求 --device={requested}，本机为 {local_id}"
            )

        self._device_info = {
            "device_id": local_id,
            "model": model_name,
            "brand": "Windows",
            "user": info.get("user") or "",
            "os": f"{info.get('os_major', 0)}.{info.get('os_minor', 0)}.{info.get('os_build', 0)}",
            "cpu_model": info.get("cpu_model") or "",
            "gpu_model": info.get("gpu_model") or "",
            "core": info.get("logical_processors"),
        }
        self._device_id = local_id

    def init_device(self) -> None:
        self._ensure_context()
        self._fetch_basic_info()
        if self._config:
            self._case_name = self._config.get("case_name") or ""
            pid = _parse_pid(self._config.get("pid"))
            if pid:
                self._target_pid = pid
            for key in self._config.get("metrics", []):
                self.enable_metric(True, key)

    def _discover_cpu_core_ids(self) -> list[int]:
        info = self._device_info or {}
        raw = info.get("core") or info.get("logical_processors")
        try:
            count = int(raw or 0)
        except (TypeError, ValueError):
            count = 0
        if count <= 0:
            return []
        return list(range(count))

    def get_metric_defs(self):
        if not self._cpu_core_ids:
            self._cpu_core_ids = self._discover_cpu_core_ids()
        defs = list(WINDOWS_STATIC_METRICS)
        if self._cpu_core_ids:
            defs.extend(build_cpu_core_metric_defs(self._cpu_core_ids, platform="windows"))
        return defs

    def ensure_cpu_core_defs_from_samples(self, samples):
        known = set(self._cpu_core_ids)
        incoming = core_ids_from_samples(samples)
        added = [core_id for core_id in incoming if core_id not in known]
        if not added:
            return []
        self._cpu_core_ids = sorted(known.union(added))
        return build_cpu_core_metric_defs(added, platform="windows")

    def get_package_list(self):
        """返回进程列表：展示 进程名(pid)，并尽量带 exe 图标。"""
        from ..app_entry import AppEntry

        try:
            native = self._ensure_native()
            ctx = self._ensure_context()
            processes = native.enumerate_processes(ctx)
        except Exception as e:
            log(f"枚举 Windows 进程失败: {e}")
            return []
        icon_cache: dict[str, bytes | None] = {}
        entries: list[AppEntry] = []
        for proc in processes:
            if not proc.get("pid"):
                continue
            display = str(proc.get("display") or "").strip()
            if not display:
                continue
            exe_path = str(proc.get("exe_path") or "").strip()
            if exe_path not in icon_cache:
                icon_cache[exe_path] = _exe_icon_png(exe_path) or _default_app_icon_png()
            entries.append(
                AppEntry(
                    id=display,
                    name=str(proc.get("name") or "").strip(),
                    icon_png=icon_cache.get(exe_path),
                )
            )
        return entries

    def set_app_package_name(self, package_name: str) -> None:
        """GUI 传入『进程名(pid)』；内部只使用 pid。"""
        display = str(package_name or "").strip()
        self._config["package"] = display
        pid = _parse_pid(display)
        if pid:
            self._target_pid = pid
            self._config["pid"] = pid

    def enable_metric(self, enabled: bool, metric_key) -> None:
        key = str(metric_key)
        keys = WINDOWS_CONFIG_ALIASES.get(key, (key,))
        for metric in keys:
            if enabled:
                self._enabled_keys.add(metric)
            else:
                self._enabled_keys.discard(metric)
        self._sync_enabled_groups()

    def _groups_for_key(self, key: str) -> tuple[int, ...]:
        groups = WINDOWS_KEY_TO_HPW_GROUPS.get(key)
        if groups:
            return groups
        if key.startswith("cpu_core:") or key.startswith("cpu_freq:"):
            return (HPW_METRIC_CPU,)
        return ()

    def _sync_enabled_groups(self) -> None:
        groups: set[int] = set()
        for key in self._enabled_keys:
            for group in self._groups_for_key(key):
                groups.add(group)
        previous = self._enabled_groups
        self._enabled_groups = groups
        with self._session_lock:
            session = self._session
            native = self._native
            if not session or not native:
                return
            for group in previous - groups:
                try:
                    native.session_enable_metric(session, group, False)
                except Exception as e:
                    log(f"关闭 Windows metric group={group} 失败: {e}")
            for group in groups - previous:
                try:
                    native.session_enable_metric(session, group, True)
                except Exception as e:
                    log(f"启用 Windows metric group={group} 失败: {e}")

    def start_collection(self) -> None:
        pid = self._target_pid or _parse_pid(self._config.get("pid"))
        if not pid:
            raise RuntimeError("Windows 采集需要有效 pid")
        self._target_pid = pid

        native = self._ensure_native()
        ctx = self._ensure_context()

        display = str(self._config.get("package") or "").strip() or f"pid({pid})"
        case = self._case_name or self._config.get("case_name", "")
        self.begin_database_session(
            case_name=case,
            package_name=display,
            test_mode="usb",
        )

        with self._session_lock:
            if self._session:
                try:
                    native.session_stop(self._session)
                except Exception:
                    pass
                native.destroy_session(self._session)
                self._session = None
            session = native.create_session(ctx)
            native.session_set_target_pid(session, pid)
            for group in self._enabled_groups:
                native.session_enable_metric(session, group, True)
            native.session_start(session)
            self._session = session

        self._stop_event.clear()
        self._collection_thread = threading.Thread(
            target=self._collection_worker,
            daemon=True,
            name="windows-collector",
        )
        self._collection_thread.start()

    def stop_collection(self) -> None:
        self._stop_event.set()

        # 先摘掉 session 并停止 native，避免 collection 线程卡在 session_query
        # 时仍持有 _session_lock，导致这里永远等不到锁、进程停不下来。
        native = None
        session = None
        with self._session_lock:
            native = self._native
            session = self._session
            self._session = None

        if native and session:
            try:
                native.session_stop(session)
            except Exception as e:
                log(f"hpw_session_stop 失败: {e}")

        thread = self._collection_thread
        if thread and thread.is_alive():
            thread.join(timeout=5.0)
        self._collection_thread = None

        if native and session:
            try:
                native.destroy_session(session)
            except Exception as e:
                log(f"hpw_destroy_session 失败: {e}")

        self.finish_database_session()

    def _collection_worker(self) -> None:
        native = self._native
        if not native:
            return
        interval = max(0.2, float(self._query_interval_s))
        polls = 0
        while not self._stop_event.is_set():
            loop_start = time.perf_counter()
            try:
                with self._session_lock:
                    session = self._session
                if not session:
                    break
                # query 期间不持锁，否则 stop_collection 无法推进
                snapshot = native.session_query(session)
                samples = parse_windows_snapshot_to_samples(snapshot)
                if samples:
                    self.collect_samples(samples)
                    polls += 1
                    if self._process_data_callback:
                        try:
                            self._process_data_callback(samples)
                        except Exception:
                            traceback.print_exc(file=sys.stderr)
                    if polls == 1 or polls % 10 == 0:
                        log(
                            f"Windows 采样进行中: polls={polls}, "
                            f"samples={len(self._collected_samples)}"
                        )
            except Exception as e:
                log(f"Windows 采样失败: {e}")
                traceback.print_exc(file=sys.stderr)

            elapsed = time.perf_counter() - loop_start
            sleep_s = max(0.0, interval - elapsed)
            if self._stop_event.wait(sleep_s):
                break

    def shutdown(self) -> None:
        try:
            self.stop_collection()
        except Exception:
            pass
        native = self._native
        ctx = self._context
        self._context = None
        self._native = None
        if native and ctx:
            try:
                native.set_log_callback(ctx, None)
            except Exception:
                pass
            try:
                native.destroy_context(ctx)
            except Exception:
                pass


_DEFAULT_APP_ICON_PNG: bytes | None = None


def _hicon_to_png(handle: int) -> bytes | None:
    if not handle:
        return None
    try:
        from PySide6.QtCore import QBuffer, QByteArray, QIODevice
        from PySide6.QtGui import QImage
    except Exception:
        return None
    image = QImage.fromHICON(int(handle))
    if image.isNull():
        return None
    blob = QByteArray()
    buffer = QBuffer(blob)
    buffer.open(QIODevice.WriteOnly)
    image.save(buffer, "PNG")
    buffer.close()
    return bytes(blob) or None


def _exe_icon_png(exe_path: str) -> bytes | None:
    if sys.platform != "win32" or not exe_path:
        return None
    try:
        from ctypes import wintypes
        from ctypes import byref, c_void_p, windll
    except Exception:
        return None
    try:
        large = c_void_p()
        small = c_void_p()
        count = int(windll.shell32.ExtractIconExW(exe_path, 0, byref(large), byref(small), 1))
        handle = large.value or small.value
        if count <= 0 or not handle:
            return None
        data = _hicon_to_png(int(handle))
        if large.value:
            windll.user32.DestroyIcon(wintypes.HICON(large.value))
        if small.value and small.value != large.value:
            windll.user32.DestroyIcon(wintypes.HICON(small.value))
        return data
    except Exception:
        return None


def _default_app_icon_png() -> bytes | None:
    """抽不到 exe 图标时，用系统通用空白程序图标。"""
    global _DEFAULT_APP_ICON_PNG
    if _DEFAULT_APP_ICON_PNG is not None:
        return _DEFAULT_APP_ICON_PNG or None
    data = _system_generic_exe_icon_png() or _drawn_placeholder_icon_png()
    _DEFAULT_APP_ICON_PNG = data or b""
    return data


def _system_generic_exe_icon_png() -> bytes | None:
    if sys.platform != "win32":
        return None
    try:
        from ctypes import Structure, byref, sizeof, windll, wintypes
    except Exception:
        return None

    class SHFILEINFOW(Structure):
        _fields_ = [
            ("hIcon", wintypes.HICON),
            ("iIcon", wintypes.INT),
            ("dwAttributes", wintypes.DWORD),
            ("szDisplayName", wintypes.WCHAR * 260),
            ("szTypeName", wintypes.WCHAR * 80),
        ]

    SHGFI_ICON = 0x00000100
    SHGFI_SMALLICON = 0x00000001
    SHGFI_USEFILEATTRIBUTES = 0x00000010
    FILE_ATTRIBUTE_NORMAL = 0x00000080
    info = SHFILEINFOW()
    try:
        windll.shell32.SHGetFileInfoW(
            ".exe",
            FILE_ATTRIBUTE_NORMAL,
            byref(info),
            sizeof(info),
            SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES,
        )
        handle = int(info.hIcon) if info.hIcon else 0
        data = _hicon_to_png(handle)
        if handle:
            windll.user32.DestroyIcon(wintypes.HICON(handle))
        return data
    except Exception:
        return None


def _drawn_placeholder_icon_png() -> bytes | None:
    try:
        from PySide6.QtCore import QBuffer, QByteArray, QIODevice, QRectF, Qt
        from PySide6.QtGui import QColor, QImage, QPainter, QPen
    except Exception:
        return None
    image = QImage(16, 16, QImage.Format_ARGB32)
    image.fill(0)
    painter = QPainter(image)
    painter.setRenderHint(QPainter.Antialiasing)
    painter.setBrush(QColor("#E8E8E8"))
    painter.setPen(QPen(QColor("#9A9A9A"), 1))
    painter.drawRoundedRect(QRectF(1.5, 1.5, 13, 13), 2.5, 2.5)
    painter.setBrush(QColor("#C8C8C8"))
    painter.setPen(Qt.NoPen)
    painter.drawRect(QRectF(2.5, 2.5, 11, 3))
    painter.end()
    blob = QByteArray()
    buffer = QBuffer(blob)
    buffer.open(QIODevice.WriteOnly)
    image.save(buffer, "PNG")
    buffer.close()
    return bytes(blob) or None
