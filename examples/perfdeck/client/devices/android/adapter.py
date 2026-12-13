from __future__ import annotations

import sys
import time
import threading
from pathlib import Path
from typing import Any, Callable, Optional

_root = Path(__file__).resolve().parent.parent.parent
if _root.name == "HappyClient" and str(_root) not in sys.path:
    sys.path.insert(0, str(_root))
from paths import default_screenshot_cache_dir
from test_spec import TestMode
from metric import (
    ANDROID_STATIC_METRICS,
    DynamicMetricType,
    MetricDef,
    MetricSample,
    build_cpu_core_metric_defs,
    build_gpu_counter_metric_defs,
    parse_android_performance_to_samples,
)
from metric.android import Metric, core_ids_from_samples, parse_cpu_id_list
from log import log, log_detail
from notification import StatusLevel, notify

from ..base import Device, DevicePlatform, DeviceAdapter

from . import init as android_init
from . import utils

# 与 HappyAndroidDaemon/daemon.cpp 中 k_client_port 保持一致（Client<->Daemon）
DEFAULT_FORWARD_AND_REVERSE_PORT = 9999
DEFAULT_FORWARD_LOCAL_PORT_START = 12000
DEFAULT_FORWARD_LOCAL_PORT_END = 12500

class AndroidAdapter(DeviceAdapter):

    def __init__(
        self,
        device_id: Optional[str] = None,
        config: Optional[dict[str, Any]] = None,
    ) -> None:
        super().__init__(device_id, config)
        self._client: Any = None
        self._device: Any = None
        self._enabled_metric_keys: list[str] = []
        self._gpu_group_infos: Any = None
        self._test_mode = None
        self._device_daemon_port = DEFAULT_FORWARD_AND_REVERSE_PORT
        # 0 表示尚未做 adb forward；真正可连的是 12000-12500 上的本地口，不是设备 9999。
        self._host_forward_port = 0
        self._daemon_ready = False
        self._forward_local_port_start = DEFAULT_FORWARD_LOCAL_PORT_START
        self._forward_local_port_end = DEFAULT_FORWARD_LOCAL_PORT_END
        self._package_list = []
        self._screenshot_output_dir = default_screenshot_cache_dir() / str(self._device_id)
        self._selected_gpu_metrics: list[tuple[int, int]] = []
        self._test_package_name: str = ""
        self._gpu_id_to_key: dict[tuple[int, int], str] = {}
        self._cpu_core_ids: list[int] = []

        if not self._device_id:
            msg = "设备id为空"
            log(msg)
            notify(StatusLevel.ERROR, msg)
            raise RuntimeError(msg)

        # 连接 ADB 并解析当前设备；若 client.device(serial) 返回 None，则遍历 adb devices
        utils.start_adb_server_if_needed()
        client = utils.get_ppadb_client()
        if client is None:
            msg = "无法连接 ADB 服务（ppadb 未安装或 adb server 未启动）"
            log(msg)
            notify(StatusLevel.ERROR, msg)
            raise RuntimeError(msg)
        
        device = client.device(self._device_id)
        ready_serials = set(utils.list_ready_adb_serials())
        if device is not None and getattr(device, "serial", "") not in ready_serials:
            device = None
        if device is None:
            candidates = client.devices()
            for d in candidates:
                serial = getattr(d, "serial", "") or ""
                if serial not in ready_serials:
                    continue
                try:
                    hardware = utils.get_device_serial_no_from_properties(d)
                except Exception:
                    continue
                if self._device_id in (serial, hardware):
                    device = d
                    if utils.is_device_wifi_connected(device):
                        self._is_wifi_connected = True
                    break
        if device is None:
            msg = (
                f"设备 {self._device_id} 未通过 USB 连接或者远程连接已断开，请通过 USB 连接设备"
            )
            log(msg)
            notify(StatusLevel.ERROR, msg)
            raise RuntimeError(msg)

        self._client = client
        self._device = device

        self._device_info = self.get_device_info()

        if self._config:
            self._case_name = self._config.get("case_name") or ""
            self._test_mode = self._config.get("test_mode")
            self._test_package_name = self._config.get("package")
            for key in self._config.get("metrics", []):
                self._enabled_metric_keys.append(str(key))

        from .test import AndroidTest
        self._test = AndroidTest(self)

    def screenshot_output_dir(self) -> Path:
        return self._screenshot_output_dir

    @property
    def platform(self) -> DevicePlatform:
        return DevicePlatform.ANDROID

    @staticmethod
    def list_devices() -> list[Device]:
        utils.start_adb_server_if_needed()
        client = utils.get_ppadb_client()
        if client is None:
            return []
        ready_serials = set(utils.list_ready_adb_serials())
        if not ready_serials:
            return []
        try:
            raw = client.devices()
        except Exception:
            return []
        devices: list[Device] = []
        for device in raw:
            serial = getattr(device, "serial", "") or ""
            if serial not in ready_serials:
                continue
            try:
                is_wifi = utils.is_device_wifi_connected(device)
                if is_wifi:
                    device_id = utils.get_device_serial_no_from_properties(device)
                else:
                    device_id = serial
                props = device.get_properties()
                devices.append(
                    Device(
                        platform=DevicePlatform.ANDROID,
                        device_id=device_id,
                        model=props.get("ro.product.model"),
                        name=props.get("ro.product.device"),
                        brand=props.get("ro.product.brand"),
                        is_wifi=is_wifi,
                        extra={},
                    )
                )
            except Exception:
                continue
        return devices

    def get_device_info(self) -> dict[str, str]:
        if self._device_info:
            return self._device_info
        else:
            self._device_info = {
            "serial_no": self._device.get_serial_no(),
            "model": self._device.get_properties().get("ro.product.model"),
            "name": self._device.get_properties().get("ro.product.device"),
            "brand": self._device.get_properties().get("ro.product.brand"),
            "android_version": self._device.get_properties().get("ro.build.version.release"),
            "sdk_version": self._device.get_properties().get("ro.build.version.sdk"),
            "manufacturer": self._device.get_properties().get("ro.product.manufacturer"),
            "soc_model": self._device.get_properties().get("ro.soc.model"),
            "gpu_model": utils.get_gpu_model(self),
            }
            return self._device_info
        
    def set_app_package_name(self, package_name: str) -> None:
        self._test_package_name = package_name
    
    def get_test_package_name(self) -> str:
        return self._test_package_name
    
    def set_test_mode(self, test_mode: TestMode) -> None:
        self._test_mode = test_mode

    def set_metrics(self, metrics: list[Metric]) -> None:
        self._collection_metrics = metrics

    def refresh_daemon_forward(self, *, recreate: bool = False) -> bool:
        """建立或重建到设备 daemon 的 adb forward，成功后写入 _host_forward_port。"""
        try:
            if not utils.ensure_wifi_adb_alive(self):
                raise RuntimeError("WiFi ADB 重连失败")
            utils.ensure_device_forward_port(
                self,
                remote_port=self._device_daemon_port,
                local_port_start=self._forward_local_port_start,
                local_port_end=self._forward_local_port_end,
                recreate=recreate,
            )
            return int(self._host_forward_port or 0) > 0
        except Exception as e:
            log_detail(self._case_name, self._device_id, f"端口映射失败: {e}")
            return False

    def enable_metric(self, enable: bool, metric_key) -> None:
        """统一的指标开关入口：接受 metric key 字符串或 Metric enum。"""
        if not self._daemon_ready:
            return
        from metric import (
            MetricRegistry, DynamicMetricType, ANDROID_KEY_TO_DAEMON_METRIC,
        )

        # 兼容直接传 Metric enum（内部调用）
        if isinstance(metric_key, Metric):
            self._test.send_enable_metric(enable, metric_key.to_pb())
            return

        key = str(metric_key)
        registry = MetricRegistry.get_instance()
        metric_def = registry.get_by_key(key)

        if metric_def is not None and metric_def.is_dynamic:
            dd = metric_def.dynamic_def
            if dd is not None and dd.type in (
                DynamicMetricType.CPU_CORE,
                DynamicMetricType.CPU_FREQ,
            ):
                if enable:
                    self._test.send_enable_metric(True, Metric.CPU_USAGE.to_pb())
                return
            if dd is not None and dd.type == DynamicMetricType.GPU_COUNTER:
                before_count = len(self._selected_gpu_metrics)
                self.enable_gpu_metric(enable, dd.group_id, dd.series_id)
                after_count = len(self._selected_gpu_metrics)
                if before_count == 0 and after_count > 0:
                    self._test.send_enable_metric(True, Metric.GPU_COUNTER.to_pb())
                elif before_count > 0 and after_count == 0:
                    self._test.send_enable_metric(False, Metric.GPU_COUNTER.to_pb())
        else:
            pb_metric = ANDROID_KEY_TO_DAEMON_METRIC.get(key)
            if pb_metric:
                self._test.send_enable_metric(enable, pb_metric.to_pb())

    def enable_gpu_metric(self, enable: bool, group_id: int, metric_id: int) -> None:
        key = (group_id, metric_id)
        if enable:
            if key not in self._selected_gpu_metrics:
                self._selected_gpu_metrics.append(key)
        else:
            if key in self._selected_gpu_metrics:
                self._selected_gpu_metrics.remove(key)
        self._test.send_enable_gpu_metric(enable, group_id, metric_id)

    # todo
    def set_selected_gpu_metrics(self, metrics: list[tuple[int, int]]) -> None:
        self._selected_gpu_metrics = list(metrics)

    def invalidate_package_list(self) -> None:
        self._package_list = []

    def get_package_list(self):
        if self._package_list:
            return self._package_list
        from .app_list import list_android_app_entries
        self._package_list = list_android_app_entries(self)
        return self._package_list

    def init_device(self) -> None:
        android_init.init_android_device(self)
        self._daemon_ready = True
        self.connect_to_daemon()
        # 命令行模式：从 config 传入的指标，在初始化时启用
        if self._enabled_metric_keys:
            self._enable_metrics_from_keys(self._enabled_metric_keys)

    def _enable_metrics_from_keys(self, keys: list[str]) -> None:
        """根据 metric key 列表启用对应的 daemon 采集指标。"""
        from metric import ANDROID_KEY_TO_DAEMON_METRIC
        enabled_daemon_metrics: set[Metric] = set()
        for key in keys:
            daemon_metric = ANDROID_KEY_TO_DAEMON_METRIC.get(key)
            if daemon_metric and daemon_metric not in enabled_daemon_metrics:
                enabled_daemon_metrics.add(daemon_metric)
                if daemon_metric == Metric.GPU_COUNTER:
                    self.enable_all_gpu_counter_metrics()
                else:
                    self.enable_metric(True, daemon_metric)

    def connect_to_daemon(self) -> None:
        self._test.connect_socket()

    def get_gpu_counter_metrics(self):
        self._gpu_group_infos = self._test.get_gpu_counter_metrics()
        self._build_gpu_id_to_key()
        return self._gpu_group_infos

    def _build_gpu_id_to_key(self) -> None:
        """从 gpu_group_infos 构建 (group_id, metric_id) → key 映射。"""
        self._gpu_id_to_key = {}
        if not self._gpu_group_infos:
            return
        prefix = DynamicMetricType.GPU_COUNTER.value
        for group_info in self._gpu_group_infos:
            group_id = int(getattr(group_info, "id", 0))
            group_name = str(getattr(group_info, "name", "")).strip() or f"GPU Group {group_id}"
            for metric_info in getattr(group_info, "metricInfos", []):
                series_id = int(getattr(metric_info, "id", 0))
                metric_name = str(getattr(metric_info, "name", "")).strip() or f"Metric {series_id}"
                self._gpu_id_to_key[(group_id, series_id)] = f"{prefix}:{group_name}:{metric_name}"

    def _discover_cpu_core_ids(self) -> list[int]:
        """从 sysfs /proc/stat 探测逻辑核号，供指标树和图表预注册。"""
        try:
            present = utils.shell(self, "cat /sys/devices/system/cpu/present")
            ids = parse_cpu_id_list(present)
            if ids:
                return ids
        except Exception:
            pass
        try:
            possible = utils.shell(self, "cat /sys/devices/system/cpu/possible")
            ids = parse_cpu_id_list(possible)
            if ids:
                return ids
        except Exception:
            pass
        try:
            stat_text = utils.shell(self, "cat /proc/stat")
        except Exception:
            return []
        ids: list[int] = []
        for line in (stat_text or "").splitlines():
            if not line.startswith("cpu") or len(line) < 4 or not line[3].isdigit():
                continue
            digits = []
            for ch in line[3:]:
                if ch.isdigit():
                    digits.append(ch)
                else:
                    break
            if digits:
                ids.append(int("".join(digits)))
        return sorted(set(ids))

    def get_metric_defs(self) -> list[MetricDef]:
        """返回该设备支持的全部指标定义（静态 + 已发现的动态 GPU Counter / 各核 CPU）。"""
        if not self._cpu_core_ids:
            self._cpu_core_ids = self._discover_cpu_core_ids()
        defs = list(ANDROID_STATIC_METRICS)
        if self._gpu_group_infos:
            defs.extend(build_gpu_counter_metric_defs(self._gpu_group_infos))
        if self._cpu_core_ids:
            defs.extend(build_cpu_core_metric_defs(self._cpu_core_ids))
        return defs

    def ensure_cpu_core_defs_from_samples(self, samples: list[MetricSample]) -> list[MetricDef]:
        """热插拔或探测失败时，按首包补注册各核指标。"""
        known = set(self._cpu_core_ids)
        incoming = core_ids_from_samples(samples)
        added = [core_id for core_id in incoming if core_id not in known]
        if not added:
            return []
        self._cpu_core_ids = sorted(known.union(added))
        return build_cpu_core_metric_defs(added)

    def parse_to_samples(self, raw_data) -> list[MetricSample]:
        """将 protobuf Performance 解包为统一的 MetricSample 列表。"""
        base_ts = getattr(self, "_base_perf_timestamp_ns", 0)
        return parse_android_performance_to_samples(raw_data, base_ts, self._gpu_id_to_key)

    def enable_all_gpu_counter_metrics(self) -> None:
        self.enable_metric(True, Metric.GPU_COUNTER)
        if self._gpu_group_infos is None:
            self._gpu_group_infos = self._test.get_gpu_counter_metrics()
            self._build_gpu_id_to_key()
        for group_info in self._gpu_group_infos:
            for metric_info in group_info.metricInfos:
                self.enable_gpu_metric(True, group_info.id, metric_info.id)

    def _database_session_test_mode(self) -> str:
        tm = self._test_mode
        if tm is None:
            s = str(self._config.get("test_mode") or "").strip().lower()
            return s or "usb"
        return str(getattr(tm, "value", tm))

    def start_collection(self) -> None:
        case = (self._case_name or self._config.get("case_name") or "").strip()
        pkg = (self.get_test_package_name() or self._config.get("package") or "").strip()
        self.begin_database_session(
            case_name=case,
            package_name=pkg,
            test_mode=self._database_session_test_mode(),
            session_id=self.get_session_id() or None,
        )
        try:
            self._test.start()
        except Exception:
            self.finish_database_session()
            raise

    def stop_collection(self) -> None:
        try:
            self._test.end()
        finally:
            self.finish_database_session()

    # 命令行模式需要手动断开连接
    def disconnect(self) -> None:
        self._test.disconnect_from_daemon()

    def shutdown(self) -> None:
        from .test import _SCREENSHOT_WORKER_POOL
        _SCREENSHOT_WORKER_POOL.shutdown(wait=False)

    def clear_collected_data(self) -> None:
        super().clear_collected_data()
        # Android 额外清理 collector 内部的截图输出目录缓存等（如需要可扩展）

    def set_screenshot_interval(self, interval: int) -> None:
        self._test.send_set_screenshot_interval_req(interval)

    def set_power_interval(self, interval_s: float) -> None:
        ms = int(round(float(interval_s) * 1000))
        self._test.send_set_power_interval_req(ms)