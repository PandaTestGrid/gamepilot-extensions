from __future__ import annotations

import socket
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Optional
import sys

from . import AndroidAdapter

_root = Path(__file__).resolve().parent.parent.parent
if _root.name == "HappyClient" and str(_root) not in sys.path:
    sys.path.insert(0, str(_root))
from protocol_util import (
    MSG_DAEMON_LOG_NTF,
    MSG_ENABLE_GPU_METRIC_REQ,
    MSG_ENABLE_METRIC_REQ,
    MSG_GET_GPU_COUNTER_INFO_REQ,
    MSG_GET_GPU_COUNTER_INFO_RSP,
    MSG_PERFORMANCE,
    MSG_START_TEST_REQ,
    MSG_START_TEST_RSP,
    MSG_STOP_TEST_REQ,
    MSG_STOP_TEST_RSP,
    MSG_SET_POWER_INTERVAL_REQ,
    MSG_SET_SCREENSHOT_INTERVAL_REQ,
    recv_until_expected,
    send_packet,
    read_frame,
)
from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2
from log import log_detail, log_daemon, log
from notification import StatusLevel, notify

_SCREENSHOT_WORKER_POOL = ThreadPoolExecutor(
    max_workers=1,
    thread_name_prefix="ShotPayloadSingle",
)


def _process_screenshot_payload(adapter: AndroidAdapter, perf_wire: bytes) -> None:
    """在独立线程中反序列化整帧原始字节、解码并写 PNG。"""
    try:
        _process_screenshot_payload_inner(adapter, perf_wire)
    except Exception as e:
        log(f"截图处理异常: {type(e).__name__}: {e}")


def _process_screenshot_payload_inner(adapter: AndroidAdapter, perf_wire: bytes) -> None:
    import time as time_module

    perf = perfdeck_pb2.Performance()
    perf.ParseFromString(perf_wire)
    if not perf.HasField("screenshot"):
        return
    from screenshot import save_performance_screenshot_png

    ts = int(perf.timestamp)
    if ts <= 0:
        ts = int(time_module.time_ns())
    out_dir = adapter.screenshot_output_dir()
    try:
        out_dir.mkdir(parents=True, exist_ok=True)
    except OSError:
        pass
    output_path = out_dir / f"{ts}.png"
    try:
        saved = save_performance_screenshot_png(perf, output_path)
    except Exception as e:
        log(f"截图保存失败: {e}")
        notify(StatusLevel.ERROR, f"截图保存失败: {e}")
        return
    if saved is None:
        log("截图保存跳过: 解码失败")
        notify(StatusLevel.ERROR, "截图解码失败")
        return
    adapter.record_screenshot(ts, str(saved))


