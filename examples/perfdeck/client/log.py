from __future__ import annotations

import atexit
import logging
import logging.handlers
import queue
from datetime import datetime
from pathlib import Path
from typing import Callable, Optional


_logger: Callable[[str], None] = print

_file_queue: queue.Queue[logging.LogRecord] = queue.Queue()
_listener: Optional[logging.handlers.QueueListener] = None
_is_shutting_down: bool = False


class FlushEveryNFileHandler(logging.FileHandler):
    def __init__(self, filename: str, flush_every: int = 100, **kwargs):
        super().__init__(filename, encoding=kwargs.get("encoding", "utf-8"))
        self.flush_every = flush_every
        self._count = 0

    def emit(self, record: logging.LogRecord) -> None:
        try:
            msg = self.format(record)
            stream = self.stream
            stream.write(msg + self.terminator)
            self._count += 1
            if self.flush_every > 0 and (self._count % self.flush_every == 0):
                self.flush()
        except Exception:
            self.handleError(record)


def _start_file_listener() -> None:
    global _listener

    if _is_shutting_down:
        return
    if _listener is not None:
        return

    today = datetime.now().strftime("%Y-%m-%d")
    from paths import default_log_dir

    log_dir = default_log_dir()
    log_dir.mkdir(parents=True, exist_ok=True)
    file_path = log_dir / f"log_{today}.txt"

    file_handler = FlushEveryNFileHandler(str(file_path), flush_every=100, encoding="utf-8")
    file_handler.setFormatter(
        logging.Formatter(
            fmt="%(message)s",
        )
    )

    _listener = logging.handlers.QueueListener(_file_queue, file_handler, respect_handler_level=True)
    _listener.start()

    file_logger = logging.getLogger("perfdeck_file")
    file_logger.setLevel(logging.INFO)
    file_logger.propagate = False

    for h in list(file_logger.handlers):
        file_logger.removeHandler(h)

    file_logger.addHandler(logging.handlers.QueueHandler(_file_queue))


def set_logger(logger: Callable[[str], None]) -> None:
    global _logger
    _logger = logger


def _emit(line: str) -> None:
    ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    full_line = f"[{ts}] {line}"
    
    if _logger is not None:
        try:
            _logger(full_line)
        except Exception:
            pass

    _start_file_listener()
    logging.getLogger("perfdeck_file").info(full_line)


def log(message: str) -> None:
    _emit(message)


def log_detail(case_name: str, device_id: str, message: str) -> None:
    # case name 在 ui 上不需要
    _emit(f"[{device_id}] {message}")


def log_daemon(device_id: str, level: int, message: str) -> None:
    # 暂时不打印日志级别
    # if level == 4:
    #     level_str = "INFO"
    # elif level == 6:
    #     level_str = "ERROR"
    # elif level == 3:
    #     level_str = "DEBUG"
    # else:
    #     level_str = "UNKNOWN"
    _emit(f"[{device_id}] {message}")


def _stop_listener() -> None:
    global _listener, _is_shutting_down
    _is_shutting_down = True
    if _listener is not None:
        try:
            _listener.stop()
        except Exception:
            pass
        _listener = None


atexit.register(_stop_listener)