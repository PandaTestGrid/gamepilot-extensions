"""电池功耗 / 温度采集器 — DiagnosticsService.get_battery()"""

from __future__ import annotations

import asyncio
import time

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider

from .base import BaseCollector


def _battery_temp_c(raw) -> float | None:
    """IOPMPowerSource.Temperature：常见为百分之一摄氏度（3980 → 39.8）。"""
    if raw is None:
        return None
    try:
        value = float(raw)
    except (TypeError, ValueError):
        return None
    if value > 1000:
        value /= 100.0
    elif value > 80:
        value /= 10.0
    return round(value, 1)


class PowerCollector(BaseCollector):

    def __init__(
        self, dvt: DvtProvider, bundle_id: str, interval_ms: int = 1000,
        device_id: str = None, provider=None, wanted_keys=None, **kwargs,
    ):
        super().__init__(dvt, bundle_id, interval_ms, **kwargs)
        self._device_id = device_id
        self._provider = provider
        self._wanted = wanted_keys if wanted_keys is not None else {"power", "battery_temp"}
        self._diag = None

    async def start(self, stop_event: asyncio.Event) -> None:
        from pymobiledevice3.services.diagnostics import DiagnosticsService

        provider = self._provider
        if provider is None and self._device_id:
            from pymobiledevice3.lockdown import create_using_usbmux
            try:
                provider = await create_using_usbmux(serial=self._device_id)
            except Exception:
                return
        if provider is None:
            return

        try:
            self._diag = DiagnosticsService(provider)
            await self._diag.connect()
        except Exception:
            return

        while not stop_event.is_set():
            try:
                battery = await self._diag.get_battery()
                if battery:
                    voltage_mv = battery.get("Voltage", 0) or 0
                    amperage_ma = abs(
                        battery.get("InstantAmperage", 0) or battery.get("Amperage", 0) or 0
                    )
                    power_mw = voltage_mv * amperage_ma / 1000
                    ts = int(time.time_ns())
                    temp_c = _battery_temp_c(battery.get("Temperature"))

                    self.samples.append({
                        "timestamp": ts,
                        "power_mw": round(power_mw, 1),
                        "voltage_mv": voltage_mv,
                        "current_ma": amperage_ma,
                        "battery_temp_c": temp_c,
                    })

                    from metric import MetricSample
                    emitted = []
                    if "power" in self._wanted:
                        emitted.append(
                            MetricSample(key="power", timestamp_ns=ts, value=round(power_mw / 1000, 4)),
                        )
                        if voltage_mv:
                            emitted.append(
                                MetricSample(key="voltage", timestamp_ns=ts, value=round(voltage_mv / 1000.0, 4)),
                            )
                        emitted.append(
                            MetricSample(key="current", timestamp_ns=ts, value=round(amperage_ma / 1000.0, 4)),
                        )
                    if "battery_temp" in self._wanted and temp_c is not None:
                        emitted.append(MetricSample(key="battery_temp", timestamp_ns=ts, value=temp_c))
                    if emitted:
                        self._emit(emitted)
            except Exception:
                pass
            await asyncio.sleep(self._interval_ms / 1000)

    async def cleanup(self) -> None:
        if self._diag:
            try:
                await self._diag.close()
            except Exception:
                pass
