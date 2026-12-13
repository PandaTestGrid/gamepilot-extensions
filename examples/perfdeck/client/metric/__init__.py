"""metric 包 —— 指标定义、注册表与平台解析。

所有外部 import 均从此 __init__.py 导入：
    from metric import MetricDef, MetricSample, MetricRegistry, ...
"""

from .types import (
    DynamicMetricType,
    DynamicDef,
    MetricDef,
    MetricSample,
    ChartType,
)
from .registry import MetricRegistry
from .android import (
    Metric,
    ANDROID_STATIC_METRICS,
    ANDROID_KEY_TO_DAEMON_METRIC,
    ANDROID_DYNAMIC_METRIC_KEYS,
    build_gpu_counter_metric_defs,
    build_cpu_core_metric_defs,
    parse_android_performance_to_samples,
)
from .ios import (
    IOS_STATIC_METRICS,
    IOS_KEY_TO_COLLECTOR,
)
from .windows import (
    WINDOWS_CONFIG_ALIASES,
    WINDOWS_GPU_METRIC_KEYS,
    WINDOWS_MEMORY_METRIC_KEYS,
    WINDOWS_STATIC_METRICS,
    WINDOWS_DYNAMIC_METRIC_KEYS,
    WINDOWS_KEY_TO_HPW_GROUPS,
    parse_windows_snapshot_to_samples,
)

__all__ = [
    "DynamicMetricType",
    "DynamicDef",
    "MetricDef",
    "MetricSample",
    "MetricRegistry",
    "Metric",
    "ANDROID_STATIC_METRICS",
    "ANDROID_KEY_TO_DAEMON_METRIC",
    "ANDROID_DYNAMIC_METRIC_KEYS",
    "build_gpu_counter_metric_defs",
    "build_cpu_core_metric_defs",
    "parse_android_performance_to_samples",
    "IOS_STATIC_METRICS",
    "IOS_KEY_TO_COLLECTOR",
    "WINDOWS_CONFIG_ALIASES",
    "WINDOWS_GPU_METRIC_KEYS",
    "WINDOWS_MEMORY_METRIC_KEYS",
    "WINDOWS_STATIC_METRICS",
    "WINDOWS_DYNAMIC_METRIC_KEYS",
    "WINDOWS_KEY_TO_HPW_GROUPS",
    "parse_windows_snapshot_to_samples",
]
