"""FPS 采集器 — CoreProfileSessionTap

保存每一帧的：
- timestamp: 帧开始时间（wall clock ns，与 time.time_ns() 对齐）
- frame_time_ns: 帧耗时（ns）

帧事件匹配方式（参照 py-ios-device）：
  kdbg_extract(debugid) == (class=0x31, subclass=0x80, code=0xc6)

并行模拟 PerfDog frame time：过滤器 (0x31, 0x80, 0x42)，
身份变化才配对，jg.R 把两端 mach 转成墙钟后交给 ow.D(start, end)。
"""

from __future__ import annotations

import asyncio
import struct
import time
import uuid

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.core_profile_session_tap import CoreProfileSessionTapChannel

from metric import MetricSample
from .base import BaseCollector

NANO_SECOND = 1_000_000_000
MIN_FRAME_TIME_NS = 4_000_000  # 4ms，低于此的视为伪帧事件
KD_BUF_FMT = "<QLLQQQQLLQ"
KD_BUF_SIZE = 64

# kdf2 过滤器
KDF2_FILTER = {
    630784000,      # 0x259C0000 — PERF 事件 (class=0x25)
    833617920,      # 0x31AC0000 — CA 事件 (class=0x31, sub=0xAC)
    830472192,      # 0x31800000 — CA 0x31/0x80 整族
    830472456,      # 0x31800108 — PerfDog 配对事件 (class=0x31, sub=0x80, code=0x42)
    830472984,      # 0x31800318 — PerfDeck 帧事件 (class=0x31, sub=0x80, code=0xc6)
}

# py-ios-device 用三元组匹配帧事件: (class=0x31, subclass=0x80, code=0xc6)
FRAME_CLASS = 0x31
FRAME_SUBCLASS = 0x80
FRAME_CODE = 0xc6

# PerfDog y.t()：真正拿来配对 frame time 的过滤器
PD_FT_CLASS = 0x31
PD_FT_SUBCLASS = 0x80
PD_FT_CODE = 0x42


def _kdbg_fields(debugid: int) -> tuple[int, int, int]:
    return (debugid >> 24) & 0xFF, (debugid >> 16) & 0xFF, (debugid >> 2) & 0x3FFF


def _is_frame_event(debugid: int) -> bool:
    """参照 py-ios-device 的 kdbg_extract_all 判断是否为帧事件"""
    cls, sub, code = _kdbg_fields(debugid)
    return cls == FRAME_CLASS and sub == FRAME_SUBCLASS and code == FRAME_CODE


def _is_perfdog_ft_event(debugid: int) -> bool:
    cls, sub, code = _kdbg_fields(debugid)
    return cls == PD_FT_CLASS and sub == PD_FT_SUBCLASS and code == PD_FT_CODE


def _perfdog_pairing_keys(arg3: int, arg4: int) -> tuple[tuple[int, int], tuple[int, int]]:
    """PerfDog f 构造：从 y.O/y.J（C[2]/C[3]）拆出两对 oe 作为身份。"""
    packed = arg3 & 0xFFFFFFFF
    return (((packed >> 16) & 0xFFFF, arg4), (packed & 0xFFFF, 0))


