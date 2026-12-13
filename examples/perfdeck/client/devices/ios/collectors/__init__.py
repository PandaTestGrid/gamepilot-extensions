"""iOS collectors package"""

from .base import BaseCollector
from .fps import FpsCollector
from .gpu import GpuCollector
from .sysmon import SysmonCollector
from .power import PowerCollector
from .screenshot import ScreenshotCollector

__all__ = [
    "BaseCollector",
    "FpsCollector",
    "GpuCollector",
    "SysmonCollector",
    "PowerCollector",
    "ScreenshotCollector",
]
