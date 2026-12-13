"""指标定义核心类型。"""

from __future__ import annotations

from dataclasses import dataclass
from enum import Enum
from typing import Any


class DynamicMetricType(str, Enum):
    """动态指标类型——决定了启停命令的分发方式和父级开关逻辑。"""
    GPU_COUNTER = "gpu_counter"
    CPU_CORE = "cpu_core"
    CPU_FREQ = "cpu_freq"


class ChartType(str, Enum):
    """图表类型——决定是否生成图表及其渲染方式。"""
    SERIES = "series"              # 折线图
    SCREENSHOT = "screenshot"      # 不生成图表，仅控制截图采集
    GROUP_CONTROL = "group_control"  # 不生成图表，仅作为指标树开关控制同组子指标/子图表


@dataclass(frozen=True, slots=True)
class DynamicDef:
    """动态指标的运行时元信息（仅 is_dynamic=True 时有效）。"""
    type: DynamicMetricType
    group_id: int
    series_id: int


@dataclass(frozen=True, slots=True)
class MetricDef:
    """指标定义 —— 全系统唯一数据模型。"""

    # 基本标识
    key: str                # 全局唯一标识
    label: str              # 展示名称
    unit: str               # 单位（"W", "MHz", "°C", ""）
    group: str              # 分组名（对应图表标题）
    csv_column: str         # CSV 导出列名

    # 图表与树显示
    chart_type: ChartType = ChartType.SERIES    # SERIES=折线图；SCREENSHOT/GROUP_CONTROL=不生成图表
    show_in_tree: bool = True                   # False 时不在指标树中显示（但图表仍生成）
    default_checked: bool = False               # 树节点默认勾选状态

    # 平台与模式约束
    platform: str | None = None                 # None=跨平台, "android", "ios"
    supported_modes: tuple[str, ...] | None = None  # None=全模式, ("wifi",) 等

    # 动态指标（GPU Counter 等运行时发现的指标）
    is_dynamic: bool = False
    dynamic_def: DynamicDef | None = None


@dataclass(slots=True)
class MetricSample:
    """单条时序数据点 —— 适配器产出的统一格式。"""
    key: str
    timestamp_ns: int
    value: float | None = None
    extra: dict[str, Any] | None = None
