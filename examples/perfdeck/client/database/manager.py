from __future__ import annotations

import shutil
import threading
import time
import uuid
from pathlib import Path
from typing import Any

from paths import default_database_dir
from session import sanitize_session_id

from .models import (
    DatabaseScreenshotMappingRecord,
    DatabaseSessionMeta,
    DatabaseSessionStatus,
)
from .paths import resolve_session_db_path
from .store import DatabaseStore


class DatabaseManager:
    """会话 SQLite 管理单例（未接入主流程）。"""

    _instance: DatabaseManager | None = None
    _instance_lock = threading.Lock()

    def __init__(self) -> None:
        self._database_dir = default_database_dir()
        self._database_dir.mkdir(parents=True, exist_ok=True)
        self._open_session_databases: dict[str, DatabaseStore] = {}
        self._lock = threading.Lock()

    @classmethod
    def get_instance(cls) -> DatabaseManager:
        with cls._instance_lock:
            if cls._instance is None:
                cls._instance = cls()
            return cls._instance

    @staticmethod
    def _new_session_id() -> str:
        return f"sess_{time.strftime('%Y%m%d_%H%M%S')}_{uuid.uuid4().hex[:8]}"

    def _device_dir(self, device_id: str) -> Path:
        return self._database_dir / str(device_id)

    def _session_db_path(self, device_id: str, session_id: str) -> Path:
        return resolve_session_db_path(self._database_dir, device_id, session_id)

    def start_new_session(
        self,
        *,
        device_id: str,
        case_name: str,
        package_name: str,
        platform: str,
        test_mode: str,
        session_id: str | None = None,
    ) -> str:
        """开始新会话：删除该设备目录下旧库并重建。"""
        raw = str(session_id or self._new_session_id()).strip()
        if not raw:
            raise ValueError("session_id 不能为空")
        sid = sanitize_session_id(raw)
        with self._lock:
            old = self._open_session_databases.pop(device_id, None)
            if old is not None:
                old.close()
            device_dir = self._device_dir(device_id)
            if device_dir.exists():
                shutil.rmtree(device_dir, ignore_errors=True)
            store = DatabaseStore(self._session_db_path(device_id, sid))
            store.init_session(
                DatabaseSessionMeta(
                    session_id=sid,
                    device_id=device_id,
                    case_name=case_name,
                    package_name=package_name,
                    platform=platform,
                    test_mode=test_mode,
                    started_at_ns=time.time_ns(),
                    status=DatabaseSessionStatus.RUNNING,
                )
            )
            self._open_session_databases[device_id] = store
        return sid

    def append_screenshot_mapping(
        self, *, device_id: str, ts_ns: int, file_path: str
    ) -> None:
        with self._lock:
            store = self._open_session_databases.get(device_id)
        if store is None:
            raise RuntimeError(f"设备 {device_id} 尚未 start_new_session")
        store.append_screenshot_mapping(
            DatabaseScreenshotMappingRecord(ts_ns=int(ts_ns), file_path=file_path)
        )

    def append_samples(
        self, *, device_id: str, samples: list[tuple[str, int, float | None, str | None]]
    ) -> int:
        """统一的 MetricSample 持久化接口，两平台共用。"""
        with self._lock:
            store = self._open_session_databases.get(device_id)
        if store is None:
            raise RuntimeError(f"设备 {device_id} 尚未 start_new_session")
        return store.append_samples(samples)

    def finish_session(self, *, device_id: str) -> None:
        with self._lock:
            store = self._open_session_databases.pop(device_id, None)
        if store is None:
            return
        try:
            store.mark_finished()
        finally:
            store.close()

    def close(self) -> None:
        with self._lock:
            stores = list(self._open_session_databases.values())
            self._open_session_databases.clear()
        for s in stores:
            s.close()

    def cli_startup_noop(self) -> None:
        return

    def find_first_crash_session_id(self) -> str | None:
        if not self._database_dir.exists():
            return None
        with self._lock:
            busy_paths = {
                store.db_path.resolve()
                for store in self._open_session_databases.values()
            }
        pending = (
            DatabaseSessionStatus.RUNNING,
            DatabaseSessionStatus.CRASHED,
        )
        for db_path in sorted(self._database_dir.glob("*/*.db")):
            try:
                key = db_path.resolve()
            except OSError:
                key = db_path
            if key in busy_paths:
                continue
            store = DatabaseStore(db_path)
            try:
                snap = store.load_session_snapshot()
                if snap is None:
                    continue
                if snap.status in pending:
                    return snap.session_id
            finally:
                store.close()
        return None
