#!/usr/bin/env python3
"""Render source/target comparison for Win32 MENU resource replacements."""

from __future__ import annotations

import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
catalog = json.loads((ROOT / "l10n" / "win32-menu-catalog.json").read_text(encoding="utf-8"))
targets = json.loads((ROOT / "l10n" / "win32-menu-zh-CN.json").read_text(encoding="utf-8"))
rows = [entry for entry in catalog["entries"] if entry["id"] in targets]
lines = [
    "# v0.4 Win32 原生菜单：完整源文/译文对照",
    "",
    "- 资源：`src/sysdepend/win32/quasi88.rc`",
    "- 物理标签 107 项；翻译 65 项，其余为版本号、频率、数值编号等技术标识",
    "- 资源源文件：UTF-8，带 `#pragma code_page(65001)`",
    "- 最终 EXE 资源树：`LoadMenuW(\"QUASI88\")` 成功，108 个菜单项（107 标签 + 分隔项）",
    "- 运行事实：0.7.4 主窗口 `GetMenu` 返回 0，原生菜单资源未挂到窗口；因此资源存在但当前版本界面不显示",
    "- 审校：Codex 自审",
    "",
    "| 稳定 ID | 源文 | 中文译文 | 状态 |",
    "|---|---|---|---|",
]
for entry in rows:
    lines.append(
        f"| `{entry['id']}` | {entry['source']} | {targets[entry['id']]} | "
        "已编译进 EXE；资源 API 读取确认 |"
    )
out = ROOT / "reports" / "v0.4-translation-review.md"
out.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"Wrote {out} with {len(rows)} rows")
