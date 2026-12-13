"""采集器基类"""

from __future__ import annotations

import asyncio
from abc import ABC, abstractmethod
from typing import Callable, TYPE_CHECKING

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider

if TYPE_CHECKING:
    from metric import MetricSample


class BaseCollector(ABC):

    def __init__(
        self,
        dvt: DvtProvider,
        bundle_id: str,
        interval_ms: int = 1000,
        on_samples: Callable[[list[MetricSample]], None] | None = None,
    ):
        self._dvt = dvt
        self._bundle_id = bundle_id
        self._interval_ms = interval_ms
        self._on_samples = on_samples
        self.samples: list[dict] = []

    @property
    def interval_ms(self) -> int:
        return self._interval_ms

    @interval_ms.setter
    def interval_ms(self, value: int) -> None:
        self._interval_ms = max(100, value)

    def _emit(self, samples: list[MetricSample]) -> None:
        """产出 MetricSample：回调给 adapter（实时 UI）。"""
        if self._on_samples and samples:
            self._on_samples(samples)

    async def init(self) -> None:
        pass

    @abstractmethod
    async def start(self, stop_event: asyncio.Event) -> None:
        ...

    async def cleanup(self) -> None:
        pass