class FpsCollector(BaseCollector):

    def __init__(self, dvt: DvtProvider, bundle_id: str, interval_ms: int = 1000,
                 mach_time_factor: float = 125 / 3, **kwargs):
        super().__init__(dvt, bundle_id, interval_ms, **kwargs)
        self._mach_time_factor = mach_time_factor
        self._channel = None
        self._service = None
        self._time_base_mach: int = 0
        self._time_base_wall_ns: int = 0
        self._fps_window_start_ns: int = 0
        self._fps_frame_count: int = 0
        self._window_frame_durations_ns: list[int] = []
        self._pd_last_ts: int | None = None
        self._pd_last_keys: tuple[tuple[int, int], tuple[int, int]] | None = None

    async def init(self) -> None:
        self._channel = CoreProfileSessionTapChannel(self._dvt)
        await self._channel.connect()
        self._service = self._channel.service

        # 获取设备时间校准信息
        from pymobiledevice3.services.dvt.instruments.device_info import DeviceInfo
        async with DeviceInfo(self._dvt) as device_info:
            mach_info = await device_info.mach_time_info()
            self._time_base_mach = mach_info[0]
            numer = mach_info[1]
            denom = mach_info[2]
            self._mach_time_factor = numer / denom
        self._time_base_wall_ns = time.time_ns()

        config = {
            "tc": [{
                "kdf2": KDF2_FILTER,
                "tk": 3,
                "uuid": str(uuid.uuid4()),
            }],
            "rp": 10,
            "ur": 500,
        }
        await self._service.set_config_(config)
        await self._service.start()

    def _mach_to_wall_ns(self, mach_ts: int) -> int:
        """将设备 mach_absolute_time 转换为 wall clock 纳秒时间戳"""
        offset_ns = int((mach_ts - self._time_base_mach) * self._mach_time_factor)
        return self._time_base_wall_ns + offset_ns

    async def start(self, stop_event: asyncio.Event) -> None:
        last_frame_ts = None

        while not stop_event.is_set():
            try:
                msg = await asyncio.wait_for(self._service.messages.get(), timeout=1.0)
            except asyncio.TimeoutError:
                continue
            except (asyncio.CancelledError, Exception):
                break

            if not isinstance(msg, bytes) or len(msg) < KD_BUF_SIZE:
                continue
            if msg.startswith(b"bplist") or msg.startswith(b"\x07X\xa2Y"):
                continue

            offset = 16 if msg[:4] == b"\x00\x02\xaa\x55" else 0

            while offset + KD_BUF_SIZE <= len(msg):
                rec = struct.unpack_from(KD_BUF_FMT, msg, offset)
                offset += KD_BUF_SIZE

                ts = rec[0]
                debugid = rec[7]
                # kd_buf: ts + arg1(as 2x u32) + arg2..arg5 + debugid + cpuid + unused
                # PerfDog C[2]/C[3] = arg3/arg4 = rec[4]/rec[5]
                arg3 = rec[4]
                arg4 = rec[5]

                if _is_perfdog_ft_event(debugid):
                    self._simulate_perfdog_frame_time(ts, arg3, arg4)

                if not _is_frame_event(debugid):
                    continue

                if last_frame_ts is not None and ts > last_frame_ts:
                    cost_ns = (ts - last_frame_ts) * self._mach_time_factor

                    if MIN_FRAME_TIME_NS < cost_ns < NANO_SECOND:
                        frame_start_wall = self._mach_to_wall_ns(last_frame_ts)
                        # frame_time 暂时改走 PerfDog 配对，这里只给 0xc6 的 FPS/jank 计数

                        # 收集窗口内帧时间
                        self._fps_frame_count += 1
                        self._window_frame_durations_ns.append(int(cost_ns))
                        if self._fps_window_start_ns == 0:
                            self._fps_window_start_ns = frame_start_wall
                        elif frame_start_wall - self._fps_window_start_ns >= NANO_SECOND:
                            fps_val = self._fps_frame_count * NANO_SECOND / (frame_start_wall - self._fps_window_start_ns)
                            stats = self._compute_frame_stats(self._window_frame_durations_ns)
                            self._emit([
                                MetricSample(key="fps", timestamp_ns=frame_start_wall, value=round(fps_val, 1)),
                                MetricSample(key="tp90_fps", timestamp_ns=frame_start_wall, value=stats["tp90_fps"]),
                                MetricSample(key="big_jank", timestamp_ns=frame_start_wall, value=float(stats["big_jank"])),
                                MetricSample(key="normal_jank", timestamp_ns=frame_start_wall, value=float(stats["normal_jank"])),
                                MetricSample(key="smooth", timestamp_ns=frame_start_wall, value=stats["smooth"]),
                            ])
                            self._fps_window_start_ns = frame_start_wall
                            self._fps_frame_count = 0
                            self._window_frame_durations_ns = []

                last_frame_ts = ts

    def _simulate_perfdog_frame_time(self, ts: int, arg3: int, arg4: int) -> None:
        """按 PerfDog 身份变化配对 frame time。

        过滤器命中后：
        - 身份（arg3/arg4 拆出的两对 oe）相同则跳过，不更新锚点
        - 身份变化则用「上次时间戳, 本次时间戳」配对
        - mach → wall 后按两端墙钟算出 duration
        """
        keys = _perfdog_pairing_keys(arg3, arg4)
        if self._pd_last_ts is None:
            self._pd_last_ts = ts
            self._pd_last_keys = keys
            return
        if keys == self._pd_last_keys:
            return

        start_wall_ns = self._mach_to_wall_ns(self._pd_last_ts)
        end_wall_ns = self._mach_to_wall_ns(ts)
        dt_ms = (end_wall_ns - start_wall_ns) / 1_000_000
        self.samples.append({
            "timestamp": start_wall_ns,
            "frame_time_ns": int(end_wall_ns - start_wall_ns),
        })
        self._emit([
            MetricSample(key="frame_time", timestamp_ns=start_wall_ns, value=dt_ms),
        ])
        self._pd_last_ts = ts
        self._pd_last_keys = keys

    @staticmethod
    def _compute_frame_stats(durations_ns: list[int]) -> dict[str, float]:
        """与 HappyAndroidDaemon fps_stat.cpp 保持一致的统计算法。"""
        n = len(durations_ns)
        if n == 0:
            return {"tp90_fps": 0.0, "big_jank": 0, "normal_jank": 0, "smooth": 100.0}

        sum_dur = sum(durations_ns)
        avg_dur = sum_dur / n
        threshold_big = avg_dur * 1.5
        threshold_normal = avg_dur * 1.2
        smooth_threshold_ns = 40_000_000  # 40ms

        big_jank = 0
        normal_jank = 0
        smooth_count = 0
        for d in durations_ns:
            if d >= threshold_big:
                big_jank += 1
            elif d >= threshold_normal:
                normal_jank += 1
            if d < smooth_threshold_ns:
                smooth_count += 1

        sorted_durs = sorted(durations_ns)
        p90_idx = min(int(n * 0.9), n - 1)
        tp90_fps = 1e9 / sorted_durs[p90_idx] if sorted_durs[p90_idx] > 0 else 0.0

        return {
            "tp90_fps": round(tp90_fps, 1),
            "big_jank": big_jank,
            "normal_jank": normal_jank,
            "smooth": round(smooth_count / n * 100.0, 1),
        }

    async def cleanup(self) -> None:
        if self._service:
            try:
                await self._service.stop()
                await asyncio.sleep(0.1)
            except Exception:
                pass
