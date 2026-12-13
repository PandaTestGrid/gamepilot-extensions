"""ctypes 绑定 HappyWindowsDll（perfdeck_windows.dll）。"""

from __future__ import annotations

import sys
from ctypes import (
    POINTER,
    CFUNCTYPE,
    Structure,
    byref,
    c_char,
    c_char_p,
    c_double,
    c_int32,
    c_uint16,
    c_uint32,
    c_uint64,
    c_void_p,
    cdll,
    sizeof,
)
from pathlib import Path
from typing import Any, Callable, Optional

from paths import deps_dir

HPW_OK = 0
HPW_ERROR_INVALID_ARGUMENT = -1
HPW_ERROR_FAILED = -2
HPW_ERROR_BUFFER_TOO_SMALL = -3

HPW_MAX_FRAME_TIMES = 1000
HPW_MAX_CPU_CORES = 256
HPW_SNAPSHOT_VERSION = 10

HPW_LOG_DEBUG = 1
HPW_LOG_INFO = 2
HPW_LOG_WARN = 3
HPW_LOG_ERROR = 4

HpwLogCallback = CFUNCTYPE(None, c_int32, c_char_p, c_void_p)


class HpwDeviceInfo(Structure):
    _fields_ = [
        ("struct_size", c_uint32),
        ("version", c_uint32),
        ("device_id", c_char * 64),
        ("name", c_char * 128),
        ("user", c_char * 128),
        ("cpu_model", c_char * 128),
        ("gpu_model", c_char * 256),
        ("os_major", c_uint32),
        ("os_minor", c_uint32),
        ("os_build", c_uint32),
        ("logical_processors", c_uint32),
        ("processor_architecture", c_uint16),
        ("reserved0", c_uint16),
        ("total_physical_bytes", c_uint64),
        ("available_physical_bytes", c_uint64),
        ("pdh_available", c_uint32),
        ("gpu_engine_counter_available", c_uint32),
        ("presentmon_embedded", c_uint32),
        ("presentmon_external_supported", c_uint32),
    ]


class HpwProcessInfo(Structure):
    _fields_ = [
        ("struct_size", c_uint32),
        ("version", c_uint32),
        ("pid", c_uint32),
        ("parent_pid", c_uint32),
        ("session_id", c_uint32),
        ("thread_count", c_uint32),
        ("start_time_ns", c_uint64),
        ("name", c_char * 260),
        ("exe_path", c_char * 1024),
    ]


class HpwMetricFps(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("fps", c_double),
        ("frame_time_ms", c_double),
        ("tp90_fps", c_double),
    ]


class HpwMetricMemory(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("working_set_bytes", c_uint64),
        ("private_bytes", c_uint64),
        ("virtual_bytes", c_uint64),
    ]


class HpwCpuCoreSample(Structure):
    _fields_ = [
        ("core_id", c_uint32),
        ("reserved", c_uint32),
        ("usage_percent", c_double),
        ("frequency_mhz", c_double),
    ]


class HpwMetricCpu(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("cpu_percent", c_double),
        ("total_available", c_uint32),
        ("total_cpu_percent", c_double),
        ("core_count", c_uint32),
        ("cores_available", c_uint32),
        ("cores", HpwCpuCoreSample * HPW_MAX_CPU_CORES),
    ]


class HpwMetricGpuTemperature(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("temperature_c", c_double),
    ]


class HpwMetricGpuUtilization(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("utilization_percent", c_double),
    ]


class HpwMetricGpuMemUtilization(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("mem_utilization_percent", c_double),
    ]


class HpwMetricGpuFrequency(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("frequency_mhz", c_double),
    ]


class HpwFrameTiming(Structure):
    _fields_ = [
        ("start_time_ns", c_uint64),
        ("duration_ms", c_double),
    ]


class HpwMetricFrameTimes(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("count", c_uint32),
        ("truncated", c_uint32),
        ("frames", HpwFrameTiming * HPW_MAX_FRAME_TIMES),
    ]


class HpwMetricJank(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("big_jank", c_uint32),
        ("normal_jank", c_uint32),
    ]


class HpwMetricSmooth(Structure):
    _fields_ = [
        ("available", c_uint32),
        ("smooth_percent", c_double),
    ]


class HpwMetricSnapshot(Structure):
    _fields_ = [
        ("struct_size", c_uint32),
        ("version", c_uint32),
        ("timestamp_ns", c_uint64),
        ("fps", HpwMetricFps),
        ("memory", HpwMetricMemory),
        ("cpu", HpwMetricCpu),
        ("gpu_temperature", HpwMetricGpuTemperature),
        ("gpu_utilization", HpwMetricGpuUtilization),
        ("gpu_mem_utilization", HpwMetricGpuMemUtilization),
        ("gpu_frequency", HpwMetricGpuFrequency),
        ("frame_times", HpwMetricFrameTimes),
        ("jank", HpwMetricJank),
        ("smooth", HpwMetricSmooth),
    ]


