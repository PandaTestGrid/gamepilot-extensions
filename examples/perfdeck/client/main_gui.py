"""图形界面入口：加载 Qt 等 GUI 依赖，打包 packaging/gui/PerfDeck.spec 时使用本文件。"""

from __future__ import annotations

import traceback

from entry import init_entry_runtime


def _write_crash_log() -> None:
    try:
        from paths import default_log_dir

        log_dir = default_log_dir()
        log_dir.mkdir(parents=True, exist_ok=True)
        (log_dir / "crash.log").write_text(traceback.format_exc(), encoding="utf-8")
    except Exception:
        pass


def main() -> None:
    try:
        from reporting.tool_usage_reporter import set_gui_tool
        set_gui_tool()
        init_entry_runtime()
        from gui.launch import main as gui_main

        gui_main()
    except Exception:
        _write_crash_log()
        raise


if __name__ == "__main__":
    main()
