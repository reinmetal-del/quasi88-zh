#!/usr/bin/env python3
"""Render full source/target comparison for direct quick-dialog replacements."""

from __future__ import annotations

import hashlib
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
catalog = json.loads((ROOT / "l10n" / "quick-ui-catalog.json").read_text(encoding="utf-8"))
targets = json.loads((ROOT / "l10n" / "quick-zh-CN.json").read_text(encoding="utf-8"))
rows = [entry for entry in catalog["entries"] if entry["id"] in targets]


def cell(value: str) -> str:
    return (
        value.replace("\\", "\\\\")
        .replace("|", "\\|")
        .replace("\n", "\\n")
        .replace("\x1e", "\\x1e")
        .replace("\x1f", "\\x1f")
    )


lines = [
    "# v0.2 快捷窗口直接字符串：完整源文/译文对照",
    "",
    "- 资源：`src/ui/ask*-top.c`、`q8tk-fselection.c`、`q8tk-fviewer.c`",
    "- 目标语言：简体中文",
    "- 状态：50 项均已整合；加速、打开文件、退出三个场景已运行确认，其余为静态校验",
    "- 审校身份：Codex 自审",
    "",
    "| 稳定 ID | 源文（C 转义显示） | 中文译文 | 状态 |",
    "|---|---|---|---|",
]
for entry in rows:
    lines.append(
        f"| `{entry['id']}` | {cell(entry['source'])} | "
        f"{cell(targets[entry['id']])} | 已替换；自审 |"
    )
out = ROOT / "reports" / "v0.2-translation-review.md"
out.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"Wrote {out} with {len(rows)} rows")
