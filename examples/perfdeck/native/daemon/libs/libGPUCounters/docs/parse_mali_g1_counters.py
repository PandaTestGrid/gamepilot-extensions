#!/usr/bin/env python3
"""
Parse mali_g1_counter_reference.html: h3 = group, h4 = title, libGPUCounters name.

默认排除「Show advanced for applications / systems」打开时才会多出来的指标：
即 class 含 lgc-advanced-app 或 lgc-advanced-sys 的 lgc-series。
完整列表写入 *include_advanced* 文件。
"""
import re
from pathlib import Path


def strip_tags(t: str) -> str:
    t = re.sub(r"<[^>]+>", "", t)
    return re.sub(r"\s+", " ", t).strip()


def iter_series_blocks(group_html: str):
    """Yield (class_attr, inner_html) for each lgc-series in a lgc-group fragment."""
    pos = 0
    while True:
        m = re.search(r'<div class="(lgc-series[^"]*)"[^>]*>', group_html[pos:])
        if not m:
            break
        cls = m.group(1)
        abs_content_start = pos + m.end()
        rest = group_html[abs_content_start:]
        m2 = re.search(r'<div class="lgc-(?:series|group)', rest)
        if m2:
            inner = rest[: m2.start()]
        else:
            inner = rest
        yield cls, inner
        pos = abs_content_start + len(inner)


def is_advanced_series(class_attr: str) -> bool:
    """与页面逻辑一致：任一类 advanced 即仅在对应开关打开时显示；两者都关则均排除。"""
    return "lgc-advanced-app" in class_attr or "lgc-advanced-sys" in class_attr


def parse_html(html_path: Path, exclude_advanced: bool):
    html = html_path.read_text(encoding="utf-8")
    parts = re.split(r'<div class="lgc-group[^"]*"', html)
    records = []
    for g in parts[1:]:
        h3m = re.search(r"<h3[^>]*>(.*?)</h3>", g, re.DOTALL)
        if not h3m:
            continue
        h3_text = strip_tags(h3m.group(1))
        for cls, s in iter_series_blocks(g):
            if exclude_advanced and is_advanced_series(cls):
                continue
            h4m = re.search(r"<h4[^>]*>(.*?)</h4>", s, re.DOTALL)
            if not h4m:
                continue
            h4_text = strip_tags(h4m.group(1))
            codem = re.search(r"libGPUCounters name:\s*<code>([^<]+)</code>", s)
            if not codem:
                continue
            lgc_name = codem.group(1).strip()
            records.append((h3_text, h4_text, lgc_name))
    return records


def dedupe(rows):
    seen = set()
    out = []
    for r in rows:
        if r[2] in seen:
            continue
        seen.add(r[2])
        out.append(r)
    return out


def write_outputs(
    here: Path,
    basename: str,
    uniq,
    enum_names: set,
    rows_raw_count: int,
    desc_lines: list,
):
    out_md = here / f"{basename}.md"
    out_tsv = here / f"{basename}.tsv"
    lines_md = [
        "# Mali G1 文档指标 → hwcpipe_counter 对照",
        "",
        *desc_lines,
        "",
        "| Group (h3) | Metric title (h4) | libGPUCounters / hwcpipe_counter | In hwcpipe_counter.h |",
        "|------------|-------------------|----------------------------------|----------------------|",
    ]
    lines_tsv = ["group\th4_title\tlibGPUCounters_name\tin_enum\n"]
    for g, h4, name in uniq:
        ok = "yes" if name in enum_names else "**MISSING**"
        lines_md.append(f"| {g} | {h4} | `{name}` | {ok} |")
        lines_tsv.append(f"{g}\t{h4}\t{name}\t{'yes' if name in enum_names else 'no'}\n")

    lines_md.append("")
    lines_md.append(
        f"- 解析到 **{rows_raw_count}** 条 h4↔name（去重前）；去重后 **{len(uniq)}** 个不同计数器名。"
    )
    lines_md.append("- `In hwcpipe_counter.h`：当前仓库头文件中是否存在同名枚举项。")

    out_md.write_text("\n".join(lines_md), encoding="utf-8")
    out_tsv.write_text("".join(lines_tsv), encoding="utf-8")


def main() -> None:
    here = Path(__file__).resolve().parent
    html_path = here / "mali_g1_counter_reference.html"
    h_path = here.parent / "hwcpipe" / "include" / "hwcpipe" / "hwcpipe_counter.h"

    enum_names = set()
    if h_path.is_file():
        text = h_path.read_text(encoding="utf-8")
        for m in re.finditer(r"^\s+(Mali[A-Za-z0-9_]+)\s*,?\s*$", text, re.MULTILINE):
            enum_names.add(m.group(1))

    # 完整（含 advanced）
    rows_full = parse_html(html_path, exclude_advanced=False)
    uniq_full = dedupe(rows_full)

    # 默认：两 advanced 开关均关闭时可见的指标
    rows_filtered = parse_html(html_path, exclude_advanced=True)
    uniq_filtered = dedupe(rows_filtered)

    write_outputs(
        here,
        "mali_g1_counter_reference_hwcpipe_map_include_advanced",
        uniq_full,
        enum_names,
        len(rows_full),
        [
            "来源：解析 `mali_g1_counter_reference.html`（**含** `lgc-advanced-app` / `lgc-advanced-sys` 的系列）。",
        ],
    )

    write_outputs(
        here,
        "mali_g1_counter_reference_hwcpipe_map",
        uniq_filtered,
        enum_names,
        len(rows_filtered),
        [
            "来源：解析 `mali_g1_counter_reference.html`，**已排除** class 中含 "
            "`lgc-advanced-app` 或 `lgc-advanced-sys` 的 `lgc-series`（与页面「两 advanced 开关均关」一致）。",
            "完整列表见 `mali_g1_counter_reference_hwcpipe_map_include_advanced.md`。",
        ],
    )

    adv_count = len(uniq_full) - len(uniq_filtered)
    print(
        f"Wrote mali_g1_counter_reference_hwcpipe_map.md/tsv (filtered): unique={len(uniq_filtered)}, "
        f"excluded ~{adv_count} vs full unique={len(uniq_full)}"
    )
    print("Wrote mali_g1_counter_reference_hwcpipe_map_include_advanced.md/tsv (full)")


if __name__ == "__main__":
    main()
