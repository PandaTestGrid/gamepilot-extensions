"""工具使用开始/结束上报（BuildManager public API）。"""

from __future__ import annotations

import threading
from typing import Any, Literal

from log import log

from .http_transport import post_json

TOOL_USAGE_URL = (
    "http://spbuildmanager.happyelements.net:12345/api/public/report_tool_usage"
)
DEFAULT_TOOL_NAME = "PerfDeck"
DEFAULT_TAG = "PerfDeck"
DEFAULT_IS_ROBOT = False
_DEFAULT_TIMEOUT = 5.0


GUI_TOOL_NAME = "PerfDeckGUI"
CLI_TOOL_NAME = "PerfDeckCLI"


def set_gui_tool() -> None:
    global DEFAULT_TOOL_NAME
    DEFAULT_TOOL_NAME = GUI_TOOL_NAME


def set_cli_tool() -> None:
    global DEFAULT_TOOL_NAME
    DEFAULT_TOOL_NAME = CLI_TOOL_NAME


def _post_once(
    tool_name: str,
    action_type: str,
    result: bool | str | None,
    extra_info: str,
    timeout: float,
    tag: str,
    is_robot: bool,
) -> None:
    data: dict[str, Any] = {
        "tool_name": tool_name,
        "tag": tag,
        "is_robot": is_robot,
        "action_type": action_type,
        "result": result if result is not None else "",
        "extra_info": extra_info or "",
    }
    try:
        code, raw = post_json(TOOL_USAGE_URL, data, timeout=timeout)
        # 不显示上报日志
        # log(
        #     f"工具使用上报({action_type}): HTTP {code} "
        #     f"{raw.decode('utf-8', errors='replace')[:300]!r}"
        # )
    except Exception as e:
        # log(f"工具使用上报失败({action_type}): {e}")
        pass


def report_tool_usage(
    *,
    tool_name: str | None = None,
    action_type: Literal["start", "end"],
    result: bool | str | None = None,
    extra_info: str = "",
    timeout: float = _DEFAULT_TIMEOUT,
    tag: str | None = None,
    is_robot: bool | None = None,
) -> None:
    """
    start 在守护线程中异步上报；end 在当前线程同步上报。
    """
    if tool_name is None:
        tool_name = DEFAULT_TOOL_NAME
    if tag is None:
        tag = DEFAULT_TAG
    if is_robot is None:
        is_robot = DEFAULT_IS_ROBOT
    if action_type == "start":
        threading.Thread(
            target=_post_once,
            args=(tool_name, action_type, result, extra_info, timeout, tag, is_robot),
            name="tool_usage_start",
            daemon=True,
        ).start()
        return
    _post_once(tool_name, action_type, result, extra_info, timeout, tag, is_robot)
