from __future__ import annotations

import csv
from collections import defaultdict
from datetime import datetime
from pathlib import Path
from typing import Any, TYPE_CHECKING

if TYPE_CHECKING:
    from metric import MetricSample


class PerformanceCsvExporter:

    @staticmethod
    def export(
        config: dict[str, Any],
        samples: list[MetricSample],
        output_path: Path,
        *,
        screenshot_paths_by_time: dict[int, str] | None = None,
    ) -> Path:
        """将 MetricSample 列表导出为 CSV（两平台统一）。"""
        output_path.parent.mkdir(parents=True, exist_ok=True)

        from metric import MetricRegistry

        registry = MetricRegistry.get_instance()
        all_defs = registry.get_all()
        # key → csv_column 映射
        key_to_csv_col = {d.key: d.csv_column for d in all_defs if d.csv_column}

        # 按时间戳分组
        by_ts: dict[int, dict[str, float | None]] = defaultdict(dict)
        all_keys: list[str] = []
        seen_keys: set[str] = set()
        for s in samples:
            by_ts[s.timestamp_ns][s.key] = s.value
            if s.key not in seen_keys:
                seen_keys.add(s.key)
                all_keys.append(s.key)

        has_screenshot = bool(screenshot_paths_by_time)

        # 将截图时间戳也合并到时间轴中
        if has_screenshot:
            for shot_ts in screenshot_paths_by_time:
                if shot_ts not in by_ts:
                    by_ts[shot_ts] = {}

        sorted_ts = sorted(by_ts.keys())
        base_ts = sorted_ts[0] if sorted_ts else 0

        start_time = ""
        if base_ts > 0:
            start_time = datetime.fromtimestamp(base_ts / 1_000_000_000).strftime("%Y-%m-%d %H:%M:%S")

        # 元信息
        config_for_export = dict(config)
        if start_time:
            config_for_export["start_time"] = start_time

        preferred_keys = [
            "case_name", "device_id", "platform", "start_time", "package",
            "test_mode", "duration_seconds", "metrics",
        ]
        meta_keys: list[str] = [k for k in preferred_keys if k in config_for_export]
        meta_values: list[str] = []
        for k in meta_keys:
            v = config_for_export.get(k)
            if isinstance(v, list):
                meta_values.append(",".join(str(x) for x in v))
            else:
                meta_values.append("" if v is None else str(v))

        # 构建 header: Time(ms), Timestamp, [Screenshot], metric_columns...
        header = ["Time(ms)", "Timestamp"]
        if has_screenshot:
            header.append("Screenshot")

        # 用 MetricDef 的 csv_column 作列名（如果注册了），否则用 key 本身
        col_to_key: dict[str, str] = {}
        for key in all_keys:
            col_name = key_to_csv_col.get(key, key)
            if col_name not in header:
                header.append(col_name)
                col_to_key[col_name] = key

        with output_path.open("w", newline="", encoding="utf-8-sig") as f:
            writer = csv.writer(f)
            writer.writerow(meta_keys)
            writer.writerow(meta_values)
            writer.writerow([])
            writer.writerow(header)

            if not sorted_ts:
                return output_path

            for ts in sorted_ts:
                time_ms = (ts - base_ts) / 1_000_000
                row: list[Any] = [f"{time_ms:.1f}", str(ts)]

                if has_screenshot:
                    shot_path = screenshot_paths_by_time.get(ts, "")
                    row.append(Path(shot_path).name if shot_path else "")

                for col in header[3 if has_screenshot else 2:]:
                    key = col_to_key.get(col, "")
                    val = by_ts[ts].get(key)
                    row.append("" if val is None else val)

                writer.writerow(row)

        return output_path

    @staticmethod
    def default_output_path(base_dir: str | Path, case_name: str, device_id: str | None) -> Path:
        ts = datetime.now().strftime("%Y%m%d_%H%M%S")
        did = (device_id or "unknown").replace(":", "_")
        return Path(base_dir) / f"{case_name}_{did}_{ts}.csv"

    @staticmethod
    def output_path(base_dir: str | Path, export_name: str) -> Path:
        return Path(base_dir) / f"{export_name}.csv"
