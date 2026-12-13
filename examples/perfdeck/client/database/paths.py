"""会话库文件路径：在 ``database_dir`` 下按设备子目录 + session 文件名。"""

from __future__ import annotations

from pathlib import Path

from session import sanitize_session_id


def resolve_session_db_path(
    database_dir: Path | str, device_id: str, session_id: str
) -> Path:
    """``<database_dir>/<device_id>/{sanitize(session_id)}.db``。"""
    safe = sanitize_session_id(str(session_id).strip())
    return Path(database_dir) / str(device_id) / f"{safe}.db"


def find_session_db_path(database_dir: Path | str, session_id: str) -> Path:
    """在 ``database_dir`` 下按文件名全局搜索（不要求 device_id）。"""
    base = Path(database_dir)
    safe = sanitize_session_id(str(session_id).strip())
    name = f"{safe}.db"
    if not base.is_dir():
        raise FileNotFoundError(f"会话库根目录不存在: {base}")

    matches = [p for p in base.rglob(name) if p.is_file() and p.name == name]
    if not matches:
        raise FileNotFoundError(f"未找到 session 对应库文件: {name}（已搜索 {base}）")
    if len(matches) > 1:
        listed = ", ".join(str(m) for m in matches)
        raise RuntimeError(f"session_id 对应多个库文件（应全局唯一）: {listed}")
    return matches[0]
