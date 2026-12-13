"""iOS 设备适配与初始化."""

from .adapter import IOSAdapter
from . import init as ios_init

__all__ = ["IOSAdapter", "ios_init"]
