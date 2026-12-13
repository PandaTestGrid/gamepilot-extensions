"""会话控制通道：采集进程监听 --stop。

HappyClient 本身不提权；采集与 --stop 须同用户、同完整性。
协议：{"cmd":"stop","session_id":...} + 固定 authkey。

传输：
- 有 socket.AF_UNIX 时（Linux / macOS）用 Unix domain socket
- 否则（当前 Windows 官方/Anaconda Python 未编译 AF_UNIX）用 127.0.0.1 TCP
不使用 Named Pipe / WinDLL / SDDL。
"""
from __future__ import annotations

import hashlib
import os
import queue
import socket
import tempfile
import threading
from multiprocessing.connection import Client, Listener
from pathlib import Path
from typing import Callable

from session import sanitize_session_id

_SESSION_AUTHKEY = b"PerfDeck.NamedPipe.v1"
_USE_UNIX = hasattr(socket, "AF_UNIX")


def _runtime_dir() -> Path:
    xdg = os.environ.get("XDG_RUNTIME_DIR", "").strip()
    if xdg:
        path = Path(xdg)
        if path.is_dir():
            return path
    return Path(tempfile.gettempdir())


def _sid_digest(session_id: str) -> str:
    sid = sanitize_session_id(session_id)
    return hashlib.sha256(sid.encode("utf-8")).hexdigest()[:16]


def socket_path(session_id: str) -> str:
    """Unix socket 路径；Windows TCP 模式下是 .addr 旁路文件路径。"""
    digest = _sid_digest(session_id)
    suffix = ".sock" if _USE_UNIX else ".addr"
    return str(_runtime_dir() / f"PerfDeck.{digest}{suffix}")


def _unlink(path: str | Path) -> None:
    try:
        Path(path).unlink(missing_ok=True)
    except OSError:
        pass


def _read_tcp_address(addr_file: Path) -> tuple[str, int] | None:
    try:
        text = addr_file.read_text(encoding="utf-8").strip()
        host, port_s = text.rsplit(":", 1)
        return host, int(port_s)
    except (OSError, ValueError):
        return None


def _connect(session_id: str):
    path = Path(socket_path(session_id))
    if _USE_UNIX:
        return Client(str(path), family="AF_UNIX", authkey=_SESSION_AUTHKEY)
    parsed = _read_tcp_address(path)
    if parsed is None:
        raise FileNotFoundError(str(path))
    return Client(parsed, family="AF_INET", authkey=_SESSION_AUTHKEY)


