"""Windows 平台的指标定义与 DLL metric group 映射。"""

from __future__ import annotations

from typing import TYPE_CHECKING

from .android import CPU_CORE_GROUP, CPU_FREQ_GROUP, cpu_core_freq_key, cpu_core_usage_key
from .types import ChartType, MetricDef, MetricSample

HPW_MAX_CPU_CORES = 256

if TYPE_CHECKING:
    from devices.windows.native import HpwMetricSnapshot

# 与 HappyWindowsDll include/metric.h 中 HpwMetricGroup 一致
HPW_METRIC_FPS = 1
HPW_METRIC_MEMORY = 2
HPW_METRIC_CPU = 3
HPW_METRIC_GPU_TEMPERATURE = 4
HPW_METRIC_GPU_UTILIZATION = 5
HPW_METRIC_GPU_MEM_UTILIZATION = 6
HPW_METRIC_GPU_FREQUENCY = 7
HPW_METRIC_FRAME_TIMES = 8
HPW_METRIC_JANK = 9
HPW_METRIC_SMOOTH = 10

WINDOWS_GPU_HPW_GROUPS: tuple[int, ...] = (
    HPW_METRIC_GPU_TEMPERATURE,
    HPW_METRIC_GPU_UTILIZATION,
    HPW_METRIC_GPU_MEM_UTILIZATION,
    HPW_METRIC_GPU_FREQUENCY,
)

# 指标树 Memory/GPU 分组只显示 group 名；每组第一个指标为树开关代表项。
# 配置文件可用 "memory" / "gpu" 别名，等价于启用整组指标。
WINDOWS_MEMORY_METRIC_KEYS: tuple[str, ...] = (
    "working_set",
    "private_bytes",
    "virtual_bytes",
)
WINDOWS_GPU_METRIC_KEYS: tuple[str, ...] = (
    "gpu_temperature",
    "gpu_utilization",
    "gpu_mem_utilization",
    "gpu_frequency",
)
WINDOWS_CONFIG_ALIASES: dict[str, tuple[str, ...]] = {
    "memory": WINDOWS_MEMORY_METRIC_KEYS,
    "gpu": WINDOWS_GPU_METRIC_KEYS,
}


WINDOWS_STATIC_METRICS: list[MetricDef] = [
    MetricDef(
        key="fps",
        label="FPS",
        unit="",
        group="FPS",
        csv_column="Fps",
        platform="windows",
    ),
    MetricDef(
        key="frame_time",
        label="Frame Time",
        unit="ms",
        group="FrameTime",
        csv_column="Frame Time(ms)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="tp90_fps",
        label="TP90 FPS",
        unit="",
        group="FPS",
        csv_column="TP90 Fps",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="big_jank",
        label="Big Jank",
        unit="",
        group="Jank",
        csv_column="Big Jank",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="normal_jank",
        label="Normal Jank",
        unit="",
        group="Jank",
        csv_column="Normal Jank",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="smooth",
        label="Smooth",
        unit="%",
        group="Smooth",
        csv_column="Smooth",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="cpu_usage",
        label="App CPU Usage",
        unit="%",
        group="CPU Usage",
        csv_column="App Cpu Usage(%)",
        platform="windows",
    ),
    MetricDef(
        key="cpu_usage_total",
        label="Total CPU Usage",
        unit="%",
        group="CPU Usage",
        csv_column="Total Cpu Usage(%)",
        platform="windows",
    ),
    MetricDef(
        key="cpu_core",
        label="CPU Core Usage",
        unit="%",
        group=CPU_CORE_GROUP,
        csv_column="",
        platform="windows",
    ),
    MetricDef(
        key="cpu_freq",
        label="CPU Core Frequency",
        unit="MHz",
        group=CPU_FREQ_GROUP,
        csv_column="",
        platform="windows",
    ),
    MetricDef(
        key="working_set",
        label="Working Set",
        unit="MB",
        group="Memory",
        csv_column="Working Set(MB)",
        platform="windows",
    ),
    MetricDef(
        key="private_bytes",
        label="Private Bytes",
        unit="MB",
        group="Memory",
        csv_column="Private Bytes(MB)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="virtual_bytes",
        label="Virtual Bytes",
        unit="MB",
        group="Memory",
        csv_column="Virtual Bytes(MB)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="gpu_temperature",
        label="GPU Temperature",
        unit="°C",
        group="GPU Temperature",
        csv_column="Gpu Temperature(C)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="gpu_utilization",
        label="GPU Utilization",
        unit="%",
        group="GPU Utilization",
        csv_column="Gpu Utilization(%)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="gpu_mem_utilization",
        label="GPU Memory Usage",
        unit="%",
        group="GPU Memory Usage",
        csv_column="Gpu Memory Usage(%)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="gpu_frequency",
        label="GPU Frequency",
        unit="MHz",
        group="GPU Frequency",
        csv_column="Gpu Frequency(MHz)",
        platform="windows",
        show_in_tree=False,
    ),
    MetricDef(
        key="gpu",
        label="GPU",
        unit="",
        group="GPU",
        csv_column="",
        platform="windows",
        chart_type=ChartType.GROUP_CONTROL,
    ),
]

