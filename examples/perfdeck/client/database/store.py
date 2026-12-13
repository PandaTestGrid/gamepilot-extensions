from __future__ import annotations

import sqlite3
import time
from collections.abc import Iterator
from contextlib import contextmanager
from pathlib import Path
from typing import Any, Iterable

from .models import (
    DatabaseScreenshotMappingRecord,
    DatabaseSessionMeta,
    DatabaseSessionSnapshot,
    DatabaseSessionStatus,
)
from paths import default_database_dir

from .paths import resolve_session_db_path
from . import schema


class DatabaseStore:
    """每会话一个 SQLite 文件的轻量持久化（会话库）实现。"""

    def __init__(self, db_path: Path) -> None:
        self.db_path = Path(db_path)
        self.db_path.parent.mkdir(parents=True, exist_ok=True)
        self._conn = sqlite3.connect(str(self.db_path))
        self._conn.row_factory = sqlite3.Row
        self._init_pragmas()
        self._init_schema()

    @classmethod
    def resolve_db_path(
        cls, database_dir: Path | str, device_id: str, session_id: str
    ) -> Path:
        return resolve_session_db_path(database_dir, device_id, session_id)

    @classmethod
    def from_project_root(
        cls, project_root: Path, device_id: str, session_id: str
    ) -> DatabaseStore:
        _ = project_root
        return cls(cls.resolve_db_path(default_database_dir(), device_id, session_id))

    def close(self) -> None:
        self._conn.close()

    def _init_pragmas(self) -> None:
        self._conn.execute("PRAGMA journal_mode=WAL;")
        self._conn.execute("PRAGMA synchronous=NORMAL;")
        self._conn.execute("PRAGMA foreign_keys=ON;")

    def _init_schema(self) -> None:
        self._conn.execute("BEGIN IMMEDIATE")
        try:
            self._conn.executescript(schema.DATABASE_SESSION_DDL)
            self._conn.commit()
        except BaseException:
            self._conn.rollback()
            raise

    @contextmanager
    def _main_write_transaction(self) -> Iterator[None]:
        self._conn.execute("BEGIN IMMEDIATE")
        try:
            yield
            self._conn.commit()
        except BaseException:
            self._conn.rollback()
            raise

    @contextmanager
    def _write_connection(self):
        conn = sqlite3.connect(str(self.db_path), timeout=30.0)
        try:
            conn.execute("PRAGMA synchronous=NORMAL;")
            conn.execute("BEGIN IMMEDIATE")
            yield conn
            conn.commit()
        except BaseException:
            conn.rollback()
            raise
        finally:
            conn.close()

    def init_session(self, meta: DatabaseSessionMeta) -> None:
        with self._main_write_transaction():
            self._conn.execute(
                """
                INSERT OR REPLACE INTO session_meta(
                    session_id, device_id, case_name, package_name,
                    platform, test_mode, started_at_ns, ended_at_ns, status
                ) VALUES(?, ?, ?, ?, ?, ?, ?, NULL, ?)
                """,
                (
                    meta.session_id,
                    meta.device_id,
                    meta.case_name,
                    meta.package_name,
                    meta.platform,
                    meta.test_mode,
                    int(meta.started_at_ns),
                    meta.status.value,
                ),
            )

    def append_samples(self, samples: Iterable[tuple[str, int, float | None, str | None]]) -> int:
        """批量写入 MetricSample 数据。每条为 (key, ts_ns, value, extra_json)。"""
        rows = [(k, int(ts), v, e) for k, ts, v, e in samples]
        if not rows:
            return 0
        with self._write_connection() as conn:
            conn.executemany(
                "INSERT INTO samples(key, ts_ns, value, extra) VALUES(?, ?, ?, ?)",
                rows,
            )
        return len(rows)

    def load_samples(self) -> list[tuple[str, int, float | None, str | None]]:
        """读取全部 samples，返回 (key, ts_ns, value, extra_json) 列表。"""
        rows = self._conn.execute(
            "SELECT key, ts_ns, value, extra FROM samples ORDER BY id ASC"
        ).fetchall()
        return [
            (str(r["key"]), int(r["ts_ns"]), r["value"], r["extra"])
            for r in rows
        ]

    def append_screenshot_mapping(self, rec: DatabaseScreenshotMappingRecord) -> None:
        with self._write_connection() as conn:
            conn.execute(
                "INSERT INTO screenshot_map(ts_ns, file_path) VALUES(?, ?)",
                (int(rec.ts_ns), rec.file_path),
            )

    def load_screenshot_mappings(self) -> dict[int, str]:
        rows = self._conn.execute(
            "SELECT ts_ns, file_path FROM screenshot_map ORDER BY id ASC"
        ).fetchall()
        out: dict[int, str] = {}
        for r in rows:
            out[int(r["ts_ns"])] = str(r["file_path"])
        return out

    def mark_finished(self) -> None:
        self._set_status(DatabaseSessionStatus.FINISHED)

    def mark_crashed(self) -> None:
        self._set_status(DatabaseSessionStatus.CRASHED)

    def mark_recovered(self) -> None:
        self._set_status(DatabaseSessionStatus.RECOVERED)

    def _set_status(self, status: DatabaseSessionStatus) -> None:
        with self._main_write_transaction():
            self._conn.execute(
                """
                UPDATE session_meta
                SET status = ?, ended_at_ns = ?
                WHERE session_id = (SELECT session_id FROM session_meta LIMIT 1)
                """,
                (status.value, time.time_ns()),
            )

    def get_status(self) -> DatabaseSessionStatus | None:
        row = self._conn.execute(
            "SELECT status FROM session_meta LIMIT 1"
        ).fetchone()
        if row is None:
            return None
        return DatabaseSessionStatus(str(row["status"]))

    def load_session_snapshot(self) -> DatabaseSessionSnapshot | None:
        row = self._conn.execute(
            """
            SELECT
                session_id,
                device_id,
                case_name,
                package_name,
                platform,
                test_mode,
                started_at_ns,
                ended_at_ns,
                status
            FROM session_meta
            LIMIT 1
            """
        ).fetchone()
        if row is None:
            return None
        sample_count = int(
            self._conn.execute("SELECT COUNT(1) FROM samples").fetchone()[0]
        )
        screenshot_count = int(
            self._conn.execute("SELECT COUNT(1) FROM screenshot_map").fetchone()[0]
        )
        ended_at = row["ended_at_ns"]
        return DatabaseSessionSnapshot(
            session_id=str(row["session_id"]),
            device_id=str(row["device_id"]),
            case_name=str(row["case_name"]),
            package_name=str(row["package_name"]),
            platform=str(row["platform"]),
            test_mode=str(row["test_mode"]),
            started_at_ns=int(row["started_at_ns"]),
            ended_at_ns=int(ended_at) if ended_at is not None else None,
            status=DatabaseSessionStatus(str(row["status"])),
            sample_count=sample_count,
            screenshot_count=screenshot_count,
        )
