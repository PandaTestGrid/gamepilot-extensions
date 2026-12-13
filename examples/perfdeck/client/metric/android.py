"""Android 平台的指标定义与 protobuf 解析。"""

from __future__ import annotations

from enum import Enum

from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2
from .types import DynamicDef, DynamicMetricType, MetricDef, MetricSample, ChartType


class Metric(str, Enum):
    """Android daemon 采集指标枚举（对应 protobuf MetricType）。"""
    POWER = "POWER"
    GPU_COUNTER = "GPU_COUNTER"
    SCREENSHOT = "SCREENSHOT"
    FPS = "FPS"
    FRAME_POWER = "FRAME_POWER"
    GPU_FREQUENCY = "GPU_FREQUENCY"
    TEMPERATURE = "TEMPERATURE"
    GPU_UTILIZATION = "GPU_UTILIZATION"
    MEMORY = "MEMORY"
    CPU_USAGE = "CPU_USAGE"

    def to_pb(self) -> perfdeck_pb2.MetricType:
        match self:
            case Metric.POWER:
                return perfdeck_pb2.MetricType.POWER
            case Metric.GPU_COUNTER:
                return perfdeck_pb2.MetricType.GPU_COUNTER
            case Metric.SCREENSHOT:
                return perfdeck_pb2.MetricType.SCREENSHOT
            case Metric.FPS:
                return perfdeck_pb2.MetricType.FPS
            case Metric.FRAME_POWER:
                return perfdeck_pb2.MetricType.FRAME_POWER
            case Metric.GPU_FREQUENCY:
                return perfdeck_pb2.MetricType.GPU_FREQUENCY
            case Metric.TEMPERATURE:
                return perfdeck_pb2.MetricType.TEMPERATURE
            case Metric.GPU_UTILIZATION:
                return perfdeck_pb2.MetricType.GPU_UTILIZATION
            case Metric.MEMORY:
                return perfdeck_pb2.MetricType.MEMORY
            case Metric.CPU_USAGE:
                return perfdeck_pb2.MetricType.CPU_USAGE
            case _:
                raise ValueError(f"Unknown metric: {self}")


# metric key → Android daemon protobuf Metric 枚举的映射
# 多个 key 可以映射到同一个 enum（如 fps/inter_frame/frame_time 都属于 FPS 采集开关）
ANDROID_KEY_TO_DAEMON_METRIC: dict[str, Metric] = {
    "screenshot": Metric.SCREENSHOT,
    "fps": Metric.FPS,
    "inter_frame": Metric.FPS,
    "frame_time": Metric.FPS,
    "tp90_fps": Metric.FPS,
    "big_jank": Metric.FPS,
    "normal_jank": Metric.FPS,
    "smooth": Metric.FPS,
    "power": Metric.POWER,
    "voltage": Metric.POWER,
    "current": Metric.POWER,
    "frame_power": Metric.FRAME_POWER,
    "cpu_temp": Metric.TEMPERATURE,
    "gpu_temp": Metric.TEMPERATURE,
    "battery_temp": Metric.TEMPERATURE,
    "gpu_frequency": Metric.GPU_FREQUENCY,
    "gpu_counter": Metric.GPU_COUNTER,
    "gpu_usage": Metric.GPU_UTILIZATION,
    "memory": Metric.MEMORY,
    "cpu_usage": Metric.CPU_USAGE,
    "cpu_usage_total": Metric.CPU_USAGE,
    "cpu_core": Metric.CPU_USAGE,
    "cpu_freq": Metric.CPU_USAGE,
}

CPU_CORE_GROUP = "CPU Core Usage"
CPU_FREQ_GROUP = "CPU Core Frequency"


