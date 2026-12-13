from __future__ import annotations

from enum import Enum


class DatabaseSessionStatus(str, Enum):
    RUNNING = "RUNNING"
    FINISHED = "FINISHED"
    CRASHED = "CRASHED"
    RECOVERED = "RECOVERED"
