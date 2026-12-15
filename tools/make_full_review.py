#!/usr/bin/env python3
"""Render complete source/target comparison for the resolved full menu catalog."""

from __future__ import annotations

import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
catalog = json.loads(
    (ROOT / "l10n" / "ui-zh-CN.full.catalog.json").read_text(encoding="utf-8")
)
rows = [
    entry
    for entry in catalog["entries"]
    if entry.get("target") is not None and entry["target"] != entry["source"]
]


def cell(value: str) -> str:
    return value.replace("\\", "\\\\").replace("|", "\\|").replace("\n", "\\n")


lines = [
    "# v0.5 完整菜单：完整源文/译文对照",
    "",
    "- 源版本：QUASI88 0.7.4",
    f"- 物理槽位：{len(catalog['entries'])}",
    f"- 实际替换：{len(rows)}",
    "- 目标语言：简体中文（zh-CN）",
    "- 未替换项：空格、版本号、数值、频率、快捷键字母、箭头、全角 A-H、※ 等非语言令牌",
    "- 审校：Codex 自审；未做独立母语审校",
    "",
    "| 稳定 ID | 英文上下文 | 日文源文 | 中文译文 |",
    "|---|---|---|---|",
]
for entry in rows:
    lines.append(
        f"| `{entry['id']}` | {cell(entry['english'])} | "
        f"{cell(entry['source'])} | {cell(entry['target'])} |"
    )
out = ROOT / "reports" / "v0.5-translation-review.md"
out.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"Wrote {out} with {len(rows)} rows")
