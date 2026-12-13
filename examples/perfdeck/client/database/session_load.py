"""按 session 从会话库读回性能数据与截图映射。"""

from __future__ import annotations

import json
from typing import TYPE_CHECKING

from paths import default_database_dir

from .paths import find_session_db_path
from .store import DatabaseStore

if TYPE_CHECKING:
    from metric import MetricDef, MetricSample


def _split_dynamic_key(key: str) -> tuple[str, str, str]:
    """解析 `type:group:metric`，缺段时回退为可展示的 group/metric。"""
    parts = [p.strip() for p in (key or "").split(":", 2)]
    if len(parts) == 3:
        return parts[0], parts[1] or "group", parts[2] or "metric"
    if len(parts) == 2:
        return parts[0], parts[1] or "metric", parts[1] or "metric"
    return "", key or "metric", key or "metric"


def load_session_samples(*, session_id: str, platform: str = "") -> tuple[list[MetricSample], list[MetricDef]]:
    """从 samples 表加载 MetricSample 列表，并提取动态 MetricDef。"""
    from metric import MetricSample, MetricDef, DynamicMetricType

    path = find_session_db_path(default_database_dir(), session_id)
    store = DatabaseStore(path)
    try:
        raw = store.load_samples()
        samples: list[MetricSample] = []
        seen_keys: set[str] = set()
        dynamic_defs: list[MetricDef] = []
        dynamic_units = {
            DynamicMetricType.GPU_COUNTER.value: "",
            DynamicMetricType.CPU_CORE.value: "%",
            DynamicMetricType.CPU_FREQ.value: "MHz",
        }

        for key, ts_ns, value, extra_json in raw:
            extra = json.loads(extra_json) if extra_json else None
            samples.append(MetricSample(key=key, timestamp_ns=ts_ns, value=value, extra=extra))

            if key in seen_keys or ":" not in key:
                continue
            dyn_type, group_name, metric_name = _split_dynamic_key(key)
            if dyn_type not in dynamic_units:
                continue
            seen_keys.add(key)
            dynamic_defs.append(MetricDef(
                key=key,
                label=metric_name,
                unit=dynamic_units[dyn_type],
                group=group_name,
                csv_column=key,
                is_dynamic=True,
                platform=platform or None,
            ))

        return samples, dynamic_defs
    finally:
        store.close()


def load_session_platform(*, session_id: str) -> str:
    """从 session_meta 表读取 platform 字段。"""
    path = find_session_db_path(default_database_dir(), session_id)
    store = DatabaseStore(path)
    try:
        snapshot = store.load_session_snapshot()
        return snapshot.platform if snapshot else ""
    finally:
        store.close()


def load_session_export_config(*, session_id: str) -> dict[str, str]:
    """从 session_meta 组装导出用 config（与 CSV 元数据字段对齐）。"""
    path = find_session_db_path(default_database_dir(), session_id)
    store = DatabaseStore(path)
    try:
        snapshot = store.load_session_snapshot()
    finally:
        store.close()
    if snapshot is None:
        return {"session_id": session_id}
    cfg = {
        "case_name": snapshot.case_name,
        "device_id": snapshot.device_id,
        "platform": snapshot.platform,
        "package": snapshot.package_name,
        "test_mode": snapshot.test_mode,
        "session_id": snapshot.session_id,
    }
    return {k: v for k, v in cfg.items() if v}


def load_session_screenshots(*, session_id: str) -> dict[int, str]:
    """从 screenshot_map 表加载截图映射。"""
    path = find_session_db_path(default_database_dir(), session_id)
    store = DatabaseStore(path)
    try:
        return store.load_screenshot_mappings()
    finally:
        store.close()