class AndroidTest:

    def __init__(self, adapter: AndroidAdapter):
        self._adapter = adapter
        self._sock: Optional[socket.socket] = None
        self._recv_thread: Optional[threading.Thread] = None
        self._send_lock = threading.Lock()
        self._running = False
        # Cache GPU group/metric metadata from GpuGroupInfo.
        self._gpu_group_info: dict[int, tuple[str, str]] = {}
        self._gpu_metric_info: dict[tuple[int, int], tuple[str, str]] = {}

    def _log(self, message: str) -> None:
        case_name = self._adapter._config.get("case_name")
        device_id = self._adapter._device_id
        log_detail(case_name, device_id, message)

    def _log_daemon(self, level: int, message: str) -> None:
        log_daemon(self._adapter._device_id, level, message)

    def connect_socket(self) -> None:
        if self._sock is not None:
            try:
                self._sock.close()
            except Exception:
                pass
            self._sock = None

        if self._try_connect():
            return
        if self._adapter._daemon_ready:
            if self._adapter.refresh_daemon_forward(recreate=True) and self._try_connect():
                return
            notify(StatusLevel.ERROR, "检查设备是否正常连接")

    def _try_connect(self) -> bool:
        host = "127.0.0.1"
        port = int(self._adapter._host_forward_port or 0)
        if port <= 0:
            self._log("连接 daemon 跳过: 端口尚未映射")
            return False
        try:
            connection = socket.create_connection((host, port), timeout=5.0)
        except OSError as e:
            self._log(f"连接 daemon 失败: {e} (127.0.0.1:{port})")
            return False
        connection.settimeout(None)
        self._sock = connection
        return True

    def _send_request(self, msg_type: int, body: bytes) -> bool:
        with self._send_lock:
            if self._sock is None:
                self.connect_socket()
                if self._sock is None:
                    return False
            try:
                send_packet(self._sock, msg_type, body)
                return True
            except OSError as e:
                self._log(f"发送失败，尝试重连: {e}")
                self.disconnect_from_daemon()
                self.connect_socket()
                if self._sock is None:
                    return False
                try:
                    send_packet(self._sock, msg_type, body)
                    return True
                except OSError as e2:
                    self._log(f"重连后发送仍失败: {e2}")
                    self.disconnect_from_daemon()
                    return False

    def send_enable_metric(self, enable: bool, metric_type: int) -> None:
        req = perfdeck_pb2.EnableMetric()
        req.enable = enable
        req.metricType = metric_type
        self._send_request(MSG_ENABLE_METRIC_REQ, req.SerializeToString())

    def send_enable_gpu_metric(
        self, enable: bool, group_id: int, metric_id: int
    ) -> None:
        req = perfdeck_pb2.EnableGpuMetric()
        req.enable = enable
        req.groupId = group_id
        req.metricId = metric_id
        self._send_request(MSG_ENABLE_GPU_METRIC_REQ, req.SerializeToString())

    def send_set_screenshot_interval_req(self, interval: int) -> None:
        req = perfdeck_pb2.SetScreenshotInterval()
        req.interval = interval
        self._send_request(MSG_SET_SCREENSHOT_INTERVAL_REQ, req.SerializeToString())

    def send_set_power_interval_req(self, interval_ms: int) -> None:
        ms = int(interval_ms)
        if ms < 100:
            ms = 100
        elif ms > 10000:
            ms = 10000
        req = perfdeck_pb2.SetPowerInterval()
        req.intervalMs = ms
        self._send_request(MSG_SET_POWER_INTERVAL_REQ, req.SerializeToString())

    def _on_daemon_log_ntf(self, body: bytes) -> None:
        ntf = perfdeck_pb2.DaemonLogNtf()
        ntf.ParseFromString(body)
        self._log_daemon(ntf.level, ntf.text)

    def get_gpu_counter_metrics(self):
        req = perfdeck_pb2.GetGpuCounterInfoReq()
        if not self._send_request(MSG_GET_GPU_COUNTER_INFO_REQ, req.SerializeToString()):
            return []

        response = recv_until_expected(
            self._sock,
            MSG_GET_GPU_COUNTER_INFO_RSP,
            lambda level, text: self._log_daemon(level, text),
        )
        if response is None:
            return []
        rsp = perfdeck_pb2.GetGpuCounterInfoRsp()
        rsp.ParseFromString(response)
        return rsp.groupInfos

    def start(self) -> None:
        if self._running:
            return

        if self._sock is None:
            self.connect_socket()
            if self._sock is None:
                raise RuntimeError("连接 daemon 失败")

        self._running = True
        if self._recv_thread is None or not self._recv_thread.is_alive():
            self._recv_thread = threading.Thread(
                target=self._recv_loop, name="AndroidTestRecv", daemon=True
            )
            self._recv_thread.start()

        req = perfdeck_pb2.StartTestReq()
        pkg = self._adapter.get_test_package_name()
        if pkg:
            appInfo = perfdeck_pb2.AppInfo()
            appInfo.packageName = pkg
            req.appInfo.CopyFrom(appInfo)

        if not self._send_request(MSG_START_TEST_REQ, req.SerializeToString()):
            self._running = False
            self.disconnect_from_daemon()
            raise RuntimeError("发送 StartTestReq 失败")
        self._log("发送 StartTestReq 成功")

    def end(self) -> None:
        if not self._sock:
            return

        try:
            req = perfdeck_pb2.StopTestReq()
            send_packet(self._sock, MSG_STOP_TEST_REQ, req.SerializeToString())
        except Exception as e:
            msg = f"发送 StopTestReq 失败: {e}"
            log_detail(
                self._adapter._case_name,
                self._adapter._device_id,
                msg,
            )
            raise RuntimeError(msg) from e

        self._running = False

    def _recv_loop(self) -> None:
        assert self._sock is not None
        sock = self._sock

        try:
            while True:
                frame = read_frame(sock)
                if frame is None:
                    break
                msg_type, body = frame

                if msg_type == MSG_START_TEST_RSP:
                    continue
                if msg_type == MSG_DAEMON_LOG_NTF:
                    self._on_daemon_log_ntf(body)
                    continue
                if msg_type == MSG_PERFORMANCE and self._running:
                    self._parse_performance(body)
                if msg_type == MSG_STOP_TEST_RSP:
                    continue
        finally:
            self._running = False
            if self._sock is sock:
                self._sock = None
            self._recv_thread = None

    def disconnect_from_daemon(self) -> None:
        if self._sock is not None:
            self._sock.close()
            self._sock = None

    def _parse_performance(self, body: bytes) -> None:
        perf = perfdeck_pb2.Performance()
        perf.ParseFromString(body)
        if perf.HasField("screenshot"):
            _SCREENSHOT_WORKER_POOL.submit(
                _process_screenshot_payload, self._adapter, body
            )
            return
        samples = self._adapter.parse_to_samples(perf)
        if not samples:
            return
        self._adapter.collect_samples(samples)
        if self._adapter._process_data_callback:
            self._adapter._process_data_callback(samples)
        # if perf.HasField("fpsStat"):
        #     self._log(f"timestamp: {perf.timestamp}")
        #     fps_stat = perf.fpsStat
        #     self._log(f"fps: {fps_stat.fps}, originFps: {fps_stat.originFps}, insertedFps: {fps_stat.insertedFps}")
        #     for frame in fps_stat.frames:
        #         self._log(f"frame: timestamp={frame.timestamp} duration={frame.duration}")
        # if perf.HasField("framePower"):
        #     frame_power = perf.framePower
        #     self._log(f"framePower: {frame_power.framePower}")
        # if perf.HasField("power"):
        #     p = perf.power
        #     self._log(
        #         f"power: V={p.volatage:.3f}V "
        #         f"I={p.current:.6f}A P={p.power:.6f}W"
        #     )
        # if perf.HasField("gpuFrequency"):
        #     gpu_frequency = perf.gpuFrequency
        #     self._log(f"gpuFrequency: {gpu_frequency.gpuFrequency}")
        # if perf.HasField("temperature"):
        #     temperature = perf.temperature
        #     self._log(f"temperature: {temperature.cpuTemp} {temperature.gpuTemp} {temperature.batteryTemp}")
        # if perf.HasField("gpuCounter"):
        #     gpu_counter = perf.gpuCounter
        #     for group in gpu_counter.groupInfos:
        #         self._gpu_group_info[group.id] = (group.name, group.description)
        #         self._log(
        #             f"gpuGroupInfo: id={group.id} name={group.name} "
        #             f"desc={group.description}"
        #         )
        #         for metric_info in group.metricInfos:
        #             key = (group.id, metric_info.id)
        #             self._gpu_metric_info[key] = (
        #                 metric_info.name,
        #                 metric_info.description,
        #             )
        #             self._log(
        #                 f"gpuMetricInfo: groupId={group.id} metricId={metric_info.id} "
        #                 f"name={metric_info.name} desc={metric_info.description}"
        #             )

        #     for metric in gpu_counter.metrics:
        #         group_name, _ = self._gpu_group_info.get(
        #             metric.groupId, (f"group#{metric.groupId}", "")
        #         )
        #         metric_name, _ = self._gpu_metric_info.get(
        #             (metric.groupId, metric.metricId),
        #             (f"metric#{metric.metricId}", ""),
        #         )
        #         self._log(
        #             f"gpuMetric: groupId={metric.groupId}({group_name}) "
        #             f"metricId={metric.metricId}({metric_name}) "
        #             f"valueType={metric.valueType} value={metric.value}"
        #         )
