"""测试运行器：开启测试、采集性能数据、结束测试。"""

from __future__ import annotations

import time
import threading
from typing import Any, Optional, Callable

from config import TestConfig
from config.schema import DevicePlatform
from devices.android import AndroidAdapter
from devices.ios import IOSAdapter
from devices.windows import WindowsAdapter
from log import log
from metric import MetricRegistry
from notification import StatusLevel, notify


class TestRunner:

    def __init__(self, config: TestConfig) -> None:
        self.config = config
        self._adapters: dict[DevicePlatform, Any] = {}

    def start_test(self) -> Optional[Any]:
        platform = DevicePlatform(self.config.platform)

        # 运行时配置字典，传给各平台适配器 / init 使用
        run_config = {
            "case_name": self.config.name,
            "device_id": self.config.device_id,
            "platform": self.config.platform,
            "duration_seconds": self.config.duration_seconds,
            "metrics": self.config.metrics,
            "package": self.config.package,
            "pid": self.config.pid,
            "test_mode": self.config.test_mode,
            "output_dir": self.config.output_dir,
            **self.config.extra,
        }
        if platform == DevicePlatform.ANDROID:
            adapter = AndroidAdapter(device_id=self.config.device_id, config=run_config)
        elif platform == DevicePlatform.IOS:
            adapter = IOSAdapter(device_id=self.config.device_id, config=run_config)
        elif platform == DevicePlatform.WINDOWS:
            adapter = WindowsAdapter(device_id=self.config.device_id, config=run_config)
        else:
            msg = f"当前平台暂不支持: {platform.value}"
            log(msg)
            notify(StatusLevel.ERROR, msg)
            raise RuntimeError(msg)
        self._adapters[platform] = adapter
        MetricRegistry.get_instance().register(
            MetricRegistry.get_static_defs_for_platform(platform.value)
        )
        adapter.init_device()
        adapter.start_collection()
        return adapter

    def stop_test(self, adapter) -> None:
        if adapter:
            adapter.stop_collection()
            adapter.disconnect()
            adapter.export_for_automation()

    @staticmethod
    def _wait_for_stop_or_failure(
        adapter,
        stop_event: threading.Event | None,
        timeout: float | None = None,
    ) -> None:
        """等待 stop，或采集线程已异常退出时提前返回（避免无限空等）。"""
        ev = stop_event or threading.Event()
        deadline = None if timeout is None else (time.monotonic() + max(0.0, timeout))
        while True:
            remaining = None
            if deadline is not None:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    return
            wait_s = 1.0 if remaining is None else min(1.0, remaining)
            if ev.wait(wait_s):
                return
            if getattr(adapter, "has_collection_failed", lambda: False)():
                err = getattr(adapter, "get_collection_error", lambda: None)()
                log(f"采集线程已异常退出，提前结束等待: {err or 'unknown'}")
                return

    def run(
        self,
        stop_event: threading.Event | None = None,
        on_started: Callable[[], None] | None = None,
        on_stopped: Callable[[], None] | None = None,
    ) -> int:
        """运行一次测试。返回采集到的内存样本数。"""
        adapter = self.start_test()
        if on_started is not None:
            on_started()
        try:
            if getattr(self.config, "run_forever", False):
                self._wait_for_stop_or_failure(adapter, stop_event, timeout=None)
            else:
                self._wait_for_stop_or_failure(
                    adapter, stop_event, timeout=float(self.config.duration_seconds)
                )
        finally:
            self.stop_test(adapter)
            if on_stopped is not None:
                on_stopped()
        return len(getattr(adapter, "_collected_samples", []) or [])
