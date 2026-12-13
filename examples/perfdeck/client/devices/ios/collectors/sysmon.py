"""CPU + 内存采集器 — Sysmontap"""

from __future__ import annotations

import asyncio
import dataclasses
import time

from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
from pymobiledevice3.services.dvt.instruments.sysmontap import Sysmontap
from pymobiledevice3.services.dvt.instruments.process_control import ProcessControl

from log import log
from .base import BaseCollector


class SysmonCollector(BaseCollector):

    def __init__(self, dvt: DvtProvider, bundle_id: str, interval_ms: int = 1000, **kwargs):
        super().__init__(dvt, bundle_id, interval_ms, **kwargs)
        self._target_pid: int | None = None
        self._last_pid_warn_mono: float = 0.0

    async def init(self) -> None:
        self._target_pid = await self._find_pid()
        if self._target_pid:
            log(f"Sysmon 目标进程: bundle={self._bundle_id} pid={self._target_pid}")
        else:
            log(f"Sysmon 未找到进程: bundle={self._bundle_id}（请确认 App 已启动）")

    async def start(self, stop_event: asyncio.Event) -> None:
        sysmontap = await Sysmontap.create(self._dvt, interval=self._interval_ms)
        last_total_cpu: float | None = None
        core_count = 0
        system_cpu_seen = False
        missing_total_logs = 0
        async with sysmontap:
            async for row in sysmontap:
                if stop_event.is_set():
                    break
                if not isinstance(row, dict):
                    continue

                parsed_cores = self._parse_core_count(row)
                if parsed_cores and core_count == 0:
                    core_count = parsed_cores
                    log(f"Sysmon CPU 按 {core_count} 核归一化（PerfDog = Xcode / 核心数）")

                # SystemCPUUsage 和 Processes 是交替两包，不能只读进程包。
                parsed_total = self._parse_total_cpu(row)
                if parsed_total is not None:
                    if not system_cpu_seen:
                        # 首包常是 0 或 100，与 pymobiledevice3 CLI 一样丢掉。
                        system_cpu_seen = True
                    else:
                        last_total_cpu = parsed_total

                if "Processes" not in row:
                    continue

                processes: list[dict] = []
                raw_processes = row.get("Processes") or {}
                if isinstance(raw_processes, dict):
                    for _pid, process_info in raw_processes.items():
                        try:
                            processes.append(dataclasses.asdict(sysmontap.process_attributes_cls(*process_info)))
                        except Exception:
                            continue

                total_cpu = last_total_cpu
                if last_total_cpu is None:
                    missing_total_logs += 1
                    if missing_total_logs == 3:
                        log(f"Sysmon 尚未收到 SystemCPUUsage，进程包字段: {sorted(row.keys())}")

                # 当前 PID 不在进程列表中时才重新查找（应用被杀后重启）
                if not any(p.get("pid") == self._target_pid for p in processes):
                    self._target_pid = await self._find_pid()

                if not self._target_pid:
                    now = time.monotonic()
                    if now - self._last_pid_warn_mono >= 5.0:
                        log(f"Sysmon 仍未找到进程: bundle={self._bundle_id}")
                        self._last_pid_warn_mono = now
                    if total_cpu is not None:
                        from metric import MetricSample
                        self._emit([
                            MetricSample(
                                key="cpu_usage_total",
                                timestamp_ns=int(time.time_ns()),
                                value=self._normalize_cpu(total_cpu, core_count),
                            ),
                        ])
                    continue

                for proc in processes:
                    if proc.get("pid") == self._target_pid:
                        ts = int(time.time_ns())
                        cpu_val = self._normalize_cpu(float(proc.get("cpuUsage", 0) or 0), core_count)
                        mem_bytes = proc.get("physFootprint", 0) or 0
                        mem_mb = round(mem_bytes / (1024 * 1024), 1)
                        resident_bytes = proc.get("memResidentSize", 0) or 0
                        resident_mb = round(resident_bytes / (1024 * 1024), 1)

                        self.samples.append({
                            "timestamp": ts,
                            "cpu_percent": cpu_val,
                            "memory_mb": mem_mb,
                            "resident_mb": resident_mb,
                        })

                        from metric import MetricSample
                        samples = [
                            MetricSample(key="cpu_usage", timestamp_ns=ts, value=cpu_val),
                            MetricSample(key="footprint", timestamp_ns=ts, value=mem_mb),
                            MetricSample(key="resident_memory", timestamp_ns=ts, value=resident_mb),
                        ]
                        if total_cpu is not None:
                            samples.append(
                                MetricSample(
                                    key="cpu_usage_total",
                                    timestamp_ns=ts,
                                    value=self._normalize_cpu(total_cpu, core_count),
                                )
                            )
                        self._emit(samples)
                        break

    @staticmethod
    def _parse_core_count(row: dict) -> int:
        for key in ("CPUCount", "EnabledCPUs"):
            raw = row.get(key)
            if raw is None:
                continue
            try:
                count = int(raw)
            except (TypeError, ValueError):
                continue
            if count > 0:
                return count
        return 0

    @staticmethod
    def _normalize_cpu(value: float, core_count: int) -> float:
        cores = core_count if core_count > 0 else 1
        normalized = value / cores
        if normalized < 0:
            normalized = 0.0
        return round(normalized, 2)

    @staticmethod
    def _parse_total_cpu(row: dict) -> float | None:
        cpu = row.get("SystemCPUUsage")
        if cpu is None:
            return None
        if not isinstance(cpu, dict):
            cpu = getattr(cpu, "__dict__", None)
            if not isinstance(cpu, dict):
                return None
        raw = cpu.get("CPU_TotalLoad")
        if raw is None:
            try:
                raw = float(cpu.get("CPU_UserLoad", 0) or 0) + float(cpu.get("CPU_SystemLoad", 0) or 0)
            except (TypeError, ValueError):
                return None
        try:
            value = float(raw)
        except (TypeError, ValueError):
            return None
        if value < 0:
            value = 0.0
        return round(value, 2)

    async def _find_pid(self) -> int | None:
        try:
            async with ProcessControl(self._dvt) as pc:
                return await pc.process_identifier_for_bundle_identifier(self._bundle_id)
        except Exception as e:
            log(f"Sysmon 查找 PID 失败 bundle={self._bundle_id}: {e}")
            return None
