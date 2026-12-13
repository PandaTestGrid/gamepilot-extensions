from __future__ import annotations

import socket
import struct
from typing import Callable

from protobuf import PerfDeckMessage_pb2 as perfdeck_pb2

MSG_START_TEST_REQ = 1
MSG_START_TEST_RSP = 2
MSG_STOP_TEST_REQ = 3
MSG_STOP_TEST_RSP = 4
MSG_PERFORMANCE = 5
MSG_GET_GPU_COUNTER_INFO_REQ = 8
MSG_GET_GPU_COUNTER_INFO_RSP = 9
MSG_ENABLE_METRIC_REQ = 10
MSG_ENABLE_GPU_METRIC_REQ = 12
MSG_DAEMON_LOG_NTF = 13
MSG_VERSION_CHECK_REQ = 14
MSG_VERSION_CHECK_RSP = 15
MSG_SET_SCREENSHOT_INTERVAL_REQ = 16
MSG_SET_POWER_INTERVAL_REQ = 17


def send_packet(sock: socket.socket, msg_type: int, body: bytes) -> None:
    header = struct.pack(">BI", msg_type, len(body))
    sock.sendall(header + body)


def read_n(sock: socket.socket, n: int) -> bytes | None:
    data = bytearray()
    while len(data) < n:
        try:
            chunk = sock.recv(n - len(data))
        except OSError:
            return None
        if not chunk:
            return None
        data.extend(chunk)
    return bytes(data)


def read_frame(sock: socket.socket) -> tuple[int, bytes] | None:
    header = read_n(sock, 5)
    if header is None:
        return None
    msg_type, length = struct.unpack(">BI", header)
    body = read_n(sock, length)
    if body is None:
        return None
    return msg_type, body


def recv_until_expected(
    sock: socket.socket,
    expected_type: int,
    on_daemon_log_ntf: Callable[[bytes], None] | None = None,
) -> bytes | None:
    while True:
        frame = read_frame(sock)
        if frame is None:
            return None
        msg_type, body = frame
        if msg_type == expected_type:
            return body
        if msg_type == MSG_DAEMON_LOG_NTF and on_daemon_log_ntf is not None:
            ntf = perfdeck_pb2.DaemonLogNtf()
            ntf.ParseFromString(body)
            on_daemon_log_ntf(ntf.level, ntf.text)
