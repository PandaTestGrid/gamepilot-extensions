"""使用 OpenCV（及 NumPy 向量化）将原始截图 buffer 转为 RGBA8888。

RGBA8888 由 ``decoder.py`` 直接解码（已是整块拷贝，不经本模块）。

OpenCV 的 ``cvtColor`` 覆盖常见 packed 格式；其余格式用 NumPy 与现有 ``decoder.py``
语义对齐（查表、HDR clip 等）。若未安装 ``cv2``，``decoder`` 模块会回退到纯 Python 路径。
"""

from __future__ import annotations

import numpy as np

from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2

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

# 与 decoder.py 中查表一致，改为 ndarray 以支持向量化索引
_U8_FROM_5BIT = np.array([v * 255 // 31 for v in range(32)], dtype=np.uint8)
_U8_FROM_6BIT = np.array([v * 255 // 63 for v in range(64)], dtype=np.uint8)
_U8_FROM_4BIT = np.array([v * 17 for v in range(16)], dtype=np.uint8)
_U8_FROM_10BIT = np.array([v * 255 // 1023 for v in range(1024)], dtype=np.uint8)
_U8_FROM_2BIT_A = np.array([0, 85, 170, 255], dtype=np.uint8)


def raw_to_rgba_opencv(
    pixel_format: int,
    raw: bytes | bytearray | memoryview,
    width: int,
    height: int,
    stride_bytes: int,
    bytes_per_px: int,
) -> bytes:
    import cv2  # type: ignore[import-not-found]

    mv = memoryview(raw)
    row_bytes = width * bytes_per_px

    def _tight_u8() -> np.ndarray:
        if stride_bytes == row_bytes:
            total = height * stride_bytes
            return np.frombuffer(mv[:total], dtype=np.uint8).reshape(
                height, row_bytes
            )
        out = np.empty((height, row_bytes), dtype=np.uint8)
        for y in range(height):
            start = y * stride_bytes
            out[y, :] = mv[start : start + row_bytes]
        return out

    if pixel_format == RGBA8888:
        plane = _tight_u8().reshape(height, width, 4)
        return np.ascontiguousarray(plane).tobytes()

    if pixel_format == RGBX8888:
        plane = _tight_u8().reshape(height, width, 4)
        rgb = plane[:, :, :3]
        return cv2.cvtColor(rgb, cv2.COLOR_RGB2RGBA).tobytes()

    if pixel_format == BGRA8888:
        plane = _tight_u8().reshape(height, width, 4)
        return cv2.cvtColor(plane, cv2.COLOR_BGRA2RGBA).tobytes()

    if pixel_format == BGRX8888:
        plane = _tight_u8().reshape(height, width, 4)
        bgr = plane[:, :, :3]
        return cv2.cvtColor(bgr, cv2.COLOR_BGR2RGBA).tobytes()

    if pixel_format == RGB888:
        plane = _tight_u8().reshape(height, width, 3)
        return cv2.cvtColor(plane, cv2.COLOR_RGB2RGBA).tobytes()

    if pixel_format == RGB565:
        # 不用 OpenCV 的 565→8bit：其量化系数与 daemon/decoder 查表不一致（如满红 31→248 vs 255）。
        tight = _tight_u8()
        words = tight.view(np.uint16).reshape(height, width)
        out = np.empty((height, width, 4), dtype=np.uint8)
        out[:, :, 0] = _U8_FROM_5BIT[(words >> 11) & 0x1F]
        out[:, :, 1] = _U8_FROM_6BIT[(words >> 5) & 0x3F]
        out[:, :, 2] = _U8_FROM_5BIT[words & 0x1F]
        out[:, :, 3] = 255
        return out.tobytes()

    if pixel_format == R_8 or pixel_format == A_8:
        plane = _tight_u8().reshape(height, width)
        rgba = cv2.cvtColor(plane, cv2.COLOR_GRAY2RGBA)
        return rgba.tobytes()

    if pixel_format == RGBA5551:
        tight = _tight_u8()
        words = tight.view(np.uint16).reshape(height, width)
        out = np.empty((height, width, 4), dtype=np.uint8)
        out[:, :, 0] = _U8_FROM_5BIT[(words >> 11) & 0x1F]
        out[:, :, 1] = _U8_FROM_5BIT[(words >> 6) & 0x1F]
        out[:, :, 2] = _U8_FROM_5BIT[(words >> 1) & 0x1F]
        out[:, :, 3] = np.where(words & 0x1, 255, 0).astype(np.uint8)
        return out.tobytes()

    if pixel_format == RGBA4444:
        tight = _tight_u8()
        words = tight.view(np.uint16).reshape(height, width)
        out = np.empty((height, width, 4), dtype=np.uint8)
        out[:, :, 0] = _U8_FROM_4BIT[(words >> 12) & 0x0F]
        out[:, :, 1] = _U8_FROM_4BIT[(words >> 8) & 0x0F]
        out[:, :, 2] = _U8_FROM_4BIT[(words >> 4) & 0x0F]
        out[:, :, 3] = _U8_FROM_4BIT[words & 0x0F]
        return out.tobytes()

    if pixel_format == RGBA1010102:
        tight = _tight_u8()
        words = tight.view(np.uint32).reshape(height, width)
        out = np.empty((height, width, 4), dtype=np.uint8)
        out[:, :, 0] = _U8_FROM_10BIT[(words >> 22) & 0x3FF]
        out[:, :, 1] = _U8_FROM_10BIT[(words >> 12) & 0x3FF]
        out[:, :, 2] = _U8_FROM_10BIT[(words >> 2) & 0x3FF]
        out[:, :, 3] = _U8_FROM_2BIT_A[words & 0x3]
        return out.tobytes()

    if pixel_format == RGBA_FP16:
        tight = _tight_u8()
        fp = tight.view(np.float16).reshape(height, width, 4).astype(np.float32)
        out = np.empty((height, width, 4), dtype=np.uint8)
        for c in range(4):
            out[:, :, c] = _float_channel_to_u8_vec(fp[:, :, c])
        return out.tobytes()

    raise ValueError(f"decoder_opencv 未实现格式: {pixel_format}")


def _float_channel_to_u8_vec(v: np.ndarray) -> np.ndarray:
    """与 decoder._hdr_channel_to_u8 语义一致的向量化版本。"""
    out = np.zeros(v.shape, dtype=np.uint8)
    finite = np.isfinite(v)
    ge = finite & (v >= 1.0)
    mid = finite & (v > 0.0) & (v < 1.0)
    out[ge] = 255
    out[mid] = np.rint(v[mid] * 255.0).astype(np.uint8)
    return out