ANDROID_STATIC_METRICS: list[MetricDef] = [
    MetricDef(key="screenshot", label="Screenshot", unit="", group="Screenshot", csv_column="Screenshot", platform="android", chart_type=ChartType.SCREENSHOT, supported_modes=("usb",)),
    MetricDef(key="fps", label="FPS", unit="", group="FPS", csv_column="Fps", platform="android"),
    MetricDef(key="inter_frame", label="Inter Frame", unit="", group="FPS", csv_column="InsertedFps", platform="android"),
    MetricDef(key="frame_time", label="Frame Time", unit="ms", group="FrameTime", csv_column="Frame Time(ms)", platform="android", show_in_tree=False),
    MetricDef(key="tp90_fps", label="TP90 FPS", unit="", group="FPS", csv_column="TP90 Fps", platform="android", show_in_tree=False),
    MetricDef(key="big_jank", label="Big Jank", unit="", group="Jank", csv_column="Big Jank", platform="android", show_in_tree=False),
    MetricDef(key="normal_jank", label="Normal Jank", unit="", group="Jank", csv_column="Normal Jank", platform="android", show_in_tree=False),
    MetricDef(key="smooth", label="Smooth", unit="%", group="Smooth", csv_column="Smooth", platform="android", show_in_tree=False),
    MetricDef(key="cpu_usage", label="App CPU Usage", unit="%", group="CPU Usage", csv_column="App Cpu Usage(%)", platform="android"),
    MetricDef(key="cpu_usage_total", label="Total CPU Usage", unit="%", group="CPU Usage", csv_column="Total Cpu Usage(%)", platform="android"),
    MetricDef(key="cpu_core", label="CPU Core Usage", unit="%", group=CPU_CORE_GROUP, csv_column="", platform="android"),
    MetricDef(key="cpu_freq", label="CPU Core Frequency", unit="MHz", group=CPU_FREQ_GROUP, csv_column="", platform="android"),
    MetricDef(key="power", label="Power", unit="W", group="Power", csv_column="Power(W)", platform="android", supported_modes=("wifi",)),
    MetricDef(key="voltage", label="Voltage", unit="V", group="Voltage", csv_column="Voltage(V)", platform="android", show_in_tree=False, supported_modes=("wifi",)),
    MetricDef(key="current", label="Current", unit="A", group="Current", csv_column="Current(A)", platform="android", show_in_tree=False, supported_modes=("wifi",)),
    MetricDef(key="frame_power", label="Frame Power", unit="W", group="Frame Power", csv_column="Frame Power(W)", platform="android", supported_modes=("wifi",)),
    MetricDef(key="cpu_temp", label="CPU Temperature", unit="°C", group="Temperature", csv_column="Cpu Temp(°C)", platform="android"),
    MetricDef(key="gpu_temp", label="GPU Temperature", unit="°C", group="Temperature", csv_column="Gpu Temp(°C)", platform="android"),
    MetricDef(key="battery_temp", label="Battery Temperature", unit="°C", group="Temperature", csv_column="Battery Temp(°C)", platform="android"),
    MetricDef(key="gpu_frequency", label="GPU Frequency", unit="MHz", group="GPU Frequency", csv_column="Gpu Frequency(MHz)", platform="android"),
    MetricDef(key="gpu_usage", label="GPU Usage", unit="%", group="GPU Usage", csv_column="Gpu Usage(%)", platform="android"),
    MetricDef(key="memory", label="Memory PSS", unit="KB", group="Memory", csv_column="Memory PSS(KB)", platform="android"),
]

ANDROID_DYNAMIC_METRIC_KEYS: list[str] = [
    "gpu_counter",
    "cpu_core",
    "cpu_freq",
]


def cpu_core_usage_key(core_id: int) -> str:
    return f"{DynamicMetricType.CPU_CORE.value}:{CPU_CORE_GROUP}:Core {core_id}"


def cpu_core_freq_key(core_id: int) -> str:
    return f"{DynamicMetricType.CPU_FREQ.value}:{CPU_FREQ_GROUP}:Core {core_id}"


def parse_cpu_id_list(text: str) -> list[int]:
    """解析 `0-7` / `0-3,6-7` 这类 CPU present/possible 列表。"""
    ids: set[int] = set()
    for part in (text or "").replace("\n", ",").split(","):
        part = part.strip()
        if not part:
            continue
        if "-" in part:
            left, right = part.split("-", 1)
            if left.strip().isdigit() and right.strip().isdigit():
                start = int(left)
                stop = int(right)
                if stop >= start:
                    ids.update(range(start, stop + 1))
            continue
        if part.isdigit():
            ids.add(int(part))
    return sorted(ids)


def build_cpu_core_metric_defs(core_ids, platform: str = "android") -> list[MetricDef]:
    """按核号构建各核占用 / 频率动态 MetricDef。"""
    defs: list[MetricDef] = []
    for raw_id in core_ids or []:
        try:
            core_id = int(raw_id)
        except (TypeError, ValueError):
            continue
        if core_id < 0:
            continue
        label = f"Core {core_id}"
        defs.append(MetricDef(
            key=cpu_core_usage_key(core_id),
            label=label,
            unit="%",
            group=CPU_CORE_GROUP,
            csv_column=cpu_core_usage_key(core_id),
            is_dynamic=True,
            show_in_tree=False,
            dynamic_def=DynamicDef(
                type=DynamicMetricType.CPU_CORE,
                group_id=0,
                series_id=core_id,
            ),
            platform=platform,
        ))
        defs.append(MetricDef(
            key=cpu_core_freq_key(core_id),
            label=label,
            unit="MHz",
            group=CPU_FREQ_GROUP,
            csv_column=cpu_core_freq_key(core_id),
            is_dynamic=True,
            show_in_tree=False,
            dynamic_def=DynamicDef(
                type=DynamicMetricType.CPU_FREQ,
                group_id=1,
                series_id=core_id,
            ),
            platform=platform,
        ))
    return defs


