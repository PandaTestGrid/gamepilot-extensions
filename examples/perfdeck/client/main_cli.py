"""命令行入口：仅加载 CLI 依赖，打包 packaging/cli/PerfDeckCLI.spec 时使用本文件。"""

from __future__ import annotations

import sys

from entry import init_entry_runtime


def main(argv: list[str] | None = None) -> int:
    from reporting.tool_usage_reporter import set_cli_tool
    set_cli_tool()
    init_entry_runtime()
    from cli.launch import main as cli_main

    return cli_main(list(sys.argv[1:] if argv is None else argv))


if __name__ == "__main__":
    sys.exit(main())
