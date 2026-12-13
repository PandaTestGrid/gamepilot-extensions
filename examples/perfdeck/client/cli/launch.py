from __future__ import annotations

import argparse
import sys
import traceback
from datetime import datetime
from pathlib import Path
import threading

from config import load_config
from config.schema import TestConfig
from devices import list_connected_devices
from log import log, log_detail
from runner import TestRunner
from cli.pipe_control import SessionControl
from session import ensure_session_id_in_config_dict, sanitize_session_id
from test_spec import (
    DevicePlatform,
    TestMode,
)
from metric import MetricRegistry


def _wants_list_devices(argv: list[str]) -> bool:
    return "--list-devices" in argv or "-l" in argv


def _print_cli_help() -> None:
    log(
        "用法概览:\n"
        "  列举设备（含 -l / --list-devices 时仅此行为，忽略其余参数）:\n"
        "    --list-devices\n"
        "\n"
        "  配置文件模式（命令行中出现 -c / --config 即走此分支；可省略路径，默认 config.json）:\n"
        "    -c [path]\n"
        "\n"
        "  行内参数模式（无 -c/--config 时）:\n"
        "    Android/iOS:\n"
        "      --device <id> --package-name <pkg> [--platform android|ios] [--test-mode usb|wifi]\n"
        "              [--device-ip <ip>]  (iOS --test-mode wifi 时可选，跳过自动探测)\n"
        "              [--case-name 名称] [--metrics METRIC ...] [--output-dir 目录]\n"
        "              [--duration-seconds 秒]\n"
        "    Windows:\n"
        "      --device <id> --pid <pid> --platform windows\n"
        "              [--case-name 名称] [--metrics METRIC ...] [--output-dir 目录]\n"
        "              [--duration-seconds 秒]\n"
        "  不指定 --duration-seconds 时将一直采集，直至进程被中断（如 Ctrl+C）或者通过 --stop <session_id> 结束对应会话。\n"
        "  未指定 --metrics 时，默认选择当前平台与测试模式下可采集的全部指标。\n"
        "  传入当前平台或模式不支持的指标时会忽略该项，其余指标照常采集。\n"
        "  支持 --session-id 指定会话 ID，或 --stop <session_id> 结束对应会话。\n"
        "\n"
        "  历史数据导出,每个设备仅保留上一次测试数据（与采集参数互斥，单独使用）:\n"
        "    --recovery <session_id> [--output-dir 目录]\n"
        "    未指定 --output-dir 时默认为当前目录（.）。\n"
    )


def _cmd_list_devices() -> int:
    devices = list_connected_devices()
    if not devices:
        log("未检测到已连接设备。")
        return 0
    log("已连接设备:")
    for d in devices:
        log(f"  {d}")
    return 0


def _config_path_from_argv(argv: list[str]) -> Path | None:
    """若命令行出现 -c/--config 则进入配置文件模式；路径缺省为当前目录下 config.json。"""
    n = len(argv)
    i = 0
    while i < n:
        a = argv[i]
        if a in ("-c", "--config"):
            if i + 1 < n and not argv[i + 1].startswith("-"):
                return Path(argv[i + 1])
            return Path("config.json")
        if a.startswith("--config="):
            rest = a.split("=", 1)[1].strip()
            return Path(rest or "config.json")
        if a.startswith("-c="):
            rest = a.split("=", 1)[1].strip()
            return Path(rest or "config.json")
        i += 1
    return None


def _recovery_session_id_from_argv(argv: list[str]) -> str | None:
    n = len(argv)
    i = 0
    while i < n:
        a = argv[i]
        if a == "--recovery":
            if i + 1 < n and not argv[i + 1].startswith("-"):
                return str(argv[i + 1]).strip()
            return ""
        if a.startswith("--recovery="):
            return a.split("=", 1)[1].strip()
        i += 1
    return None


