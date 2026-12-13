"""Android 设备适配与初始化."""

from .adapter import AndroidAdapter
from . import init as android_init

__all__ = ["AndroidAdapter", "android_init"]
