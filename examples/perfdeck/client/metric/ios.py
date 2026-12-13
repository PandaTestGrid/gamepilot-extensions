"""iOS 平台的指标定义与 collector 映射。"""

from __future__ import annotations

from .types import MetricDef, ChartType


IOS_STATIC_METRICS: list[MetricDef] = [
    MetricDef(key="screenshot", label="Screenshot", unit="", group="Screenshot", csv_column="Screenshot", platform="ios", chart_type=ChartType.SCREENSHOT, supported_modes=("usb",)),
    MetricDef(key="fps", label="FPS", unit="", group="FPS", csv_column="Fps", platform="ios"),
    MetricDef(key="frame_time", label="Frame Time", unit="ms", group="FrameTime", csv_column="Frame Time(ms)", platform="ios", show_in_tree=False),
    MetricDef(key="tp90_fps", label="TP90 FPS", unit="", group="FPS", csv_column="TP90 Fps", platform="ios", show_in_tree=False),
    MetricDef(key="big_jank", label="Big Jank", unit="", group="Jank", csv_column="Big Jank", platform="ios", show_in_tree=False),
    MetricDef(key="normal_jank", label="Normal Jank", unit="", group="Jank", csv_column="Normal Jank", platform="ios", show_in_tree=False),
    MetricDef(key="smooth", label="Smooth", unit="%", group="Smooth", csv_column="Smooth", platform="ios", show_in_tree=False),
    MetricDef(key="cpu_usage", label="App CPU Usage", unit="%", group="CPU Usage", csv_column="App Cpu Usage(%)", platform="ios"),
    MetricDef(key="cpu_usage_total", label="Total CPU Usage", unit="%", group="CPU Usage", csv_column="Total Cpu Usage(%)", platform="ios"),
    MetricDef(key="gpu_usage", label="Total GPU Usage", unit="%", group="GPU", csv_column="Total Gpu Usage(%)", platform="ios"),
    MetricDef(key="footprint", label="Memory Footprint", unit="MB", group="Memory", csv_column="Footprint(MB)", platform="ios"),
    MetricDef(key="resident_memory", label="Resident Memory", unit="MB", group="Memory", csv_column="ResidentSize(MB)", platform="ios"),
    MetricDef(key="power", label="Power", unit="W", group="Power", csv_column="Power(W)", platform="ios", supported_modes=("wifi",)),
    MetricDef(key="voltage", label="Voltage", unit="V", group="Voltage", csv_column="Voltage(V)", platform="ios", show_in_tree=False, supported_modes=("wifi",)),
    MetricDef(key="current", label="Current", unit="A", group="Current", csv_column="Current(A)", platform="ios", show_in_tree=False, supported_modes=("wifi",)),
    MetricDef(key="battery_temp", label="Battery Temperature", unit="°C", group="BatteryTemperature", csv_column="Battery Temp(°C)", platform="ios"),
]

# metric key → collector ID 映射
IOS_KEY_TO_COLLECTOR: dict[str, str] = {
    "screenshot": "screenshot",
    "fps": "fps",
    "frame_time": "fps",
    "tp90_fps": "fps",
    "big_jank": "fps",
    "normal_jank": "fps",
    "smooth": "fps",
    "cpu_usage": "sysmon",
    "cpu_usage_total": "sysmon",
    "footprint": "sysmon",
    "resident_memory": "sysmon",
    "gpu_usage": "gpu",
    "power": "power",
    "voltage": "power",
    "current": "power",
    "battery_temp": "power",
}

IOS_DYNAMIC_METRIC_KEYS: list[str] = []