# GUI/CLI 勾选某 key 时，需要打开的 DLL metric groups
WINDOWS_KEY_TO_HPW_GROUPS: dict[str, tuple[int, ...]] = {
    "fps": (HPW_METRIC_FPS, HPW_METRIC_FRAME_TIMES, HPW_METRIC_JANK, HPW_METRIC_SMOOTH),
    "frame_time": (HPW_METRIC_FRAME_TIMES,),
    "tp90_fps": (HPW_METRIC_FPS,),
    "big_jank": (HPW_METRIC_JANK,),
    "normal_jank": (HPW_METRIC_JANK,),
    "smooth": (HPW_METRIC_SMOOTH,),
    "cpu_usage": (HPW_METRIC_CPU,),
    "cpu_usage_total": (HPW_METRIC_CPU,),
    "cpu_core": (HPW_METRIC_CPU,),
    "cpu_freq": (HPW_METRIC_CPU,),
    "working_set": (HPW_METRIC_MEMORY,),
    "private_bytes": (HPW_METRIC_MEMORY,),
    "virtual_bytes": (HPW_METRIC_MEMORY,),
    "gpu": WINDOWS_GPU_HPW_GROUPS,
    "gpu_temperature": (HPW_METRIC_GPU_TEMPERATURE,),
    "gpu_utilization": (HPW_METRIC_GPU_UTILIZATION,),
    "gpu_mem_utilization": (HPW_METRIC_GPU_MEM_UTILIZATION,),
    "gpu_frequency": (HPW_METRIC_GPU_FREQUENCY,),
}

WINDOWS_DYNAMIC_METRIC_KEYS: list[str] = [
    "cpu_core",
    "cpu_freq",
]


