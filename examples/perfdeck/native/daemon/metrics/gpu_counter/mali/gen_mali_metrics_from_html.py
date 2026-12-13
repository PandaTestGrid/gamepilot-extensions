#!/usr/bin/env python3
"""
Generate Mali metric files from a libGPUCounters HTML reference.

Input example:
  libs/libGPUCounters/docs/mali-g31_counter_reference.html

Outputs:
  - metrics/gpu_counter/mali/mali_g31_metrics.h
  - metrics/gpu_counter/mali/mali_g31_metrics.cpp
"""

from __future__ import annotations

import argparse
import html as html_lib
import re
from collections import OrderedDict
from pathlib import Path
from typing import Dict, List, Sequence, Tuple


Row = Tuple[str, str, str]  # (group_h3, metric_h4, counter_name)


def strip_tags(text: str) -> str:
    text = re.sub(r"<[^>]+>", "", text)
    text = html_lib.unescape(text)
    return re.sub(r"\s+", " ", text).strip()


def iter_series_blocks(group_html: str):
    pos = 0
    while True:
        m = re.search(r'<div class="(lgc-series[^"]*)"[^>]*>', group_html[pos:])
        if not m:
            break
        class_attr = m.group(1)
        body_start = pos + m.end()
        rest = group_html[body_start:]
        m2 = re.search(r'<div class="lgc-(?:series|group)', rest)
        body = rest[: m2.start()] if m2 else rest
        yield class_attr, body
        pos = body_start + len(body)


def parse_html(html_path: Path, exclude_advanced: bool) -> Tuple[List[Row], Dict[str, str]]:
    text = html_path.read_text(encoding="utf-8")
    parts = re.split(r'<div class="lgc-group[^"]*"', text)

    rows: List[Row] = []
    desc_by_counter: Dict[str, str] = {}

    for group_html in parts[1:]:
        h3m = re.search(r"<h3[^>]*>(.*?)</h3>", group_html, re.DOTALL)
        if not h3m:
            continue
        group_name = strip_tags(h3m.group(1))

        for class_attr, series_html in iter_series_blocks(group_html):
            if exclude_advanced and (
                "lgc-advanced-app" in class_attr or "lgc-advanced-sys" in class_attr
            ):
                continue

            h4m = re.search(r"<h4[^>]*>(.*?)</h4>", series_html, re.DOTALL)
            codem = re.search(r"libGPUCounters name:\s*<code>([^<]+)</code>", series_html)
            if not h4m or not codem:
                continue

            metric_name = strip_tags(h4m.group(1))
            counter = codem.group(1).strip()
            rows.append((group_name, metric_name, counter))

            paragraphs = [strip_tags(p) for p in re.findall(r"<p>(.*?)</p>", series_html, re.DOTALL)]
            paragraphs = [p for p in paragraphs if p]
            desc = " ".join(paragraphs)
            desc = re.sub(r"\s*libGPUCounters derivation:.*$", "", desc, flags=re.DOTALL).strip()
            desc_by_counter[counter] = desc

    return rows, desc_by_counter


def dedupe_rows(rows: Sequence[Row]) -> List[Row]:
    seen = set()
    out: List[Row] = []
    for row in rows:
        if row[2] in seen:
            continue
        seen.add(row[2])
        out.append(row)
    return out


# Doc "Implementation Configuration" = static design constants, not hwcpipe perf counters.
_EXCLUDED_MALI_GROUPS = frozenset({"Implementation Configuration"})
_EXCLUDED_MALI_COUNTERS = frozenset(
    {
        "MaliConfigCoreCount",
        "MaliConfigL2CacheCount",
        "MaliConfigExtBusBeatSize",
    }
)


def filter_excluded_rows(rows: Sequence[Row]) -> List[Row]:
    return [
        r
        for r in rows
        if r[0] not in _EXCLUDED_MALI_GROUPS and r[2] not in _EXCLUDED_MALI_COUNTERS
    ]


def read_enum_names(hwcpipe_counter_h: Path) -> set[str]:
    text = hwcpipe_counter_h.read_text(encoding="utf-8")
    return set(re.findall(r"^\s*(Mali[A-Za-z0-9_]+)\s*,?\s*$", text, re.MULTILINE))


def escape_cpp_string(text: str) -> str:
    return text.replace("\\", "\\\\").replace('"', '\\"')


def arch_from_html_name(html_name: str) -> str:
    # mali-g31_counter_reference.html -> g31
    # mali_g1_counter_reference.html -> g1
    stem = Path(html_name).stem
    stem = stem.replace("-", "_")
    m = re.match(r"mali_([a-z0-9]+)_counter_reference$", stem)
    if not m:
        raise ValueError(f"Cannot infer arch from html filename: {html_name}")
    return m.group(1)


def generate_h(
    out_h: Path,
    arch_upper: str,
    arch_camel: str,
    counters: Sequence[str],
) -> None:
    guard = f"HAPPY_ANDROID_DAEMON_MALI_{arch_upper}_METRICS_H"
    metric_prefix = f"{arch_camel}_"
    arch_metrics_cls = f"{arch_upper}Metrics"

    lines: List[str] = []
    lines += [f"#ifndef {guard}", f"#define {guard}", "", '#include "mali_metric_base.h"', ""]
    lines += [f"/** Mali {arch_upper} metrics generated from HTML reference. */", ""]
    for counter in counters:
        cls = f"{metric_prefix}{counter}"
        lines += [
            f"class {cls} : public MaliMetricBase {{",
            " public:",
            f"  {cls}();",
            "  bool get_computed_value(double &value, double timespan) override;",
            "};",
            "",
        ]
    lines += [
        f"class {arch_metrics_cls} : public GxxBase {{",
        " public:",
        f"  {arch_metrics_cls}();",
        "};",
        "",
        f"#endif  // {guard}",
        "",
    ]
    out_h.write_text("\n".join(lines), encoding="utf-8")


