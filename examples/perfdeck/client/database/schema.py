"""单会话 SQLite 库表结构（DDL）。"""

DATABASE_SESSION_DDL = """
CREATE TABLE IF NOT EXISTS session_meta (
    session_id TEXT PRIMARY KEY,
    device_id TEXT NOT NULL,
    case_name TEXT NOT NULL,
    package_name TEXT NOT NULL,
    platform TEXT NOT NULL,
    test_mode TEXT NOT NULL,
    started_at_ns INTEGER NOT NULL,
    ended_at_ns INTEGER,
    status TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS samples (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    key TEXT NOT NULL,
    ts_ns INTEGER NOT NULL,
    value REAL,
    extra TEXT
);

CREATE TABLE IF NOT EXISTS screenshot_map (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts_ns INTEGER NOT NULL,
    file_path TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_samples_ts ON samples(ts_ns);
CREATE INDEX IF NOT EXISTS idx_samples_key ON samples(key, ts_ns);
CREATE INDEX IF NOT EXISTS idx_shot_ts ON screenshot_map(ts_ns);
"""
