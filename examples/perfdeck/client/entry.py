"""CLI / GUI 共用入口初始化（路径、libs、工具使用上报）。不 import Qt / cli.launch。"""

from __future__ import annotations

import atexit
import os
import sys
import warnings
from pathlib import Path

_initialized = False

# 不打补丁修改 vendored pure-python-adb：其在 3.12+ 会触发 SyntaxWarning；仅打包运行里屏蔽
if getattr(sys, "frozen", False):
    warnings.filterwarnings(
        "ignore",
        message=r"invalid escape sequence",
        category=SyntaxWarning,
    )


def _suppress_ios_threading_errors():
    """
    抑制 iOS 设备相关的线程清理错误
    这些错误不影响程序功能，只是在程序退出时的清理噪音
    """
    original_excepthook = sys.excepthook
    
    def custom_excepthook(exc_type, exc_value, exc_traceback):
        # 检查是否是特定的线程清理错误
        if (exc_type == TypeError and 
            exc_value and 
            "context manager protocol" in str(exc_value) and
            "NoneType" in str(exc_value)):
            # 静默忽略这个iOS相关的线程清理错误
            return
        
        # 其他错误正常处理
        original_excepthook(exc_type, exc_value, exc_traceback)
    
    sys.excepthook = custom_excepthook


def _ensure_project_path() -> Path:
    root = Path(__file__).resolve().parent
    rs = str(root)
    if rs not in sys.path:
        sys.path.insert(0, rs)
    return root





def _tool_usage_reporting_enabled() -> bool:
    v = os.environ.get("HAPPY_PERF_DISABLE_TOOL_USAGE_REPORT", "").strip().lower()
    return v not in ("1", "true", "yes", "on")


def _setup_tool_usage_exit_report() -> None:
    from reporting import report_tool_usage

    state = {"ok": True}
    orig = sys.excepthook

    def _hook(exc_type, exc, tb):
        # SystemExit / KeyboardInterrupt（如 Ctrl+C）视为正常结束，不报 result=False
        if exc_type is not SystemExit and exc_type is not KeyboardInterrupt:
            state["ok"] = False
        orig(exc_type, exc, tb)

    sys.excepthook = _hook

    def _on_exit():
        report_tool_usage(action_type="end", result=state["ok"])

    atexit.register(_on_exit)


def _setup_tool_usage_reporting() -> None:
    from reporting import report_tool_usage

    if _tool_usage_reporting_enabled():
        report_tool_usage(action_type="start")
        _setup_tool_usage_exit_report()


def init_entry_runtime() -> None:
    """路径、vendored libs、工具使用上报；可重复调用，仅首次生效。"""
    global _initialized
    if _initialized:
        return
    _initialized = True
    _ensure_project_path()
    from paths import setup_libs_path

    setup_libs_path()
    _suppress_ios_threading_errors()  # 抑制 iOS 线程清理错误
    _setup_tool_usage_reporting()
