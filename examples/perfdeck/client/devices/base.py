from __future__ import annotations

from abc import ABC, abstractmethod
from dataclasses import dataclass
from enum import Enum
from typing import Any, Optional, TYPE_CHECKING

if TYPE_CHECKING:
    from metric import MetricDef, MetricSample


class DevicePlatform(str, Enum):
    ANDROID = "android"
    IOS = "ios"
    WINDOWS = "windows"
    UNKNOWN = "unknown"


@dataclass
class Device:
    platform: DevicePlatform
    device_id: str
    model: Optional[str] = None
    name: Optional[str] = None
    brand: Optional[str] = None
    is_wifi: bool = False
    extra: dict[str, Any] = None

    def __post_init__(self) -> None:
        if self.extra is None:
            self.extra = {}

    def __str__(self) -> str:
        parts = [f"{self.platform.value}设备  序列号：{self.device_id}  "]
        if self.model:
            parts.append(f"机型：{self.model}  ")
        if self.name:
            parts.append(f"名称：{self.name}  ")
        if self.brand:
            parts.append(f"品牌：{self.brand}  ")
        if self.is_wifi:
            parts.append(f"连接方式：WiFi  ")
        else:
            parts.append(f"连接方式：USB  ")
        return " ".join(parts)


class DeviceAdapter(ABC):

    def __init__(
        self,
        device_id: Optional[str] = None,
        config: Optional[dict[str, Any]] = None,
    ) -> None:
        self._device_id = device_id
        self._config: dict[str, Any] = config or {}
        self._case_name: str = ""
        self._device_info: dict[str, Any] = {}
        self._is_wifi_connected: bool = False
        self._process_data_callback: Any = None
        self._screenshot_ui_callback: Any = None
        self._db_session_active: bool = False
        self._collected_samples: list[MetricSample] = []
        self._screenshot_paths_by_time: dict[int, str] = {}

    @property
    @abstractmethod
    def platform(self) -> DevicePlatform:
        pass

    @property
    def device_id(self) -> Optional[str]:
        return self._device_id

    @abstractmethod
    def list_devices(self) -> list[Device]:
        pass

    def get_run_config(self) -> dict[str, Any]:
        cfg = self._config
        cfg["platform"] = self.platform.value
        return cfg

    def get_device_info(self) -> dict[str, Any]:
        return self._device_info

    def get_test_package_name(self) -> str:
        return self._config.get("package", "")

    def set_app_package_name(self, package_name: str) -> None:
        self._config["package"] = package_name

    def set_process_data_callback(self, callback) -> None:
        self._process_data_callback = callback

    def set_screenshot_ui_callback(self, callback) -> None:
        self._screenshot_ui_callback = callback

    def is_wifi_connected(self) -> bool:
        return self._is_wifi_connected

    @abstractmethod
    def get_metric_defs(self) -> list[MetricDef]:
        """返回该设备支持的全部指标定义（静态 + 动态）。"""
        ...

    def parse_to_samples(self, raw_data: Any) -> list[MetricSample]:
        """将平台特有的原始数据解包为统一的 MetricSample 列表。"""
        return []

    @abstractmethod
    def get_package_list(self):
        """获取设备上已安装应用列表（包名或 AppEntry）。"""
        ...

    @abstractmethod
    def enable_metric(self, enabled: bool, metric_key) -> None:
        """启用/禁用指标采集。"""
        ...

    def enable_gpu_metric(self, enable: bool, group_id: int, metric_id: int) -> None:
        """启用/禁用 GPU Counter 指标。"""
        pass

    def get_gpu_counter_metrics(self):
        """获取 GPU Counter 布局信息。"""
        return None

    def set_metrics(self, metrics) -> None:
        """设置采集指标列表。"""
        pass

    def set_test_mode(self, test_mode) -> None:
        """设置测试模式。"""
        pass

    def set_screenshot_interval(self, interval: int) -> None:
        """设置截图间隔（秒）。"""
        pass

    def set_power_interval(self, interval_s: float) -> None:
        """设置功耗采集间隔（秒）。"""
        pass

    def disconnect(self) -> None:
        """断开与设备的连接。"""
        self.stop_collection()

    def shutdown(self) -> None:
        """释放所有资源（线程池、连接等），应用退出前调用。"""
        pass

    def get_session_id(self) -> str:
        return str(self.get_run_config().get("session_id", "") or "").strip()

    def prepare_session_id(self, preferred: str | None = None) -> str:
        """新一次采集前生成 session_id（与 CLI 相同规则），写入 get_run_config() 返回的字典。"""
        cfg = self.get_run_config()
        cfg.pop("session_id", None)
        from session import ensure_session_id_in_config_dict

        return ensure_session_id_in_config_dict(cfg, preferred=preferred)

    def init_device(self) -> None:
        pass

    # ------------------------------------------------------------------
    # 统一数据采集与持久化（两平台共用）
    # ------------------------------------------------------------------

    def collect_samples(self, samples: list[MetricSample]) -> None:
        """采集回调：缓存到内存 + 持久化到数据库。"""
        if not samples:
            return
        self._collected_samples.extend(samples)
        self._persist_samples(samples)

    def record_screenshot(self, ts_ns: int, file_path: str) -> None:
        """记录截图映射：缓存到内存 + 持久化到数据库 + UI 回调。"""
        self._screenshot_paths_by_time[int(ts_ns)] = file_path
        self._persist_screenshot_mapping(ts_ns, file_path)
        cb = self._screenshot_ui_callback
        if cb:
            try:
                cb(file_path, int(ts_ns))
            except Exception:
                pass

    def clear_collected_data(self) -> None:
        """清空内存中的采集数据。"""
        self._collected_samples.clear()
        self._screenshot_paths_by_time.clear()

    def _clean_screenshot_cache(self) -> None:
        """同步清理当前设备的截图缓存目录（在新采集开始前调用）。"""
        import shutil
        from paths import default_screenshot_cache_dir

        device_id = self._device_id
        if not device_id:
            return
        cache_dir = default_screenshot_cache_dir() / str(device_id)
        if cache_dir.is_dir():
            shutil.rmtree(str(cache_dir), ignore_errors=True)
        self._screenshot_paths_by_time.clear()

    def get_screenshot_paths_snapshot(self) -> dict[int, str]:
        return dict(self._screenshot_paths_by_time)

    # ------------------------------------------------------------------
    # 统一导出（两平台共用）
    # ------------------------------------------------------------------

    def export(
        self,
        export_name: str,
        export_path: str,
        time_range: tuple[float, float] | None = None,
        base_timestamp_ns: int | None = None,
    ) -> None:
        """导出 CSV + 截图 zip。优先从内存，内存为空则从数据库加载。"""
        samples = self._collected_samples
        shot_map = dict(self._screenshot_paths_by_time)

        if not samples:
            sid = self.get_session_id()
            if sid:
                from database.session_load import load_session_samples, load_session_screenshots
                samples, _ = load_session_samples(session_id=sid)
                shot_map = load_session_screenshots(session_id=sid)
                if samples:
                    # 回落加载后同步到内存，便于 CLI 统计样本数
                    self._collected_samples = list(samples)
                    if shot_map:
                        self._screenshot_paths_by_time.update(shot_map)

        self.export_samples(
            self.get_run_config(),
            samples,
            export_path,
            export_name,
            screenshot_paths=shot_map,
            time_range=time_range,
            base_timestamp_ns=base_timestamp_ns,
        )

    @staticmethod
    def export_samples(
        config: dict[str, Any],
        samples,
        export_path: str,
        export_name: str,
        screenshot_paths: dict[int, str] | None = None,
        time_range: tuple[float, float] | None = None,
        base_timestamp_ns: int | None = None,
    ) -> None:
        """把已有 MetricSample 写成 CSV + 截图 zip（实机与回看共用）。"""
        from pathlib import Path
        from exporters.csv_exporter import PerformanceCsvExporter

        output_dir = Path(export_path)
        out_path = PerformanceCsvExporter.output_path(output_dir, export_name)
        shot_map = dict(screenshot_paths or {})

        if time_range is not None:
            samples, shot_map = DeviceAdapter._filter_export_by_time_range(
                samples,
                shot_map,
                time_range,
                base_timestamp_ns,
            )
            if not samples:
                raise ValueError("选区内没有可导出的数据")

        PerformanceCsvExporter.export(
            dict(config or {}),
            samples,
            out_path,
            screenshot_paths_by_time=shot_map or None,
        )
        if shot_map:
            DeviceAdapter._export_screenshot_zip(output_dir, shot_map, export_name)

    @staticmethod
    def _filter_export_by_time_range(
        samples,
        shot_map: dict[int, str],
        time_range: tuple[float, float],
        base_timestamp_ns: int | None,
    ):
        t0, t1 = time_range
        if t0 > t1:
            t0, t1 = t1, t0
        base_ns = int(base_timestamp_ns) if base_timestamp_ns else 0
        if base_ns <= 0 and samples:
            base_ns = min(int(s.timestamp_ns) for s in samples)

        def _in_range(ts_ns: int) -> bool:
            elapsed = (int(ts_ns) - base_ns) / 1_000_000_000.0
            return t0 <= elapsed <= t1

        filtered_samples = [s for s in samples if _in_range(s.timestamp_ns)]
        filtered_shots = {ts: path for ts, path in (shot_map or {}).items() if _in_range(ts)}
        return filtered_samples, filtered_shots

    def export_for_automation(self) -> None:
        """CLI 自动化导出入口。"""
        from log import log

        output_dir = self._config.get("output_dir") or "."
        case_name = self._case_name or self._config.get("case_name", "") or self.get_session_id() or "export"
        n = len(self._collected_samples)
        if n <= 0:
            log(
                f"警告: 导出前内存样本为 0（device={self._device_id}, case={case_name}），"
                "将尝试从数据库回落；若仍为空则 CSV 仅有表头"
            )
        else:
            log(f"开始导出: case={case_name}, samples={n}, output_dir={output_dir}")
        self.export(case_name, output_dir)
        n_after = len(self._collected_samples)
        log(f"导出完成: case={case_name}, memory_samples={n_after}, output_dir={output_dir}")

    def upload(self, case_name: str, server_url: str) -> None:
        """导出到临时目录后上传到服务器。"""
        import tempfile
        from pathlib import Path
        from reporting import PerformanceHttpUploader

        name = (case_name or "").strip() or self.get_session_id() or "export"
        with tempfile.TemporaryDirectory() as td:
            out_dir = Path(td)
            self.export(name, str(out_dir))
            csv_path = out_dir / f"{name}.csv"
            if not csv_path.is_file():
                raise RuntimeError("临时导出未生成 CSV")
            csv_bytes = csv_path.read_bytes()
            zip_path = out_dir / f"{name}_screenshot.zip"
            screenshot_bytes = (
                zip_path.read_bytes() if zip_path.is_file() else None
            )

        PerformanceHttpUploader.upload_performance_csv(
            case_name=name,
            server_url=server_url,
            csv_bytes=csv_bytes,
            screenshot_bytes=screenshot_bytes,
        )

    @staticmethod
    def _export_screenshot_zip(
        export_dir, screenshot_paths: dict[int, str], export_name: str
    ) -> None:
        """将截图直接打包为 zip（不保留散文件夹）。"""
        import zipfile
        from pathlib import Path

        export_dir = Path(export_dir)
        bundle = f"{export_name}_screenshot"
        zip_path = export_dir / f"{bundle}.zip"
        if zip_path.exists():
            zip_path.unlink()

        seen_resolved: set[str] = set()
        with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED) as zf:
            for src in screenshot_paths.values():
                src_p = Path(src)
                try:
                    resolved = str(src_p.resolve())
                except OSError:
                    resolved = str(src_p)
                if resolved in seen_resolved:
                    continue
                seen_resolved.add(resolved)
                if not src_p.is_file():
                    continue
                zf.write(src_p, arcname=f"{bundle}/{src_p.name}")

    # ------------------------------------------------------------------
    # 统一数据库会话管理（两平台共用）
    # ------------------------------------------------------------------

    def begin_database_session(
        self,
        *,
        case_name: str = "",
        package_name: str = "",
        test_mode: str = "usb",
        session_id: str | None = None,
    ) -> None:
        """开始数据库会话。在 start_collection 前调用。"""
        self._db_session_active = False
        self._clean_screenshot_cache()
        sid = session_id or self.get_session_id()
        did = self.device_id
        if not sid or not did:
            return
        try:
            from database import DatabaseManager
            mgr = DatabaseManager.get_instance()
            mgr.start_new_session(
                device_id=str(did),
                case_name=case_name or sid,
                package_name=package_name,
                platform=self.platform.value,
                test_mode=test_mode,
                session_id=sid,
            )
            self._db_session_active = True
        except Exception:
            pass

    def _persist_samples(self, samples: list[MetricSample]) -> None:
        if not self._db_session_active or not samples:
            return
        did = self.device_id
        if not did:
            return
        try:
            import json
            from database import DatabaseManager
            mgr = DatabaseManager.get_instance()
            rows = [
                (s.key, int(s.timestamp_ns), s.value,
                 json.dumps(s.extra) if s.extra else None)
                for s in samples
            ]
            mgr.append_samples(device_id=str(did), samples=rows)
        except Exception:
            pass

    def _persist_screenshot_mapping(self, ts_ns: int, file_path: str) -> None:
        if not self._db_session_active:
            return
        did = self.device_id
        if not did:
            return
        try:
            from database import DatabaseManager
            mgr = DatabaseManager.get_instance()
            mgr.append_screenshot_mapping(
                device_id=str(did), ts_ns=int(ts_ns), file_path=str(file_path)
            )
        except Exception:
            pass

    def finish_database_session(self) -> None:
        """结束数据库会话。在 stop_collection 后调用。"""
        if not self._db_session_active:
            return
        self._db_session_active = False
        did = self.device_id
        if not did:
            return
        try:
            from database import DatabaseManager
            mgr = DatabaseManager.get_instance()
            mgr.finish_session(device_id=str(did))
        except Exception:
            pass

    def finalize_database_session_gracefully(self) -> None:
        self.finish_database_session()

    @abstractmethod
    def start_collection(self) -> None:
        pass

    @abstractmethod
    def stop_collection(self) -> None:
        pass