def core_ids_from_samples(samples) -> list[int]:
    """从已解析的 MetricSample 中提取核号。"""
    ids: set[int] = set()
    prefixes = (
        f"{DynamicMetricType.CPU_CORE.value}:",
        f"{DynamicMetricType.CPU_FREQ.value}:",
    )
    for sample in samples or []:
        key = getattr(sample, "key", "") or ""
        if not key.startswith(prefixes):
            continue
        label = key.rsplit(":", 1)[-1]
        if not label.startswith("Core "):
            continue
        try:
            ids.add(int(label[5:]))
        except ValueError:
            continue
    return sorted(ids)


def build_gpu_counter_metric_defs(gpu_group_infos) -> list[MetricDef]:
    """从设备返回的 gpu_group_infos 构建动态 MetricDef 列表。"""
    defs: list[MetricDef] = []
    if not gpu_group_infos:
        return defs
    for group_info in gpu_group_infos:
        group_id = int(getattr(group_info, "id", 0))
        group_name = str(getattr(group_info, "name", "")).strip() or f"GPU Group {group_id}"
        for metric_info in getattr(group_info, "metricInfos", []):
            series_id = int(getattr(metric_info, "id", 0))
            metric_name = str(getattr(metric_info, "name", "")).strip() or f"Metric {series_id}"
            metric_unit = str(getattr(metric_info, "unit", "") or "").strip()
            defs.append(MetricDef(
                key=f"{DynamicMetricType.GPU_COUNTER.value}:{group_name}:{metric_name}",
                label=metric_name,
                unit=metric_unit,
                group=group_name,
                csv_column=f"{DynamicMetricType.GPU_COUNTER.value}:{group_name}:{metric_name}",
                is_dynamic=True,
                dynamic_def=DynamicDef(
                    type=DynamicMetricType.GPU_COUNTER,
                    group_id=group_id,
                    series_id=series_id,
                ),
                platform="android",
            ))
    return defs


