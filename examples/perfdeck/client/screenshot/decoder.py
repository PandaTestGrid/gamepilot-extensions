from __future__ import annotations

from collections.abc import Callable

from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2

from .models import DecodedScreenshot

RGBA8888 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBA_8888
RGBX8888 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBX_8888
RGB888 = perfdeck_pb2.SCREENSHOT_FORMAT_RGB_888
RGB565 = perfdeck_pb2.SCREENSHOT_FORMAT_RGB_565
BGRA8888 = perfdeck_pb2.SCREENSHOT_FORMAT_BGRA_8888
RGBA5551 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBA_5551
RGBA4444 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBA_4444
BGRX8888 = perfdeck_pb2.SCREENSHOT_FORMAT_BGRX_8888
A_8 = perfdeck_pb2.SCREENSHOT_FORMAT_A_8
R_8 = perfdeck_pb2.SCREENSHOT_FORMAT_R_8
RGBA_FP16 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBA_FP16
RGBA1010102 = perfdeck_pb2.SCREENSHOT_FORMAT_RGBA_1010102

ORIENTATION_0 = perfdeck_pb2.DISPLAY_ORIENTATION_0
_BytesLike = bytes | bytearray | memoryview

# 当 bpp 为 0 时，按格式推断每像素字节数（与 daemon 侧常见 HAL 一致）
_DEFAULT_BYTES_PER_PIXEL: dict[int, int] = {
    RGBA8888: 4,
    RGBX8888: 4,
    RGB888: 3,
    RGB565: 2,
    BGRA8888: 4,
    RGBA5551: 2,
    RGBA4444: 2,
    BGRX8888: 4,
    A_8: 1,
    R_8: 1,
    RGBA_FP16: 8,
    RGBA1010102: 4,
}
_U8_FROM_5BIT = [v * 255 // 31 for v in range(32)]
_U8_FROM_6BIT = [v * 255 // 63 for v in range(64)]
_U8_FROM_4BIT = [v * 17 for v in range(16)]
_U8_FROM_10BIT = [v * 255 // 1023 for v in range(1024)]
# RGBA1010102 低 2 位 alpha：与 (a2 * 255 // 3 if a2 < 3 else 255) 一致
_U8_FROM_2BIT_A = [0, 85, 170, 255]

_OPENCV_DECODE_AVAILABLE: bool | None = None


def _opencv_decode_available() -> bool:
    """是否可用 OpenCV 快速解码（lazy 探测，失败则走纯 Python）。"""
    global _OPENCV_DECODE_AVAILABLE
    if _OPENCV_DECODE_AVAILABLE is None:
        try:
            import cv2  # noqa: F401

            from . import decoder_opencv  # noqa: F401

            _OPENCV_DECODE_AVAILABLE = True
        except ImportError:
            _OPENCV_DECODE_AVAILABLE = False
    return _OPENCV_DECODE_AVAILABLE


def decode_performance_screenshot(
    perf: perfdeck_pb2.Performance,
) -> DecodedScreenshot | None:
    if perf is None or not perf.HasField("screenshot"):
        return None
    return decode_screenshot(perf.screenshot)


def decode_screenshot(
    screenshot: perfdeck_pb2.ScreenShot,
    *,
    use_opencv: bool = True,
) -> DecodedScreenshot:
    width = int(screenshot.width)
    height = int(screenshot.height)
    # daemon 侧 stride 为「每行字节数」，不是像素 stride
    stride_bytes = int(screenshot.stride)
    bpp_bits = int(screenshot.bpp)
    pixel_format = int(screenshot.format)
    # 使用 memoryview 避免整帧 bytes 复制。
    raw = memoryview(screenshot.screenshot)

    # int(screenshot.orientation)  # daemon 当前不回传有效 orientation，见下方固定为 0
    orientation = ORIENTATION_0

    if width <= 0 or height <= 0:
        raise ValueError("截图宽高无效")

    if bpp_bits > 0:
        bytes_per_px = bpp_bits // 8
    else:
        bytes_per_px = _DEFAULT_BYTES_PER_PIXEL.get(pixel_format, 0)

    if bytes_per_px <= 0:
        raise ValueError(f"无法确定每像素字节数: format={pixel_format}, bpp={bpp_bits}")

    if stride_bytes < width * bytes_per_px:
        raise ValueError(
            f"截图 stride 异常: stride_bytes={stride_bytes}, "
            f"width={width}, bytes_per_px={bytes_per_px}"
        )

    expected_size = stride_bytes * height
    if len(raw) < expected_size:
        raise ValueError(
            f"截图字节流长度不足: got={len(raw)}, expected>={expected_size}"
        )

    decoder = _FORMAT_DECODERS.get(pixel_format)
    if decoder is None:
        raise ValueError(f"暂不支持的截图格式: {pixel_format}")

    rgba: bytes
    # RGBA8888 已是 memoryview 级拷贝，经 NumPy/OpenCV 只会多一次分配与编组，实测往往无收益甚至更慢。
    if (
        use_opencv
        and _opencv_decode_available()
        and pixel_format != RGBA8888
    ):
        from .decoder_opencv import raw_to_rgba_opencv

        rgba = raw_to_rgba_opencv(
            pixel_format, raw, width, height, stride_bytes, bytes_per_px
        )
    else:
        rgba = decoder(raw, width, height, stride_bytes)
    return DecodedScreenshot(
        width=width,
        height=height,
        rgba=rgba,
        orientation=orientation,
        source_format=pixel_format,
    )


def apply_orientation(decoded: DecodedScreenshot) -> DecodedScreenshot:
    """Daemon 当前不回传有效 orientation，直接返回原图（不旋转）。

    待 daemon 回传后，可恢复基于 ``decoded.orientation`` 的分支，
    并调用本模块中的 ``_rotate_90`` / ``_rotate_180`` / ``_rotate_270``。
    """
    return decoded


def _decode_rgba8888(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    # Fast path: RGBA8888 already matches target channel layout.
    visible_row_bytes = width * 4
    expected_size = stride_bytes * height
    raw_view = memoryview(raw)
    if stride_bytes == visible_row_bytes:
        return bytes(raw_view[:expected_size])

    out = bytearray(visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        out[out_offset : out_offset + visible_row_bytes] = raw_view[
            row_start : row_start + visible_row_bytes
        ]
        out_offset += visible_row_bytes
    return bytes(out)


def _decode_rgbx8888(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(visible_row_bytes * height)
    alpha_row = bytes((255,)) * width
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + visible_row_bytes]
        out[out_offset : out_offset + visible_row_bytes : 4] = row[0:visible_row_bytes:4]
        out[out_offset + 1 : out_offset + visible_row_bytes : 4] = row[1:visible_row_bytes:4]
        out[out_offset + 2 : out_offset + visible_row_bytes : 4] = row[2:visible_row_bytes:4]
        out[out_offset + 3 : out_offset + visible_row_bytes : 4] = alpha_row
        out_offset += visible_row_bytes
    return bytes(out)


def _decode_bgra8888(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + visible_row_bytes]
        out[out_offset : out_offset + visible_row_bytes : 4] = row[2:visible_row_bytes:4]
        out[out_offset + 1 : out_offset + visible_row_bytes : 4] = row[1:visible_row_bytes:4]
        out[out_offset + 2 : out_offset + visible_row_bytes : 4] = row[0:visible_row_bytes:4]
        out[out_offset + 3 : out_offset + visible_row_bytes : 4] = row[3:visible_row_bytes:4]
        out_offset += visible_row_bytes
    return bytes(out)


def _decode_bgrx8888(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(visible_row_bytes * height)
    alpha_row = bytes((255,)) * width
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + visible_row_bytes]
        out[out_offset : out_offset + visible_row_bytes : 4] = row[2:visible_row_bytes:4]
        out[out_offset + 1 : out_offset + visible_row_bytes : 4] = row[1:visible_row_bytes:4]
        out[out_offset + 2 : out_offset + visible_row_bytes : 4] = row[0:visible_row_bytes:4]
        out[out_offset + 3 : out_offset + visible_row_bytes : 4] = alpha_row
        out_offset += visible_row_bytes
    return bytes(out)


def _decode_rgb888(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 3
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    alpha_row = bytes((255,)) * width
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        out[out_offset : out_offset + dst_visible_row_bytes : 4] = row[0:src_visible_row_bytes:3]
        out[out_offset + 1 : out_offset + dst_visible_row_bytes : 4] = row[1:src_visible_row_bytes:3]
        out[out_offset + 2 : out_offset + dst_visible_row_bytes : 4] = row[2:src_visible_row_bytes:3]
        out[out_offset + 3 : out_offset + dst_visible_row_bytes : 4] = alpha_row
        out_offset += dst_visible_row_bytes
    return bytes(out)


def _decode_rgb565(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 2
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        # 按 native uint16 视图迭代，避免逐字节拼接与大量临时对象
        for value in row.cast("H", shape=(width,)):
            out[out_offset] = _U8_FROM_5BIT[(value >> 11) & 0x1F]
            out[out_offset + 1] = _U8_FROM_6BIT[(value >> 5) & 0x3F]
            out[out_offset + 2] = _U8_FROM_5BIT[value & 0x1F]
            out[out_offset + 3] = 255
            out_offset += 4
    return bytes(out)


def _decode_rgba5551(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 2
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        for value in row.cast("H", shape=(width,)):
            out[out_offset] = _U8_FROM_5BIT[(value >> 11) & 0x1F]
            out[out_offset + 1] = _U8_FROM_5BIT[(value >> 6) & 0x1F]
            out[out_offset + 2] = _U8_FROM_5BIT[(value >> 1) & 0x1F]
            out[out_offset + 3] = 255 if (value & 0x1) else 0
            out_offset += 4
    return bytes(out)


def _decode_rgba4444(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 2
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        for value in row.cast("H", shape=(width,)):
            out[out_offset] = _U8_FROM_4BIT[(value >> 12) & 0x0F]
            out[out_offset + 1] = _U8_FROM_4BIT[(value >> 8) & 0x0F]
            out[out_offset + 2] = _U8_FROM_4BIT[(value >> 4) & 0x0F]
            out[out_offset + 3] = _U8_FROM_4BIT[value & 0x0F]
            out_offset += 4
    return bytes(out)


def _decode_r8(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    alpha_row = bytes((255,)) * width
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        out[out_offset : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 1 : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 2 : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 3 : out_offset + dst_visible_row_bytes : 4] = alpha_row
        out_offset += dst_visible_row_bytes
    return bytes(out)


def _decode_a8(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    alpha_row = bytes((255,)) * width
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        out[out_offset : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 1 : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 2 : out_offset + dst_visible_row_bytes : 4] = row
        out[out_offset + 3 : out_offset + dst_visible_row_bytes : 4] = alpha_row
        out_offset += dst_visible_row_bytes
    return bytes(out)


def _decode_rgba_fp16(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 8
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        px = row.cast("e", shape=(width, 4))
        for i in range(width):
            out[out_offset] = _hdr_channel_to_u8(float(px[i, 0]))
            out[out_offset + 1] = _hdr_channel_to_u8(float(px[i, 1]))
            out[out_offset + 2] = _hdr_channel_to_u8(float(px[i, 2]))
            out[out_offset + 3] = _hdr_channel_to_u8(float(px[i, 3]))
            out_offset += 4
    return bytes(out)


def _decode_rgba1010102(raw: _BytesLike, width: int, height: int, stride_bytes: int) -> bytes:
    src_visible_row_bytes = width * 4
    dst_visible_row_bytes = width * 4
    raw_view = memoryview(raw)
    out = bytearray(dst_visible_row_bytes * height)
    out_offset = 0
    for row_index in range(height):
        row_start = row_index * stride_bytes
        row = raw_view[row_start : row_start + src_visible_row_bytes]
        for value in row.cast("I", shape=(width,)):
            out[out_offset] = _U8_FROM_10BIT[(value >> 22) & 0x3FF]
            out[out_offset + 1] = _U8_FROM_10BIT[(value >> 12) & 0x3FF]
            out[out_offset + 2] = _U8_FROM_10BIT[(value >> 2) & 0x3FF]
            out[out_offset + 3] = _U8_FROM_2BIT_A[value & 0x3]
            out_offset += 4
    return bytes(out)


def _hdr_channel_to_u8(v: float) -> int:
    if v != v:  # NaN
        return 0
    if v <= 0.0:
        return 0
    if v >= 1.0:
        return 255
    return int(round(v * 255.0))


def _rotate_90(width: int, height: int, rgba: bytes) -> tuple[int, int, bytes]:
    out = bytearray(len(rgba))
    new_width = height
    new_height = width
    for y in range(height):
        for x in range(width):
            src = (y * width + x) * 4
            new_x = height - 1 - y
            new_y = x
            dst = (new_y * new_width + new_x) * 4
            out[dst : dst + 4] = rgba[src : src + 4]
    return new_width, new_height, bytes(out)


def _rotate_180(width: int, height: int, rgba: bytes) -> tuple[int, int, bytes]:
    out = bytearray(len(rgba))
    for y in range(height):
        for x in range(width):
            src = (y * width + x) * 4
            new_x = width - 1 - x
            new_y = height - 1 - y
            dst = (new_y * width + new_x) * 4
            out[dst : dst + 4] = rgba[src : src + 4]
    return width, height, bytes(out)


def _rotate_270(width: int, height: int, rgba: bytes) -> tuple[int, int, bytes]:
    out = bytearray(len(rgba))
    new_width = height
    new_height = width
    for y in range(height):
        for x in range(width):
            src = (y * width + x) * 4
            new_x = y
            new_y = width - 1 - x
            dst = (new_y * new_width + new_x) * 4
            out[dst : dst + 4] = rgba[src : src + 4]
    return new_width, new_height, bytes(out)


_FORMAT_DECODERS: dict[int, Callable[[_BytesLike, int, int, int], bytes]] = {
    RGBA8888: _decode_rgba8888,
    RGBX8888: _decode_rgbx8888,
    RGB888: _decode_rgb888,
    RGB565: _decode_rgb565,
    BGRA8888: _decode_bgra8888,
    RGBA5551: _decode_rgba5551,
    RGBA4444: _decode_rgba4444,
    BGRX8888: _decode_bgrx8888,
    A_8: _decode_a8,
    R_8: _decode_r8,
    RGBA_FP16: _decode_rgba_fp16,
    RGBA1010102: _decode_rgba1010102,
}
