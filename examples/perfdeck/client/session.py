"""CLI / GUI 共用的 session_id 生成与规范化。"""

from __future__ import annotations

import re
import uuid
from typing import Any, MutableMapping


def sanitize_session_id(raw: str) -> str:
    sid = str(raw or "").strip()
    if not sid:
        raise ValueError("session_id 不能为空")
    sid = re.sub(r"[^0-9A-Za-z._-]", "_", sid)
    return sid[:120]


def ensure_session_id_in_config_dict(
    config_dict: MutableMapping[str, Any],
    preferred: str | None = None,
) -> str:
    """写入 config_dict[\"session_id\"]，规则与 launch._ensure_session_id 一致。"""
    existing = str(config_dict.get("session_id", "") or "").strip()
    sid = str(preferred or existing or uuid.uuid4().hex).strip()
    sid = sanitize_session_id(sid)
    config_dict["session_id"] = sid
    return sid
