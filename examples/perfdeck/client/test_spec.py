from __future__ import annotations

from enum import Enum
from typing import Dict

import sys
from pathlib import Path

_root = Path(__file__).resolve().parent
if _root.name == "HappyClient" and str(_root) not in sys.path:
    sys.path.insert(0, str(_root))  
from log import log
from notification import StatusLevel, notify


# 设备平台
class DevicePlatform(str, Enum):
    ANDROID = "android"
    IOS = "ios"
    WINDOWS = "windows"


# 测试模式
class TestMode(str, Enum):
    USB = "usb"
    WIFI = "wifi"