def parse_android_performance_to_samples(
    data,
    base_timestamp_ns: int,
    gpu_id_to_key: dict[tuple[int, int], str] | None = None,
) -> list[MetricSample]:
    """将 Android protobuf Performance 消息解包为 MetricSample 列表。"""
    samples: list[MetricSample] = []

    try:
        ts_ns = int(getattr(data, "timestamp", 0) or 0)
    except (TypeError, ValueError):
        return samples
    if ts_ns <= 0:
        return samples

    if hasattr(data, "HasField") and data.HasField("power"):
        try:
            samples.append(MetricSample(key="power", timestamp_ns=ts_ns, value=float(data.power.power)))
        except (TypeError, ValueError, AttributeError):
            pass
        try:
            samples.append(MetricSample(key="voltage", timestamp_ns=ts_ns, value=float(data.power.volatage)))
        except (TypeError, ValueError, AttributeError):
            pass
        try:
            samples.append(MetricSample(key="current", timestamp_ns=ts_ns, value=float(data.power.current)))
        except (TypeError, ValueError, AttributeError):
            pass

    if hasattr(data, "HasField") and data.HasField("fpsStat"):
        fps_stat = data.fpsStat
        try:
            samples.append(MetricSample(key="fps", timestamp_ns=ts_ns, value=float(getattr(fps_stat, "fps", 0))))
        except (TypeError, ValueError):
            pass
        try:
            samples.append(MetricSample(key="inter_frame", timestamp_ns=ts_ns, value=float(getattr(fps_stat, "insertedFps", 0))))
        except (TypeError, ValueError):
            pass
        try:
            tp90 = float(getattr(fps_stat, "tp90Fps", 0))
            if tp90 > 0:
                samples.append(MetricSample(key="tp90_fps", timestamp_ns=ts_ns, value=tp90))
        except (TypeError, ValueError):
            pass
        try:
            big_jank = int(getattr(fps_stat, "bigJank", 0))
            samples.append(MetricSample(key="big_jank", timestamp_ns=ts_ns, value=float(big_jank)))
        except (TypeError, ValueError):
            pass
        try:
            normal_jank = int(getattr(fps_stat, "normalJank", 0))
            samples.append(MetricSample(key="normal_jank", timestamp_ns=ts_ns, value=float(normal_jank)))
        except (TypeError, ValueError):
            pass
        try:
            smooth_val = float(getattr(fps_stat, "smooth", 0))
            if smooth_val >= 0:
                samples.append(MetricSample(key="smooth", timestamp_ns=ts_ns, value=smooth_val))
        except (TypeError, ValueError):
            pass
        for frame in getattr(fps_stat, "frames", []):
            try:
                frame_ts_ns = int(getattr(frame, "timestamp", 0) or 0)
                frame_duration_ns = int(getattr(frame, "duration", 0) or 0)
            except (TypeError, ValueError):
                continue
            if frame_duration_ns <= 0:
                continue
            samples.append(MetricSample(
                key="frame_time",
                timestamp_ns=frame_ts_ns if frame_ts_ns > 0 else ts_ns,
                value=frame_duration_ns / 1_000_000.0,
            ))

    if hasattr(data, "HasField") and data.HasField("framePower"):
        try:
            samples.append(MetricSample(key="frame_power", timestamp_ns=ts_ns, value=float(getattr(data.framePower, "framePower", 0))))
        except (TypeError, ValueError):
            pass

    if hasattr(data, "HasField") and data.HasField("gpuFrequency"):
        try:
            samples.append(MetricSample(key="gpu_frequency", timestamp_ns=ts_ns, value=float(getattr(data.gpuFrequency, "gpuFrequency", 0))))
        except (TypeError, ValueError):
            pass

    if hasattr(data, "HasField") and data.HasField("temperature"):
        temp = data.temperature
        try:
            samples.append(MetricSample(key="cpu_temp", timestamp_ns=ts_ns, value=float(getattr(temp, "cpuTemp", 0))))
        except (TypeError, ValueError):
            pass
        try:
            samples.append(MetricSample(key="gpu_temp", timestamp_ns=ts_ns, value=float(getattr(temp, "gpuTemp", 0))))
        except (TypeError, ValueError):
            pass
        try:
            samples.append(MetricSample(key="battery_temp", timestamp_ns=ts_ns, value=float(getattr(temp, "batteryTemp", 0))))
        except (TypeError, ValueError):
            pass

    if hasattr(data, "HasField") and data.HasField("gpuCounter"):
        for metric in data.gpuCounter.metrics:
            try:
                group_id = int(getattr(metric, "groupId", 0))
                metric_id = int(getattr(metric, "metricId", 0))
                metric_value = float(getattr(metric, "value", 0))
            except (TypeError, ValueError, AttributeError):
                continue
            key = (
                gpu_id_to_key.get((group_id, metric_id))
                if gpu_id_to_key
                else None
            ) or f"{DynamicMetricType.GPU_COUNTER.value}:{group_id}:{metric_id}"
            samples.append(MetricSample(
                key=key,
                timestamp_ns=ts_ns,
                value=metric_value,
            ))

    if hasattr(data, "HasField") and data.HasField("gpuUtilization"):
        try:
            samples.append(MetricSample(key="gpu_usage", timestamp_ns=ts_ns, value=float(data.gpuUtilization.utilization)))
        except (TypeError, ValueError, AttributeError):
            pass

    if hasattr(data, "HasField") and data.HasField("memory"):
        try:
            samples.append(MetricSample(key="memory", timestamp_ns=ts_ns, value=float(data.memory.pssKb)))
        except (TypeError, ValueError, AttributeError):
            pass

    if hasattr(data, "HasField") and data.HasField("cpuUsage"):
        cpu = data.cpuUsage
        try:
            samples.append(MetricSample(key="cpu_usage", timestamp_ns=ts_ns, value=float(getattr(cpu, "appUsage", 0))))
        except (TypeError, ValueError, AttributeError):
            pass
        try:
            samples.append(MetricSample(key="cpu_usage_total", timestamp_ns=ts_ns, value=float(getattr(cpu, "totalUsage", 0))))
        except (TypeError, ValueError, AttributeError):
            pass
        for core in getattr(cpu, "cores", []):
            try:
                core_id = int(getattr(core, "coreId", -1))
            except (TypeError, ValueError, AttributeError):
                continue
            if core_id < 0:
                continue
            try:
                samples.append(MetricSample(
                    key=cpu_core_usage_key(core_id),
                    timestamp_ns=ts_ns,
                    value=float(getattr(core, "usage", 0)),
                ))
            except (TypeError, ValueError, AttributeError):
                pass
            try:
                samples.append(MetricSample(
                    key=cpu_core_freq_key(core_id),
                    timestamp_ns=ts_ns,
                    value=float(getattr(core, "frequencyMhz", 0)),
                ))
            except (TypeError, ValueError, AttributeError):
                pass

    return samples
