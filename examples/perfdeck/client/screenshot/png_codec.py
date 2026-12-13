from __future__ import annotations

import struct
import zlib

from .models import DecodedScreenshot


PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"


def encode_png(decoded: DecodedScreenshot) -> bytes:
    raw_scanlines = _build_scanlines(decoded.width, decoded.height, decoded.rgba)
    # PNG 为无损编码，降低压缩级别可显著降低 CPU，代价是文件体积略增。
    compressed = zlib.compress(raw_scanlines, level=0)
    color_type = 6  # RGBA
    ihdr = struct.pack(">IIBBBBB", decoded.width, decoded.height, 8, color_type, 0, 0, 0)

    return b"".join(
        (
            PNG_SIGNATURE,
            _chunk(b"IHDR", ihdr),
            _chunk(b"IDAT", compressed),
            _chunk(b"IEND", b""),
        )
    )


def _build_scanlines(width: int, height: int, rgba: bytes) -> bytes:
    row_bytes = width * 4
    raw = bytearray((row_bytes + 1) * height)
    src_offset = 0
    dst_offset = 0
    for _ in range(height):
        raw[dst_offset] = 0  # no filter
        dst_offset += 1
        raw[dst_offset : dst_offset + row_bytes] = rgba[src_offset : src_offset + row_bytes]
        src_offset += row_bytes
        dst_offset += row_bytes
    return bytes(raw)


def _chunk(chunk_type: bytes, payload: bytes) -> bytes:
    chunk = chunk_type + payload
    crc = zlib.crc32(chunk) & 0xFFFFFFFF
    return struct.pack(">I", len(payload)) + chunk + struct.pack(">I", crc)

