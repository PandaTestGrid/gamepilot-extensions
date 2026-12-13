# -*- coding: utf-8 -*-
"""UI 状态提示全局出口：notify(level, msg, auto_clear_ms=...) 投递到已注册的 notifier（如 Qt Signal.emit）。"""
from __future__ import annotations

from enum import IntEnum
from typing import Callable, Optional

__all__ = ["StatusLevel", "set_status_notifier", "notify"]


class StatusLevel(IntEnum):
    DEBUG = 0
    INFO = 1
    ERROR = 2

# 默认自动清除时间：5 秒
AUTO_NOTIFICATION_CLEAR_MS = 5000

StatusNotifier = Callable[[StatusLevel, str, int], None]

_status_notifier: Optional[StatusNotifier] = None


def set_status_notifier(fn: Optional[StatusNotifier]) -> None:
    global _status_notifier
    _status_notifier = fn


def notify(level: StatusLevel, message: str, *, auto_clear_ms: int = AUTO_NOTIFICATION_CLEAR_MS) -> None:
    if not (message and message.strip()):
        return
    fn = _status_notifier
    if fn is None:
        return
    try:
        fn(level, message.strip(), int(auto_clear_ms))
    except Exception:
        pass