def _recovery_output_dir_from_argv(argv: list[str]) -> str:
    """与 ``--recovery`` 联用；未出现 ``--output-dir`` 时默认为当前目录 ``"."``。"""
    n = len(argv)
    i = 0
    while i < n:
        a = argv[i]
        if a == "--output-dir":
            if i + 1 < n and not argv[i + 1].startswith("-"):
                s = str(argv[i + 1]).strip()
                return s or "."
            return "."
        if a.startswith("--output-dir="):
            return str(a.split("=", 1)[1]).strip() or "."
        i += 1
    return "."


def _stop_session_id_from_argv(argv: list[str]) -> str | None:
    n = len(argv)
    i = 0
    while i < n:
        a = argv[i]
        if a == "--stop":
            if i + 1 < n and not argv[i + 1].startswith("-"):
                return str(argv[i + 1]).strip()
            return ""
        if a.startswith("--stop="):
            return a.split("=", 1)[1].strip()
        i += 1
    return None


def _session_id_from_argv(argv: list[str]) -> str | None:
    n = len(argv)
    i = 0
    while i < n:
        a = argv[i]
        if a == "--session-id":
            if i + 1 < n and not argv[i + 1].startswith("-"):
                return str(argv[i + 1]).strip()
            return ""
        if a.startswith("--session-id="):
            return a.split("=", 1)[1].strip()
        i += 1
    return None


def _parse_metrics_arg(chunks: list[str] | None) -> list[str]:
    if not chunks:
        return []
    out: list[str] = []
    for chunk in chunks:
        for part in str(chunk).split(","):
            p = part.strip()
            if p:
                out.append(p)
    return out


def _parse_inline_args(argv: list[str]) -> argparse.Namespace:
    p = argparse.ArgumentParser(description="多平台性能采集（行内参数，无需 --config）")
    p.add_argument("--device", required=True, help="设备 ID（adb devices / 设备列表中的 id）")
    p.add_argument("--package-name", default=None, help="被测应用包名（android/ios 必填）")
    p.add_argument("--pid", type=int, default=None, help="被测进程 PID（windows 必填）")
    p.add_argument(
        "--platform",
        default="android",
        help="平台 android / ios / windows（默认 android）",
    )
    p.add_argument(
        "--test-mode",
        default="usb",
        help="测试模式 usb / wifi（默认 usb）",
    )
    p.add_argument(
        "--device-ip",
        default=None,
        help="iOS WiFi 直连 IP（--test-mode wifi 时可选；不指定则 USB 下自动探测）",
    )
    p.add_argument(
        "--case-name",
        default=None,
        help="案例名；默认 {设备id}_{年月日}_{时分秒}",
    )
    p.add_argument(
        "--metrics",
        action="append",
        default=None,
        metavar="NAME",
        help="指标，可多次指定或用逗号分隔；缺省为当前平台+模式下可采集的全部指标；不支持的项会被忽略",
    )
    p.add_argument(
        "--output-dir",
        default=".",
        help="结果输出目录（默认当前目录）",
    )
    p.add_argument(
        "--duration-seconds",
        type=float,
        default=None,
        help="采集时长（秒）；不指定则一直采集直至进程被中断",
    )
    p.add_argument(
        "--session-id",
        default=None,
        help="本次测试会话唯一 ID；不指定则自动生成 uuid4",
    )
    return p.parse_args(argv)


