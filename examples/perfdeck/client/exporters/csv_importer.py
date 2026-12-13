"""CSV 导入器 — 将 PerfDeck CSV 导入为 MetricSample 列表（多平台通用）。"""

from __future__ import annotations

import csv
import zipfile
from pathlib import Path
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from metric import MetricSample


def _build_csv_column_map(platform: str = "") -> dict[str, str]:
    """构建 csv_column(小写) → metric key 的映射。"""
    from metric import MetricRegistry

    col_to_key: dict[str, str] = {}
    for d in MetricRegistry.get_static_defs_for_platform(platform):
        if d.csv_column:
            col_to_key[d.csv_column.strip().lower()] = d.key
    return col_to_key


_TIME_COLS = {"time(ms)"}
_TIMESTAMP_COLS = {"timestamp"}
_SCREENSHOT_COLS = {"screenshot"}
_EXPORT_META_KEYS = (
    "case_name",
    "device_id",
    "platform",
    "start_time",
    "package",
    "test_mode",
    "duration_seconds",
    "metrics",
)


class PerformanceCsvImporter:
    """将 PerfDeck CSV 文件导入为 MetricSample 列表，并解析同级截图资源。"""

    @staticmethod
    def import_file(
        csv_path: str | Path,
    ) -> tuple[list["MetricSample"], dict[int, str], str, list, dict]:
        """导入 CSV 文件，返回 (samples, screenshot_paths, platform, dynamic_defs, config)。

        platform 为 "android"、"ios"、"windows" 或 ""（未识别）。
        dynamic_defs 为导入过程中发现的动态 MetricDef 列表（如 GPU Counter）。
        config 为 CSV 元数据行中的导出字段，供回导出使用。
        """
        from metric import MetricSample, MetricDef, DynamicMetricType

        _GPU_PREFIX = f"{DynamicMetricType.GPU_COUNTER.value}:"
        _DYNAMIC_UNITS = {
            DynamicMetricType.GPU_COUNTER.value: "",
            DynamicMetricType.CPU_CORE.value: "%",
            DynamicMetricType.CPU_FREQ.value: "MHz",
        }

        path = Path(csv_path)
        if not path.exists():
            raise FileNotFoundError(path)

        with path.open("r", newline="", encoding="utf-8-sig") as f:
            rows = list(csv.reader(f))

        if not rows:
            return [], {}, "", [], {}

        case_name = PerformanceCsvImporter._parse_case_name_from_rows(rows)
        platform = PerformanceCsvImporter._parse_platform_from_rows(rows)
        config = PerformanceCsvImporter._parse_export_config_from_rows(rows)
        col_to_key = _build_csv_column_map(platform)

        header_idx = PerformanceCsvImporter._find_perf_header_row(rows)
        if header_idx < 0:
            raise ValueError("CSV 中未找到 performance header（Time(ms) 或 Timestamp）")

        header = rows[header_idx]
        idx_map = {name.strip(): i for i, name in enumerate(header)}
        idx_map_lower = {name.strip().lower(): i for i, name in enumerate(header)}

        time_idx = idx_map_lower.get("time(ms)")
        ts_idx = idx_map_lower.get("timestamp")
        if time_idx is None and ts_idx is None:
            raise ValueError("CSV 缺少时间列：Time(ms) 或 Timestamp")

        # 动态匹配列 → metric key
        col_idx_to_key: dict[int, str] = {}
        for col_name, col_idx in idx_map.items():
            col_lower = col_name.strip().lower()
            if col_lower in _TIME_COLS or col_lower in _TIMESTAMP_COLS or col_lower in _SCREENSHOT_COLS:
                continue
            metric_key = col_to_key.get(col_lower)
            if metric_key:
                col_idx_to_key[col_idx] = metric_key

        # 未被 MetricRegistry 识别的列视为 GPU Counter（格式 group:metric）
        known_indices: set[int] = set(col_idx_to_key.keys())
        if time_idx is not None:
            known_indices.add(time_idx)
        if ts_idx is not None:
            known_indices.add(ts_idx)
        for col_name, col_idx in idx_map.items():
            if col_name.strip().lower() in _SCREENSHOT_COLS:
                known_indices.add(col_idx)

        dynamic_col_to_key: dict[int, str] = {}
        dynamic_defs: list[MetricDef] = []
        for col_name, col_idx in idx_map.items():
            if col_idx in known_indices or col_name.strip() == "":
                continue
            dynamic_type, group_name, metric_name = PerformanceCsvImporter._parse_dynamic_label(col_name.strip())
            key = f"{dynamic_type}:{group_name}:{metric_name}" if dynamic_type else f"{_GPU_PREFIX}{group_name}:{metric_name}"
            dynamic_col_to_key[col_idx] = key
            unit = _DYNAMIC_UNITS.get(dynamic_type, "")
            dynamic_defs.append(MetricDef(
                key=key,
                label=metric_name,
                unit=unit,
                group=group_name,
                csv_column=col_name.strip(),
                is_dynamic=True,
                platform=platform or None,
            ))

        # 解析数据行
        samples: list[MetricSample] = []
        for row in rows[header_idx + 1:]:
            if not any(cell.strip() for cell in row):
                continue
            ts = PerformanceCsvImporter._parse_timestamp_ns(row, ts_idx, time_idx)
            if ts <= 0:
                continue

            # 已知指标列
            for col_idx, metric_key in col_idx_to_key.items():
                val = PerformanceCsvImporter._to_float(row, col_idx)
                if val is not None:
                    samples.append(MetricSample(key=metric_key, timestamp_ns=ts, value=val))

            # 动态指标列
            for col_idx, dyn_key in dynamic_col_to_key.items():
                val = PerformanceCsvImporter._to_float(row, col_idx)
                if val is not None:
                    samples.append(MetricSample(key=dyn_key, timestamp_ns=ts, value=val))

        # 截图
        stem_is_ms = PerformanceCsvImporter._screenshot_stems_use_ms_scaling(
            rows, header_idx, ts_idx, time_idx
        )
        screenshot_paths = PerformanceCsvImporter._load_screenshot_paths(
            path, case_name, stem_is_ms=stem_is_ms
        )
        if platform and "platform" not in config:
            config["platform"] = platform
        return samples, screenshot_paths, platform, dynamic_defs, config

    # ------------------------------------------------------------------
    # 内部工具方法
    # ------------------------------------------------------------------

    @staticmethod
    def _find_perf_header_row(rows: list[list[str]]) -> int:
        for i, row in enumerate(rows):
            normalized = [c.strip().lower() for c in row]
            if "time(ms)" in normalized or "timestamp" in normalized:
                return i
        return -1

    @staticmethod
    def _parse_dynamic_label(label: str) -> tuple[str, str, str]:
        """解析动态指标列名，返回 (dynamic_type, group_name, metric_name)。

        格式：`type:group:metric`（如 `gpu_counter:GPU Cycles:GPU active`）。
        如果只有 2 段则视为 `type:metric`（group 同 metric）。
        如果无冒号则 type 为空。
        """
        s = label.strip()
        parts = s.split(":", 2)
        if len(parts) == 3:
            return parts[0].strip(), parts[1].strip() or "group", parts[2].strip() or "metric"
        elif len(parts) == 2:
            return parts[0].strip(), parts[1].strip() or "metric", parts[1].strip() or "metric"
        return "", s or "metric", s or "metric"

    @staticmethod
    def _to_float(row: list[str], idx: int) -> float | None:
        if idx >= len(row):
            return None
        v = row[idx].strip()
        if v == "":
            return None
        try:
            return float(v)
        except ValueError:
            return None

    @staticmethod
    def _parse_timestamp_ns(
        row: list[str], ts_idx: int | None, time_idx: int | None
    ) -> int:
        if ts_idx is not None and ts_idx < len(row):
            ts_raw = row[ts_idx].strip()
            if ts_raw != "":
                try:
                    return int(float(ts_raw))
                except ValueError:
                    pass
        if time_idx is not None and time_idx < len(row):
            t_raw = row[time_idx].strip()
            if t_raw != "":
                try:
                    return int(float(t_raw) * 1_000_000)
                except ValueError:
                    pass
        return 0

    @staticmethod
    def _screenshot_stems_use_ms_scaling(
        rows: list[list[str]],
        header_idx: int,
        ts_idx: int | None,
        time_idx: int | None,
    ) -> bool:
        if time_idx is None:
            return False
        if ts_idx is None:
            return True
        for row in rows[header_idx + 1:]:
            if not any(cell.strip() for cell in row):
                continue
            if ts_idx >= len(row):
                continue
            if row[ts_idx].strip() != "":
                return False
        return True

    @staticmethod
    def _parse_export_config_from_rows(rows: list[list[str]]) -> dict[str, str]:
        """从 CSV 前两行解析导出元数据。"""
        if len(rows) < 2:
            return {}
        keys = [c.strip() for c in rows[0]]
        vals = [c.strip() for c in rows[1]]
        lower_to_idx = {k.lower(): i for i, k in enumerate(keys)}
        out: dict[str, str] = {}
        for pk in _EXPORT_META_KEYS:
            i = lower_to_idx.get(pk)
            if i is None or i >= len(vals):
                continue
            v = vals[i].strip()
            if v:
                out[pk] = v
        return out

    @staticmethod
    def _parse_case_name_from_rows(rows: list[list[str]]) -> str | None:
        if len(rows) < 2:
            return None
        keys = [c.strip() for c in rows[0]]
        vals = [c.strip() for c in rows[1]]
        for i, k in enumerate(keys):
            if k == "case_name" and i < len(vals):
                v = vals[i].strip()
                return v or None
        return None

    @staticmethod
    def _parse_platform_from_rows(rows: list[list[str]]) -> str:
        """从 CSV 元数据行解析 platform 字段。"""
        if len(rows) < 2:
            return ""
        keys = [c.strip().lower() for c in rows[0]]
        vals = [c.strip() for c in rows[1]]
        for i, k in enumerate(keys):
            if k == "platform" and i < len(vals):
                v = vals[i].strip().lower()
                if v in ("android", "ios", "windows"):
                    return v
        return ""

    @staticmethod
    def _index_png_by_timestamp(
        folder: Path, out: dict[int, str], *, stem_is_ms: bool = False
    ) -> None:
        for p in sorted(folder.rglob("*.png")):
            stem = p.stem
            if not stem.isdigit():
                continue
            try:
                v = int(stem)
            except ValueError:
                continue
            ts = v * 1_000_000 if stem_is_ms else v
            out[ts] = str(p.resolve())

    @staticmethod
    def _load_screenshot_paths(
        csv_path: Path, case_name: str | None, *, stem_is_ms: bool = False
    ) -> dict[int, str]:
        parent = csv_path.parent
        stem = csv_path.stem
        base = (case_name or "").strip() or stem
        bundle_dir = parent / f"{base}_screenshot"
        zip_path = parent / f"{base}_screenshot.zip"
        out: dict[int, str] = {}

        if bundle_dir.is_dir():
            PerformanceCsvImporter._index_png_by_timestamp(
                bundle_dir, out, stem_is_ms=stem_is_ms
            )
            return out

        if zip_path.is_file():
            with zipfile.ZipFile(zip_path, "r") as zf:
                zf.extractall(parent)
            if bundle_dir.is_dir():
                PerformanceCsvImporter._index_png_by_timestamp(
                    bundle_dir, out, stem_is_ms=stem_is_ms
                )
            else:
                for p in sorted(parent.glob("*_screenshot")):
                    if p.is_dir():
                        PerformanceCsvImporter._index_png_by_timestamp(
                            p, out, stem_is_ms=stem_is_ms
                        )
                        break
        return out
