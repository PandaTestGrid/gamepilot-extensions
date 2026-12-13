from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True)
class DatabaseScreenshotMappingRecord:
    ts_ns: int
    file_path: str