def _build_test_config_from_inline(ns: argparse.Namespace) -> TestConfig:
    platform_str = str(ns.platform).strip().lower()
    if not platform_str:
        platform_str = DevicePlatform.ANDROID.value
    try:
        platform_enum = DevicePlatform(platform_str)
    except ValueError as e:
        raise ValueError(f"不支持的平台: {platform_str}") from e

    mode_raw = str(ns.test_mode).strip().lower()
    if not mode_raw:
        mode_raw = TestMode.USB.value
    try:
        mode_enum = TestMode(mode_raw)
    except ValueError as e:
        raise ValueError(f"不支持的测试模式: {mode_raw}，请使用 usb 或 wifi") from e

    device_id = str(ns.device).strip()
    if not device_id:
        raise ValueError("--device 不能为空")

    package: str | None
    pid: int | None
    if platform_enum == DevicePlatform.WINDOWS:
        if ns.pid is None:
            raise ValueError("windows 平台必须指定 --pid")
        pid = int(ns.pid)
        if pid <= 0:
            raise ValueError("--pid 必须 > 0")
        package = f"pid({pid})"
    else:
        package = str(ns.package_name or "").strip()
        if not package:
            raise ValueError("--package-name 不能为空")
        pid = None

    if ns.case_name:
        name = str(ns.case_name).strip()
    else:
        ts = datetime.now().strftime("%Y%m%d_%H%M%S")
        name = f"{device_id}_{ts}"

    raw_metrics = _parse_metrics_arg(ns.metrics)
    if raw_metrics:
        metrics: list[str] = []
        for m in raw_metrics:
            m_key = m.strip()
            metrics.append(m_key)
        if not metrics:
            raise ValueError("--metrics 展开后为空")
    else:
        metrics = MetricRegistry.default_metrics_for_platform_and_mode(platform_enum.value, mode_enum.value)

    metrics = MetricRegistry.filter_metrics_for_platform(platform_enum.value, metrics, mode_enum.value)
    if not metrics:
        raise ValueError("无有效指标可采集")

    if ns.duration_seconds is None:
        run_forever = True
        duration_seconds = 0.0
    else:
        run_forever = False
        duration_seconds = float(ns.duration_seconds)
        if duration_seconds < 0:
            raise ValueError("--duration-seconds 必须 >= 0")

    out_dir = str(ns.output_dir).strip() or "."

    extra: dict = {}
    device_ip = str(getattr(ns, "device_ip", None) or "").strip()
    if device_ip:
        extra["device_ip"] = device_ip

    return TestConfig(
        name=name,
        duration_seconds=duration_seconds,
        platform=platform_enum.value,
        device_id=device_id,
        package=package,
        pid=pid,
        metrics=metrics,
        test_mode=mode_enum.value,
        output_dir=out_dir,
        extra=extra,
        run_forever=run_forever,
    )


def _duration_log_label(config: TestConfig) -> str:
    if getattr(config, "run_forever", False):
        return "无限采集"
    return f"{config.duration_seconds}s"


def _ensure_session_id(config: TestConfig, preferred: str | None = None) -> str:
    return ensure_session_id_in_config_dict(config.extra, preferred=preferred)


def _print_test_started(config: TestConfig, session_id: str, pipe: str) -> None:
    log(f"HAPPY_PERF_RUN_STARTED session_id={session_id} pipe={pipe}")
    log_detail(
        config.name,
        config.device_id,
        f"HAPPY_PERF_RUN_STARTED session_id={session_id} pipe={pipe}",
    )


def _print_test_stopped(config: TestConfig, session_id: str) -> None:
    log(f"HAPPY_PERF_RUN_STOPPED session_id={session_id}")
    log_detail(
        config.name,
        config.device_id,
        f"HAPPY_PERF_RUN_STOPPED session_id={session_id}",
    )