def parse_windows_snapshot_to_samples(snapshot: HpwMetricSnapshot) -> list[MetricSample]:
    """将 HpwMetricSnapshot 转为 MetricSample 列表。"""
    samples: list[MetricSample] = []
    ts_ns = int(snapshot.timestamp_ns)

    if snapshot.fps.available:
        samples.append(MetricSample(key="fps", timestamp_ns=ts_ns, value=float(snapshot.fps.fps)))
        samples.append(
            MetricSample(key="tp90_fps", timestamp_ns=ts_ns, value=float(snapshot.fps.tp90_fps))
        )

    emitted_frame_times = False
    if snapshot.frame_times.available:
        count = min(int(snapshot.frame_times.count), 1000)
        for i in range(count):
            frame = snapshot.frame_times.frames[i]
            duration_ms = float(frame.duration_ms)
            if duration_ms <= 0.0:
                continue
            frame_ts = int(frame.start_time_ns)
            samples.append(
                MetricSample(
                    key="frame_time",
                    timestamp_ns=frame_ts if frame_ts > 0 else ts_ns,
                    value=duration_ms,
                )
            )
            emitted_frame_times = True
    if not emitted_frame_times and snapshot.fps.available:
        samples.append(
            MetricSample(
                key="frame_time",
                timestamp_ns=ts_ns,
                value=float(snapshot.fps.frame_time_ms),
            )
        )

    if snapshot.jank.available:
        samples.append(
            MetricSample(
                key="big_jank",
                timestamp_ns=ts_ns,
                value=float(snapshot.jank.big_jank),
            )
        )
        samples.append(
            MetricSample(
                key="normal_jank",
                timestamp_ns=ts_ns,
                value=float(snapshot.jank.normal_jank),
            )
        )

    if snapshot.smooth.available:
        samples.append(
            MetricSample(
                key="smooth",
                timestamp_ns=ts_ns,
                value=float(snapshot.smooth.smooth_percent),
            )
        )

    if snapshot.cpu.available:
        samples.append(
            MetricSample(
                key="cpu_usage",
                timestamp_ns=ts_ns,
                value=float(snapshot.cpu.cpu_percent),
            )
        )
    if getattr(snapshot.cpu, "total_available", 0):
        samples.append(
            MetricSample(
                key="cpu_usage_total",
                timestamp_ns=ts_ns,
                value=float(snapshot.cpu.total_cpu_percent),
            )
        )
    if getattr(snapshot.cpu, "cores_available", 0):
        core_count = min(int(getattr(snapshot.cpu, "core_count", 0) or 0), HPW_MAX_CPU_CORES)
        cores = getattr(snapshot.cpu, "cores", None)
        for i in range(core_count):
            core = cores[i]
            core_id = int(getattr(core, "core_id", i))
            samples.append(
                MetricSample(
                    key=cpu_core_usage_key(core_id),
                    timestamp_ns=ts_ns,
                    value=float(core.usage_percent),
                )
            )
            samples.append(
                MetricSample(
                    key=cpu_core_freq_key(core_id),
                    timestamp_ns=ts_ns,
                    value=float(core.frequency_mhz),
                )
            )

    if snapshot.memory.available:
        samples.append(
            MetricSample(
                key="working_set",
                timestamp_ns=ts_ns,
                value=float(snapshot.memory.working_set_bytes) / (1024.0 * 1024.0),
            )
        )
        samples.append(
            MetricSample(
                key="private_bytes",
                timestamp_ns=ts_ns,
                value=float(snapshot.memory.private_bytes) / (1024.0 * 1024.0),
            )
        )
        samples.append(
            MetricSample(
                key="virtual_bytes",
                timestamp_ns=ts_ns,
                value=float(snapshot.memory.virtual_bytes) / (1024.0 * 1024.0),
            )
        )

    if snapshot.gpu_temperature.available:
        samples.append(
            MetricSample(
                key="gpu_temperature",
                timestamp_ns=ts_ns,
                value=float(snapshot.gpu_temperature.temperature_c),
            )
        )
    if snapshot.gpu_utilization.available:
        samples.append(
            MetricSample(
                key="gpu_utilization",
                timestamp_ns=ts_ns,
                value=float(snapshot.gpu_utilization.utilization_percent),
            )
        )
    if snapshot.gpu_mem_utilization.available:
        samples.append(
            MetricSample(
                key="gpu_mem_utilization",
                timestamp_ns=ts_ns,
                value=float(snapshot.gpu_mem_utilization.mem_utilization_percent),
            )
        )
    if snapshot.gpu_frequency.available:
        samples.append(
            MetricSample(
                key="gpu_frequency",
                timestamp_ns=ts_ns,
                value=float(snapshot.gpu_frequency.frequency_mhz),
            )
        )

    return samples
