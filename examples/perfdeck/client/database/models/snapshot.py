from __future__ import annotations

from dataclasses import dataclass

from .status import DatabaseSessionStatus


@dataclass(frozen=True)
class DatabaseSessionSnapshot:
    session_id: str
    device_id: str
    case_name: str
    package_name: str
    platform: str
    test_mode: str
    started_at_ns: int
    ended_at_ns: int | None
    status: DatabaseSessionStatus
    sample_count: int
    screenshot_count: int
