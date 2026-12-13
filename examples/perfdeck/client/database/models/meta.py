from __future__ import annotations

from dataclasses import dataclass

from .status import DatabaseSessionStatus


@dataclass(frozen=True)
class DatabaseSessionMeta:
    session_id: str
    device_id: str
    case_name: str
    package_name: str
    platform: str
    test_mode: str
    started_at_ns: int
    status: DatabaseSessionStatus = DatabaseSessionStatus.RUNNING
