from __future__ import annotations

from pathlib import Path

from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2

from .decoder import apply_orientation, decode_performance_screenshot, decode_screenshot
from .models import DecodedScreenshot
from .png_codec import encode_png

_SCREENSHOT_SAVE_MAX_WIDTH = 1280
_SCREENSHOT_SAVE_MAX_HEIGHT = 720

def screenshot_to_png_bytes(
    screenshot: perfdeck_pb2.ScreenShot,
    *,
    apply_display_orientation: bool = True,
    max_width: int | None = None,
    max_height: int | None = None,
) -> bytes:
    decoded = decode_screenshot(screenshot)
    # Daemon 未回传 orientation 时 apply_orientation 为空操作；保留参数便于日后恢复。
    if apply_display_orientation:
        decoded = apply_orientation(decoded)
    decoded = _downscale_if_needed(decoded, max_width=max_width, max_height=max_height)
    return encode_png(decoded)


def performance_to_png_bytes(
    perf: perfdeck_pb2.Performance,
    *,
    apply_display_orientation: bool = True,
    max_width: int | None = None,
    max_height: int | None = None,
) -> bytes | None:
    decoded = decode_performance_screenshot(perf)
    if decoded is None:
        return None
    # 同上：orientation 未回传时 apply_orientation 无实际旋转。
    if apply_display_orientation:
        decoded = apply_orientation(decoded)
    decoded = _downscale_if_needed(decoded, max_width=max_width, max_height=max_height)
    return encode_png(decoded)


def save_screenshot_png(
    screenshot: perfdeck_pb2.ScreenShot,
    output_path: str | Path,
    *,
    apply_display_orientation: bool = True,
    max_width: int | None = None,
    max_height: int | None = None,
) -> Path:
    output = Path(output_path)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(
        screenshot_to_png_bytes(
            screenshot,
            apply_display_orientation=apply_display_orientation,
            max_width=max_width,
            max_height=max_height,
        )
    )
    return output


def save_performance_screenshot_png(
    perf: perfdeck_pb2.Performance,
    output_path: str | Path,
    *,
    apply_display_orientation: bool = True,
    max_width: int = _SCREENSHOT_SAVE_MAX_WIDTH,
    max_height: int = _SCREENSHOT_SAVE_MAX_HEIGHT,
) -> Path | None:
    png_bytes = performance_to_png_bytes(
        perf,
        apply_display_orientation=apply_display_orientation,
        max_width=max_width,
        max_height=max_height,
    )
    if png_bytes is None:
        return None

    output = Path(output_path)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(png_bytes)
    return output


def _downscale_if_needed(
    decoded: DecodedScreenshot,
    *,
    max_width: int | None,
    max_height: int | None,
) -> DecodedScreenshot:
    src_w = int(decoded.width)
    src_h = int(decoded.height)
    if src_w <= 0 or src_h <= 0:
        return decoded

    cap_w = int(max_width or 0)
    cap_h = int(max_height or 0)
    if cap_w <= 0 and cap_h <= 0:
        return decoded

    # 横竖屏：将 (max_width, max_height) 视为「长边上限、短边上限」（取较大者为长边 cap），
    # 与图像自身长/短边比较；仅单边有效时仍按像素宽/高轴约束（与旧行为一致）。
    if cap_w > 0 and cap_h > 0:
        src_long = max(src_w, src_h)
        src_short = min(src_w, src_h)
        long_cap = max(cap_w, cap_h)
        short_cap = min(cap_w, cap_h)
        scale = min(long_cap / src_long, short_cap / src_short, 1.0)
    else:
        scale_w = (cap_w / src_w) if cap_w > 0 else 1.0
        scale_h = (cap_h / src_h) if cap_h > 0 else 1.0
        scale = min(scale_w, scale_h, 1.0)
    if scale >= 1.0:
        return decoded

    dst_w = max(1, int(src_w * scale))
    dst_h = max(1, int(src_h * scale))
    resized = _resize_rgba_nearest(decoded.rgba, src_w, src_h, dst_w, dst_h)
    return DecodedScreenshot(
        width=dst_w,
        height=dst_h,
        rgba=resized,
        orientation=decoded.orientation,
        source_format=decoded.source_format,
    )


def _resize_rgba_nearest(
    rgba: bytes,
    src_w: int,
    src_h: int,
    dst_w: int,
    dst_h: int,
) -> bytes:
    out = bytearray(dst_w * dst_h * 4)
    src_stride = src_w * 4
    out_off = 0
    for y in range(dst_h):
        src_y = min(src_h - 1, (y * src_h) // dst_h)
        row_base = src_y * src_stride
        for x in range(dst_w):
            src_x = min(src_w - 1, (x * src_w) // dst_w)
            src_off = row_base + src_x * 4
            out[out_off : out_off + 4] = rgba[src_off : src_off + 4]
            out_off += 4
    return bytes(out)

