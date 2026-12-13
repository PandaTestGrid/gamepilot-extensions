"""GPU 占用采集器 — Graphics 服务

只产出 gpu_usage。FPS / frame_time / jank / smooth 由 FpsCollector
通过 CoreProfileSessionTap 采集，USB 与 WiFi 直连相同。
"""

from __future__ import annotations

import asyncio
import time

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.graphics import Graphics

from .base import BaseCollector


class GpuCollector(BaseCollector):

    def __init__(self, dvt: DvtProvider, bundle_id: str, interval_ms: int = 1000, **kwargs):
        super().__init__(dvt, bundle_id, interval_ms, **kwargs)

    async def start(self, stop_event: asyncio.Event) -> None:
        async with Graphics(self._dvt) as graphics:
            async for stats in graphics:
                if stop_event.is_set():
                    break
                if not isinstance(stats, dict):
                    continue

                ts = int(time.time_ns())
                from metric import MetricSample
                samples = []

                gpu_val = stats.get("Device Utilization %")
                if gpu_val is not None:
                    samples.append(MetricSample(key="gpu_usage", timestamp_ns=ts, value=round(gpu_val, 1)))
                    self.samples.append({"timestamp": ts, "gpu_util": round(gpu_val, 1)})

                if samples:
                    self._emit(samples)
