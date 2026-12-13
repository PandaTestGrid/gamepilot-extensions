from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True)
class DecodedScreenshot:
    width: int
    height: int
    rgba: bytes
    orientation: int
    source_format: int

