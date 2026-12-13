"""urllib 封装的 HTTP 请求（供上报、上传等复用）。"""

from __future__ import annotations

import json
from typing import Any
from urllib.error import HTTPError, URLError
from urllib.request import Request, urlopen

DEFAULT_USER_AGENT = "PerfDeck-Client/1.0"


def post_bytes(
    url: str,
    body: bytes,
    *,
    headers: dict[str, str] | None = None,
    timeout: float,
    method: str = "POST",
) -> tuple[int, bytes]:
    """
    发送原始 body 的 HTTP 请求。
    返回 (status_code, response_body_prefix_or_full)。
    失败抛出 RuntimeError。
    """
    hdrs = {"User-Agent": DEFAULT_USER_AGENT}
    if headers:
        hdrs.update(headers)
    req = Request(url.strip(), data=body, method=method, headers=hdrs)
    try:
        with urlopen(req, timeout=timeout) as resp:
            code = resp.getcode()
            raw = resp.read()
            return code, raw
    except HTTPError as e:
        err_body = ""
        try:
            err_body = e.read().decode("utf-8", errors="replace")[:500]
        except Exception:
            pass
        raise RuntimeError(f"HTTP {e.code} {e.reason}: {err_body or '(无响应体)'}") from e
    except URLError as e:
        raise RuntimeError(f"网络错误: {e.reason}") from e


def post_json(
    url: str,
    payload: dict[str, Any],
    *,
    timeout: float = 5.0,
) -> tuple[int, bytes]:
    """POST application/json。"""
    body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
    return post_bytes(
        url,
        body,
        headers={"Content-Type": "application/json; charset=utf-8"},
        timeout=timeout,
    )
