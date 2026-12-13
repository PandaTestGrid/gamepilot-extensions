"""截图采集器 — DVT Screenshot Service"""

from __future__ import annotations

import asyncio
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.screenshot import Screenshot

from .base import BaseCollector

_SCREENSHOT_SAVE_POOL = ThreadPoolExecutor(
    max_workers=1,
    thread_name_prefix="IOSScreenshotSave",
)


def _save_screenshot(png_data: bytes, png_path: Path, callback, ts_ns: int) -> None:
    """在单独线程中写入 PNG 并回调。"""
    try:
        png_path.write_bytes(png_data)
        if callback:
            callback(str(png_path), ts_ns)
    except Exception:
        pass


class ScreenshotCollector(BaseCollector):
    """定时截图采集器。

    不产出 MetricSample，而是保存 PNG 文件并回调通知 UI。
    """

    def __init__(
        self,
        dvt: DvtProvider,
        bundle_id: str,
        interval_ms: int = 1000,
        output_dir: Path | None = None,
        on_screenshot_saved: callable | None = None,
        **kwargs,
    ):
        super().__init__(dvt, bundle_id, interval_ms, **kwargs)
        self._output_dir = output_dir or Path(".")
        self._on_screenshot_saved = on_screenshot_saved

    def set_interval(self, interval_ms: int) -> None:
        """运行时更新截图间隔。"""
        self._interval_ms = max(1000, interval_ms)

    async def start(self, stop_event: asyncio.Event) -> None:
        self._output_dir.mkdir(parents=True, exist_ok=True)

        async with Screenshot(self._dvt) as screenshot_service:
            while not stop_event.is_set():
                start_ns = time.monotonic_ns()
                try:
                    png_data = await screenshot_service.get_screenshot()
                    if png_data:
                        ts_ns = int(time.time_ns())
                        png_path = self._output_dir / f"{ts_ns}.png"

                        self.samples.append({
                            "timestamp": ts_ns,
                            "path": str(png_path),
                        })

                        _SCREENSHOT_SAVE_POOL.submit(
                            _save_screenshot,
                            png_data, png_path,
                            self._on_screenshot_saved, ts_ns,
                        )
                except asyncio.CancelledError:
                    break
                except Exception:
                    pass

                elapsed_ms = (time.monotonic_ns() - start_ns) / 1_000_000
                sleep_ms = self._interval_ms - elapsed_ms
                if sleep_ms > 0:
                    await asyncio.sleep(sleep_ms / 1000)