class SessionControl:
    """Control channel: one endpoint per session_id."""

    def __init__(self, session_id: str, on_stop: Callable[[], None]) -> None:
        self.session_id = sanitize_session_id(session_id)
        self._on_stop = on_stop
        self._thread: threading.Thread | None = None
        self._sidecar = socket_path(self.session_id)
        self._bind_address: str | tuple[str, int] = (
            self._sidecar if _USE_UNIX else ("127.0.0.1", 0)
        )
        self._family = "AF_UNIX" if _USE_UNIX else "AF_INET"
        self._listener: Listener | None = None

    @property
    def control_address(self) -> str:
        if isinstance(self._bind_address, tuple):
            return f"{self._bind_address[0]}:{self._bind_address[1]}"
        return str(self._bind_address)

    @property
    def pipe_address(self) -> str:
        return self.control_address

    def start(self) -> None:
        if self._thread is not None and self._thread.is_alive():
            return
        sidecar = Path(self._sidecar)
        if sidecar.exists():
            try:
                _connect(self.session_id).close()
            except Exception:
                _unlink(sidecar)
            else:
                raise RuntimeError(f"session_id case is already running: {self.session_id}")
        try:
            self._listener = Listener(
                address=self._bind_address,
                family=self._family,
                authkey=_SESSION_AUTHKEY,
            )
        except OSError as e:
            raise RuntimeError(f"session_id case is already running: {self.session_id}") from e
        self._bind_address = self._listener.address
        if not _USE_UNIX:
            host, port = self._listener.address
            sidecar.write_text(f"{host}:{port}\n", encoding="utf-8")
        t = threading.Thread(target=self._serve, daemon=True, name=f"session-{self.session_id}")
        t.start()
        self._thread = t

    def close(self) -> None:
        listener = self._listener
        self._listener = None
        if listener is None:
            _unlink(self._sidecar)
            return
        try:
            _connect(self.session_id).close()
        except Exception:
            pass
        try:
            listener.close()
        except Exception:
            pass
        _unlink(self._sidecar)

    def _serve(self) -> None:
        listener = self._listener
        if listener is None:
            return
        try:
            while self._listener is not None:
                try:
                    conn = listener.accept()
                except Exception:
                    break
                with conn:
                    if self._listener is None:
                        break
                    try:
                        if not conn.poll(5.0):
                            continue
                        msg = conn.recv()
                    except Exception:
                        continue
                    if not isinstance(msg, dict):
                        try:
                            conn.send({"ok": False, "error": "invalid message"})
                        except Exception:
                            pass
                        continue
                    cmd = str(msg.get("cmd", "")).strip().lower()
                    raw_sid = str(msg.get("session_id", "")).strip()
                    try:
                        sid = sanitize_session_id(raw_sid) if raw_sid else ""
                    except ValueError:
                        sid = ""
                    if cmd == "stop" and sid == self.session_id:
                        try:
                            self._on_stop()
                            conn.send({"ok": True})
                        except Exception:
                            pass
                        return
                    try:
                        conn.send({"ok": False, "error": "unknown command or session_id mismatch"})
                    except Exception:
                        pass
        finally:
            try:
                listener.close()
            except Exception:
                pass
            if self._listener is listener:
                self._listener = None
            _unlink(self._sidecar)

    @classmethod
    def send_stop(
        cls,
        session_id: str,
        timeout_s: float = 5.0,
        attempts: int = 3,
    ) -> tuple[bool, str]:
        last_error = "send stop failed"
        for attempt in range(1, max(1, attempts) + 1):
            ok, msg = cls._send_stop_once(
                session_id,
                timeout_s=timeout_s,
                attempt=attempt,
            )
            if ok:
                return True, msg
            last_error = msg
            if msg.startswith("connect pipe failed:"):
                break
        return False, last_error

    @classmethod
    def _send_stop_once(
        cls,
        session_id: str,
        timeout_s: float,
        attempt: int,
    ) -> tuple[bool, str]:
        result_queue: queue.Queue[tuple[bool, str]] = queue.Queue(maxsize=1)

        def worker() -> None:
            try:
                result = cls._send_stop_blocking(session_id, timeout_s=timeout_s)
            except Exception as e:
                result = False, f"send stop failed: {e}"
            try:
                result_queue.put_nowait(result)
            except Exception:
                pass

        thread = threading.Thread(
            target=worker,
            daemon=True,
            name=f"happy-perf-stop-{attempt}",
        )
        thread.start()
        thread.join(timeout_s)
        if thread.is_alive():
            return False, f"send stop timeout on attempt {attempt}"
        try:
            return result_queue.get_nowait()
        except queue.Empty:
            return False, f"send stop failed on attempt {attempt}"

    @classmethod
    def _send_stop_blocking(cls, session_id: str, timeout_s: float = 5.0) -> tuple[bool, str]:
        sid = sanitize_session_id(session_id)
        try:
            conn = _connect(sid)
        except Exception as e:
            return False, f"connect pipe failed: {e}"
        with conn:
            try:
                conn.send({"cmd": "stop", "session_id": sid})
                if not conn.poll(timeout_s):
                    return False, "wait stop ack timeout"
                resp = conn.recv()
            except Exception as e:
                return False, f"send stop failed: {e}"
        if isinstance(resp, dict) and bool(resp.get("ok")):
            return True, "ok"
        return False, str(resp)