def generate_cpp(
    out_cpp: Path,
    arch_upper: str,
    arch_camel: str,
    rows: Sequence[Row],
    desc_by_counter: Dict[str, str],
    enum_names: set[str],
) -> None:
    metric_prefix = f"{arch_camel}_"
    arch_metrics_cls = f"{arch_upper}Metrics"
    include_h = f"mali_{arch_upper.lower()}_metrics.h"

    # Keep order and group order from rows
    grouped: "OrderedDict[str, List[Row]]" = OrderedDict()
    for row in rows:
        grouped.setdefault(row[0], []).append(row)

    lines: List[str] = [f'#include "{include_h}"', "", "#include <utility>", ""]
    for group, metric_name, counter in rows:
        cls = f"{metric_prefix}{counter}"
        desc = desc_by_counter.get(counter, "")
        lines += [
            f"{cls}::{cls}()",
            f'    : MaliMetricBase("{escape_cpp_string(metric_name)}", "{escape_cpp_string(desc)}") {{}}',
            "",
            f"bool {cls}::get_computed_value(double &value, double timespan) {{",
        ]
        # BPS is derived from byte counters (hwcpipe often has no MaliExtBus* BPS enum).
        if counter == "MaliExtBusRdBPS":
            lines += [
                "  double read_bytes = 0.0;",
                "  if (!read_counter(MaliExtBusRdBy, read_bytes)) {",
                "    return false;",
                "  }",
                "  value = read_bytes / timespan;",
                "  return true;",
                "}",
                "",
            ]
        elif counter == "MaliExtBusWrBPS":
            lines += [
                "  double write_bytes = 0.0;",
                "  if (!read_counter(MaliExtBusWrBy, write_bytes)) {",
                "    return false;",
                "  }",
                "  value = write_bytes / timespan;",
                "  return true;",
                "}",
                "",
            ]
        elif counter in enum_names:
            lines += [
                "  (void)timespan;",
                f"  return read_counter({counter}, value);",
                "}",
                "",
            ]
        else:
            lines += [
                "  (void)timespan;",
                "  value = 0.0;",
                f"  // TODO: {counter} is missing in hwcpipe_counter enum",
                "  return false;",
                "}",
                "",
            ]

    lines += [f"{arch_metrics_cls}::{arch_metrics_cls}() {{"]
    for group_name, entries in grouped.items():
        lines += ["  {", f'    MaliMetricsLabel metric_group("{escape_cpp_string(group_name)}", "{escape_cpp_string(group_name)}");']
        for _, _, counter in entries:
            cls = f"{metric_prefix}{counter}"
            lines += [f"    metric_group.add_metric(std::make_unique<{cls}>());"]
        lines += ["    labels_.push_back(std::move(metric_group));", "  }"]
    lines += ["}", ""]
    out_cpp.write_text("\n".join(lines), encoding="utf-8")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate Mali metrics code from HTML.")
    parser.add_argument("--html", required=True, help="Path to mali-xxx_counter_reference.html")
    parser.add_argument(
        "--project-root",
        default=None,
        help="HappyAndroidDaemon root path. Default: auto infer from this script location.",
    )
    parser.add_argument(
        "--include-advanced",
        action="store_true",
        help="Include lgc-advanced-app/lgc-advanced-sys series (default: exclude).",
    )
    args = parser.parse_args()

    html_path = Path(args.html).resolve()
    if not html_path.is_file():
        raise FileNotFoundError(f"HTML not found: {html_path}")

    if args.project_root:
        project_root = Path(args.project_root).resolve()
    else:
        # .../HappyAndroidDaemon/metrics/gpu_counter/mali/gen_mali_metrics_from_html.py
        project_root = Path(__file__).resolve().parents[3]

    mali_dir = project_root / "metrics/gpu_counter/mali"
    hwcpipe_counter_h = project_root / "libs/libGPUCounters/hwcpipe/include/hwcpipe/hwcpipe_counter.h"

    arch = arch_from_html_name(html_path.name)  # e.g. g31
    arch_upper = arch.upper()  # G31
    arch_camel = arch_upper  # class part, e.g. G31

    rows_raw, desc_by_counter = parse_html(html_path, exclude_advanced=not args.include_advanced)
    rows = filter_excluded_rows(dedupe_rows(rows_raw))
    enum_names = read_enum_names(hwcpipe_counter_h)

    h_out = mali_dir / f"mali_{arch}_metrics.h"
    cpp_out = mali_dir / f"mali_{arch}_metrics.cpp"

    counters = [r[2] for r in rows]
    generate_h(h_out, arch_upper, arch_camel, counters)
    generate_cpp(cpp_out, arch_upper, arch_camel, rows, desc_by_counter, enum_names)

    missing = sum(1 for _, _, c in rows if c not in enum_names)
    print(f"Generated for arch={arch_upper}:")
    print(f"  h  : {h_out}")
    print(f"  cpp: {cpp_out}")
    print(f"  metrics={len(rows)} missing_in_enum={missing}")


if __name__ == "__main__":
    main()
