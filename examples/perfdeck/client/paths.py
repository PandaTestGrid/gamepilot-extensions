from __future__ import annotations

import os
import platform
import sys
from pathlib import Path

# 项目根目录（本文件所在目录即为项目根）
_PROJECT_ROOT: Path | None = None

_HOST_PLATFORM_TAGS = {
    "windows": "windows",
    "linux": "linux",
    "darwin": "darwin",
}


def project_root() -> Path:
    global _PROJECT_ROOT
    if _PROJECT_ROOT is None:
        if getattr(sys, "frozen", False) and hasattr(sys, "_MEIPASS"):
            _PROJECT_ROOT = Path(sys._MEIPASS)
        else:
            _PROJECT_ROOT = Path(__file__).resolve().parent
    return _PROJECT_ROOT


def host_platform_tag() -> str:
    """当前宿主 OS 标签：windows / linux / darwin。

    用 ``platform.system()`` 做白名单映射；Cygwin / BSD / 其它系统直接报错，
    避免把未知平台默认为 linux。
    """
    system = platform.system().strip().lower()
    tag = _HOST_PLATFORM_TAGS.get(system)
    if tag is None:
        raise RuntimeError(
            f"unsupported host OS {platform.system()!r} "
            f"(sys.platform={sys.platform!r}); "
            "HappyClient only supports Windows, Linux, and macOS"
        )
    return tag


def deps_dir() -> Path:
    return project_root() / "deps"


def libs_dir() -> Path:
    return project_root() / "libs"


def _frozen_bundle_dir() -> Path:
    """打包后的「程序所在目录」：.app 的上一级，或 exe 所在目录。

    注意：不能用 ``Path.cwd()``。Finder 打开 .app 时 cwd 经常是 ``/``。
    """
    exe = Path(sys.executable).resolve()
    if sys.platform == "darwin":
        for parent in exe.parents:
            if parent.suffix == ".app":
                return parent.parent
    return exe.parent


def user_writable_root() -> Path:
    """源码运行用 cwd；打包后优先写到程序同级目录（和 Windows exe 一样）。"""
    if getattr(sys, "frozen", False):
        beside = _frozen_bundle_dir()
        try:
            if beside.is_dir() and os.access(beside, os.W_OK):
                return beside
        except OSError:
            pass
        if sys.platform == "darwin":
            return Path.home() / "Library" / "Application Support" / "PerfDeck"
        if os.name == "nt":
            return Path(os.environ.get("APPDATA") or str(Path.home())) / "PerfDeck"
        return Path.home() / ".local" / "share" / "PerfDeck"
    return Path.cwd()


def default_log_dir() -> Path:
    return user_writable_root() / "log"


def default_database_dir() -> Path:
    return user_writable_root() / "cache" / "database"


def default_screenshot_cache_dir() -> Path:
    return user_writable_root() / "cache" / "screenshot"


def setup_libs_path() -> None:
    libs = libs_dir()
    if libs.is_dir() and str(libs) not in sys.path:
        sys.path.insert(0, str(libs))
    # pure-python-adb 仓库：包在 libs/pure-python-adb/ppadb/，需把仓库根加入 path
    pure_python_adb = libs / "pure-python-adb"
    if pure_python_adb.is_dir() and str(pure_python_adb) not in sys.path:
        sys.path.insert(0, str(pure_python_adb))