def _run_single_test(config: TestConfig, *, session_id_preferred: str | None = None) -> int:
    stop_event = threading.Event()
    session_id = _ensure_session_id(config, preferred=session_id_preferred)
    control = SessionControl(session_id, on_stop=stop_event.set)
    try:
        control.start()
    except RuntimeError as e:
        log_detail(config.name, config.device_id, str(e))
        return 1
    runner = TestRunner(config)
    log(
        f"开始测试: 平台 {config.platform}, 时长 {_duration_log_label(config)}, "
        f"session_id={session_id}"
    )
    log_detail(
        config.name,
        config.device_id,
        f"开始测试: 平台 {config.platform}, 时长 {_duration_log_label(config)}",
    )
    try:
        sample_count = runner.run(
            stop_event=stop_event,
            on_started=lambda: _print_test_started(config, session_id, control.pipe_address),
            on_stopped=lambda: _print_test_stopped(config, session_id),
        )
        if sample_count <= 0:
            log_detail(
                config.name,
                config.device_id,
                "测试结束但未采集到任何性能样本（CSV 可能为空），请检查上方 iOS/采集日志",
            )
            return 2
        log_detail(config.name, config.device_id, f"测试成功 (samples={sample_count})")
        return 0
    except KeyboardInterrupt:
        stop_event.set()
        log("用户中断")
        return 130
    except Exception as e:
        log_detail(config.name, config.device_id, f"测试异常: {e}")
        stack = "".join(traceback.format_exception(type(e), e, e.__traceback__))
        log_detail(config.name, config.device_id, f"异常堆栈:\n{stack}")
        return 1
    finally:
        control.close()


def _run_tests_from_config_file(
    config_path: Path, *, session_id_preferred: str | None = None
) -> int:
    if not config_path.exists():
        log(f"配置文件不存在: {config_path}")
        log("可复制 config.example.json 为 config.json 并修改。")
        return 1

    try:
        config = load_config(config_path)
    except Exception as e:
        log(f"加载配置失败: {e}")
        return 1

    return _run_single_test(config, session_id_preferred=session_id_preferred)


def _run_tests_from_inline_args(argv: list[str]) -> int:
    try:
        ns = _parse_inline_args(argv)
        cfg = _build_test_config_from_inline(ns)
        session_id_preferred = getattr(ns, "session_id", None)
    except SystemExit as e:
        code = e.code
        if code is None:
            return 0
        if isinstance(code, int):
            return code
        return 1
    except Exception as e:
        log(f"参数或配置错误: {e}")
        return 1

    return _run_single_test(cfg, session_id_preferred=session_id_preferred)


def main(argv: list[str] | None = None) -> int:
    raw = list(argv if argv is not None else sys.argv[1:])

    if _wants_list_devices(raw):
        return _cmd_list_devices()

    if "--help" in raw or "-h" in raw:
        _print_cli_help()
        return 0

    recovery_session_id = _recovery_session_id_from_argv(raw)
    if recovery_session_id is not None:
        if not recovery_session_id:
            log("参数错误：--recovery 需要 session_id")
            return 2
        from exporters.recovery_exporter import RecoveryExporter

        out_dir = _recovery_output_dir_from_argv(raw)
        return RecoveryExporter.export_session(recovery_session_id, out_dir)

    stop_session_id = _stop_session_id_from_argv(raw)
    if stop_session_id is not None:
        if not stop_session_id:
            log("参数错误：--stop 需要 session_id")
            return 2
        ok, msg = SessionControl.send_stop(stop_session_id, timeout_s=5.0, attempts=3)
        if ok:
            log(
                f"HAPPY_PERF_STOP_OK session_id="
                f"{sanitize_session_id(stop_session_id)}"
            )
            return 0
        if str(msg).startswith("connect pipe failed:") or str(msg).startswith("连接管道失败:"):
            log(
                f"HAPPY_PERF_STOP_FAIL session_id={stop_session_id} "
                "reason=没有对应测试用例或者用例已经停止"
            )
            return 1
        log(f"HAPPY_PERF_STOP_FAIL session_id={stop_session_id} reason={msg}")
        return 1

    cfg_path = _config_path_from_argv(raw)
    if cfg_path is not None:
        session_id_preferred = _session_id_from_argv(raw)
        if session_id_preferred == "":
            log("参数错误：--session-id 需要非空值")
            return 2
        return _run_tests_from_config_file(cfg_path, session_id_preferred=session_id_preferred)

    return _run_tests_from_inline_args(raw)