def default_dll_path() -> Path:
    return deps_dir() / "windows" / "perfdeck_windows.dll"


def _decode_c_chars(buf: bytes | Any) -> str:
    if isinstance(buf, bytes):
        return buf.split(b"\x00", 1)[0].decode("utf-8", errors="replace")
    raw = bytes(buf)
    return raw.split(b"\x00", 1)[0].decode("utf-8", errors="replace")


class HappyWindowsNative:
    """加载并调用 perfdeck_windows.dll。"""

    def __init__(self, dll_path: Optional[Path] = None) -> None:
        if sys.platform != "win32":
            raise RuntimeError("HappyWindowsDll 仅支持 Windows")
        path = Path(dll_path) if dll_path else default_dll_path()
        if not path.is_file():
            raise FileNotFoundError(f"未找到 Windows 采集 DLL: {path}")
        self._path = path
        self._dll = cdll.LoadLibrary(str(path))
        self._bind()
        self._log_callback_ref: Any = None

    def _bind(self) -> None:
        d = self._dll
        d.hpw_get_version.restype = c_char_p
        d.hpw_get_version.argtypes = []

        d.hpw_create_context.restype = c_int32
        d.hpw_create_context.argtypes = [POINTER(c_void_p)]

        d.hpw_destroy_context.restype = None
        d.hpw_destroy_context.argtypes = [c_void_p]

        d.hpw_get_last_error.restype = c_char_p
        d.hpw_get_last_error.argtypes = [c_void_p]

        d.hpw_set_log_callback.restype = None
        d.hpw_set_log_callback.argtypes = [c_void_p, HpwLogCallback, c_void_p]

        d.hpw_get_device_info.restype = c_int32
        d.hpw_get_device_info.argtypes = [c_void_p, POINTER(HpwDeviceInfo)]

        d.hpw_enumerate_processes.restype = c_int32
        d.hpw_enumerate_processes.argtypes = [
            c_void_p,
            POINTER(HpwProcessInfo),
            c_uint32,
            POINTER(c_uint32),
        ]

        d.hpw_create_session.restype = c_int32
        d.hpw_create_session.argtypes = [c_void_p, POINTER(c_void_p)]

        d.hpw_destroy_session.restype = None
        d.hpw_destroy_session.argtypes = [c_void_p]

        d.hpw_session_set_target_pid.restype = c_int32
        d.hpw_session_set_target_pid.argtypes = [c_void_p, c_uint32]

        d.hpw_session_enable_metric.restype = c_int32
        d.hpw_session_enable_metric.argtypes = [c_void_p, c_int32, c_int32]

        d.hpw_session_start.restype = c_int32
        d.hpw_session_start.argtypes = [c_void_p]

        d.hpw_session_query.restype = c_int32
        d.hpw_session_query.argtypes = [c_void_p, POINTER(HpwMetricSnapshot)]

        d.hpw_session_stop.restype = c_int32
        d.hpw_session_stop.argtypes = [c_void_p]

    @property
    def path(self) -> Path:
        return self._path

    def get_version(self) -> str:
        raw = self._dll.hpw_get_version()
        return raw.decode("utf-8", errors="replace") if raw else ""

    def create_context(self) -> c_void_p:
        ctx = c_void_p()
        self._check(self._dll.hpw_create_context(byref(ctx)), None, "hpw_create_context")
        return ctx

    def destroy_context(self, context: c_void_p) -> None:
        if context:
            self._dll.hpw_destroy_context(context)

    def last_error(self, context: Optional[c_void_p]) -> str:
        if not context:
            return ""
        raw = self._dll.hpw_get_last_error(context)
        return raw.decode("utf-8", errors="replace") if raw else ""

    def set_log_callback(
        self,
        context: c_void_p,
        callback: Optional[Callable[[int, str], None]],
    ) -> None:
        if callback is None:
            self._dll.hpw_set_log_callback(context, HpwLogCallback(), None)
            self._log_callback_ref = None
            return

        def _bridge(level: int, message: bytes | None, _user: Any) -> None:
            text = ""
            if message:
                text = message.decode("utf-8", errors="replace")
            try:
                callback(int(level), text)
            except Exception:
                pass

        self._log_callback_ref = HpwLogCallback(_bridge)
        self._dll.hpw_set_log_callback(context, self._log_callback_ref, None)

    def get_device_info(self, context: c_void_p) -> dict[str, Any]:
        info = HpwDeviceInfo()
        info.struct_size = c_uint32(sizeof_device_info())
        self._check(self._dll.hpw_get_device_info(context, byref(info)), context, "hpw_get_device_info")
        return {
            "device_id": _decode_c_chars(info.device_id),
            "name": _decode_c_chars(info.name),
            "user": _decode_c_chars(info.user),
            "cpu_model": _decode_c_chars(info.cpu_model),
            "gpu_model": _decode_c_chars(info.gpu_model),
            "os_major": int(info.os_major),
            "os_minor": int(info.os_minor),
            "os_build": int(info.os_build),
            "logical_processors": int(info.logical_processors),
            "total_physical_bytes": int(info.total_physical_bytes),
            "available_physical_bytes": int(info.available_physical_bytes),
            "pdh_available": int(info.pdh_available),
            "gpu_engine_counter_available": int(info.gpu_engine_counter_available),
            "presentmon_embedded": int(info.presentmon_embedded),
        }

    def enumerate_processes(self, context: c_void_p, capacity: int = 4096) -> list[dict[str, Any]]:
        if capacity <= 0:
            capacity = 4096
        arr = (HpwProcessInfo * capacity)()
        for i in range(capacity):
            arr[i].struct_size = c_uint32(sizeof_process_info())
        count = c_uint32(0)
        rc = self._dll.hpw_enumerate_processes(context, arr, c_uint32(capacity), byref(count))
        if rc == HPW_ERROR_BUFFER_TOO_SMALL:
            return self.enumerate_processes(context, capacity=max(int(count.value) + 64, capacity * 2))
        self._check(rc, context, "hpw_enumerate_processes")
        out: list[dict[str, Any]] = []
        for i in range(int(count.value)):
            p = arr[i]
            name = _decode_c_chars(p.name)
            out.append(
                {
                    "pid": int(p.pid),
                    "parent_pid": int(p.parent_pid),
                    "name": name,
                    "exe_path": _decode_c_chars(p.exe_path),
                    "display": f"{name}({int(p.pid)})" if name else f"pid({int(p.pid)})",
                }
            )
        out.sort(key=lambda x: (x["name"].lower(), x["pid"]))
        return out

    def create_session(self, context: c_void_p) -> c_void_p:
        session = c_void_p()
        self._check(self._dll.hpw_create_session(context, byref(session)), context, "hpw_create_session")
        return session

    def destroy_session(self, session: c_void_p) -> None:
        if session:
            self._dll.hpw_destroy_session(session)

    def session_set_target_pid(self, session: c_void_p, pid: int) -> None:
        self._check(
            self._dll.hpw_session_set_target_pid(session, c_uint32(pid)),
            None,
            "hpw_session_set_target_pid",
        )

    def session_enable_metric(self, session: c_void_p, metric_group: int, enable: bool) -> None:
        self._check(
            self._dll.hpw_session_enable_metric(
                session, c_int32(metric_group), c_int32(1 if enable else 0)
            ),
            None,
            "hpw_session_enable_metric",
        )

    def session_start(self, session: c_void_p) -> None:
        self._check(self._dll.hpw_session_start(session), None, "hpw_session_start")

    def session_stop(self, session: c_void_p) -> None:
        self._check(self._dll.hpw_session_stop(session), None, "hpw_session_stop")

    def session_query(self, session: c_void_p) -> HpwMetricSnapshot:
        snapshot = HpwMetricSnapshot()
        snapshot.struct_size = c_uint32(sizeof_snapshot())
        self._check(self._dll.hpw_session_query(session, byref(snapshot)), None, "hpw_session_query")
        if int(snapshot.version) != HPW_SNAPSHOT_VERSION:
            raise RuntimeError(
                f"HpwMetricSnapshot version mismatch: got {int(snapshot.version)}, "
                f"expected {HPW_SNAPSHOT_VERSION}"
            )
        return snapshot

    def _check(self, rc: int, context: Optional[c_void_p], api: str) -> None:
        if int(rc) == HPW_OK:
            return
        detail = self.last_error(context) if context else ""
        raise RuntimeError(f"{api} failed (rc={rc})" + (f": {detail}" if detail else ""))


def sizeof_device_info() -> int:
    return int(sizeof(HpwDeviceInfo))


def sizeof_process_info() -> int:
    return int(sizeof(HpwProcessInfo))


def sizeof_snapshot() -> int:
    return int(sizeof(HpwMetricSnapshot))
