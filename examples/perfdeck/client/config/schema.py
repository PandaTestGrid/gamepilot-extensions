from __future__ import annotations

from dataclasses import dataclass, field
from datetime import datetime
from typing import Any, Optional

from test_spec import (
    DevicePlatform,
    TestMode,
)
from metric import MetricRegistry


@dataclass
class TestConfig:

    name: str
    duration_seconds: float = 60.0
    platform: str = "android"
    device_id: Optional[str] = None
    package: Optional[str] = None
    pid: Optional[int] = None
    metrics: list[str] = field(default_factory=list)
    test_mode: str = TestMode.USB.value 
    output_dir: Optional[str] = None
    extra: dict[str, Any] = field(default_factory=dict)
    run_forever: bool = False

    @classmethod
    def from_dict(cls, data: dict[str, Any]) -> "TestConfig":
        
        # 设备id不能为空
        if "device_id" not in data:
            raise ValueError("测试用例必须配置 device_id")
        device_id = str(data.get("device_id")).strip()
        if not device_id:
            raise ValueError("测试用例的 device_id 不能为空")

        # 名称：可不写或为空 / null，默认 {device_id}_{年月日_时分秒}（与 cli 行内模式一致）
        raw_name = data.get("name")
        if raw_name is None:
            name = ""
        else:
            name = str(raw_name).strip()
        if not name:
            ts = datetime.now().strftime("%Y%m%d_%H%M%S")
            name = f"{device_id}_{ts}"

        # 时长校验：
        # - 未显式配置 duration_seconds 时，默认 run_forever=True；
        # - 显式配置时要求为合法数字且 >= 0。
        run_forever = bool(data.get("run_forever", False))
        if "duration_seconds" not in data:
            duration_seconds = 0.0
            run_forever = True
        else:
            try:
                duration_seconds = float(data.get("duration_seconds"))
            except Exception:
                raise ValueError(f"测试用例 '{name}' 的 duration_seconds 不是合法数字")
            if duration_seconds < 0:
                raise ValueError(f"测试用例 '{name}' 的 duration_seconds 必须 >= 0")

        # 平台：可不写或为空 / null，默认 android；有值时须在 DevicePlatform 中
        raw_platform = data.get("platform")
        if raw_platform is None:
            platform_raw = ""
        else:
            platform_raw = str(raw_platform).strip().lower()
        if not platform_raw:
            platform_raw = DevicePlatform.ANDROID.value
        try:
            platform_enum = DevicePlatform(platform_raw)
        except ValueError:
            raise ValueError(f"测试用例 '{name}' 使用了不支持的平台: {platform_raw}")

        # 目标：windows 用 pid；其它平台用 package
        package: Optional[str]
        pid: Optional[int]
        if platform_enum == DevicePlatform.WINDOWS:
            if "pid" not in data or data.get("pid") is None:
                raise ValueError("windows 测试用例必须配置 pid")
            try:
                pid = int(data.get("pid"))
            except Exception:
                raise ValueError(f"测试用例 '{name}' 的 pid 不是合法整数")
            if pid <= 0:
                raise ValueError(f"测试用例 '{name}' 的 pid 必须 > 0")
            raw_package = data.get("package")
            package = str(raw_package).strip() if raw_package is not None else ""
            if not package:
                package = f"pid({pid})"
        else:
            pid = None
            if "package" not in data:
                raise ValueError("测试用例必须配置 package")
            package = str(data.get("package")).strip()
            if not package:
                raise ValueError("测试用例的 package 不能为空")

        # 测试模式校验（未配置时默认 usb）
        mode_raw = str(data.get("test_mode", "")).strip().lower()
        if not mode_raw:
            mode_raw = TestMode.USB.value
        try:
            mode_enum = TestMode(mode_raw)
        except ValueError:
            raise ValueError(f"测试用例 '{name}' 使用了不支持的测试模式: {mode_raw}")
        mode = mode_enum.value

        # 指标：
        # - 未配置 metrics、或为 null 时，默认填入当前平台+test_mode 下支持的全部指标；
        # - 显式配置时忽略当前平台/模式不支持的项，不中断采集。
        if "metrics" not in data or data.get("metrics") is None:
            metrics = MetricRegistry.default_metrics_for_platform_and_mode(platform_enum.value, mode_enum.value)
        else:
            raw_metrics = data.get("metrics")
            if isinstance(raw_metrics, str):
                raw_metrics = [raw_metrics]
            metrics = [str(m) for m in raw_metrics]
        metrics = MetricRegistry.filter_metrics_for_platform(platform_enum.value, metrics, mode)
        if not metrics:
            raise ValueError(
                f"无有效指标配置"
            )

        # 输出目录：未配置或为空则当前工作目录（与 CLI 行内 --output-dir 一致）
        raw_output_dir = data.get("output_dir")
        if raw_output_dir is None:
            output_dir = "."
        else:
            output_dir = str(raw_output_dir).strip() or "."

        _extra = data.get("extra", {})
        if _extra is None or not isinstance(_extra, dict):
            extra: dict[str, Any] = {}
        else:
            extra = dict(_extra)
        device_ip = str(data.get("device_ip") or extra.get("device_ip") or "").strip()
        if device_ip:
            extra["device_ip"] = device_ip

        return cls(
            name=name,
            duration_seconds=duration_seconds,
            platform=platform_enum.value,
            device_id=device_id,
            package=package,
            pid=pid,
            metrics=metrics,
            output_dir=output_dir,
            extra=extra,
            test_mode=mode,
            run_forever=run_forever,
        )
