#!/usr/bin/env python3
"""Inventory and replace labels in QUASI88's Win32 MENU resource script."""

from __future__ import annotations

import argparse
import json
import re
import shutil
from pathlib import Path
from typing import Any


RC_REL = "src/sysdepend/win32/quasi88.rc"
POPUP_RE = re.compile(r'(?m)^([ \t]*POPUP\s+")([^"]+)(" \{)')
ITEM_RE = re.compile(
    r'(?m)^([ \t]*MENUITEM\s+")([^"]+)("[ \t]*,[ \t]*)(M_[A-Z0-9_]+)'
)
PRAGMA = "// Win32 menu localization: UTF-8 resource source\n#pragma code_page(65001)\n\n"


def scan(text: str) -> list[dict[str, Any]]:
    found: list[tuple[int, int, str, str, str]] = []
    for match in POPUP_RE.finditer(text):
        found.append(
            (
                match.start(2),
                match.end(2),
                "popup",
                match.group(2),
                "",
            )
        )
    for match in ITEM_RE.finditer(text):
        found.append(
            (
                match.start(2),
                match.end(2),
                "item",
                match.group(2),
                match.group(4),
            )
        )
    found.sort()
    entries: list[dict[str, Any]] = []
    popup_occ: dict[str, int] = {}
    item_occ: dict[str, int] = {}
    for start, end, kind, source, command in found:
        if kind == "popup":
            popup_occ[source] = popup_occ.get(source, 0) + 1
            uid = f"rc:popup:{source}#{popup_occ[source]}"
        else:
            item_occ[command] = item_occ.get(command, 0) + 1
            uid = f"rc:command:{command}"
            if item_occ[command] > 1:
                uid += f"#{item_occ[command]}"
        entries.append(
            {
                "id": uid,
                "kind": kind,
                "command": command,
                "source": source,
                "line": text.count("\n", 0, start) + 1,
                "span_start": start,
                "span_end": end,
                "target": None,
            }
        )
    return entries


def inventory(root: Path, output: Path) -> None:
    text = (root / RC_REL).read_text(encoding="utf-8")
    entries = scan(text)
    catalog = {
        "schema": 1,
        "resource_kind": "Win32 MENU resource (quasi88.rc)",
        "entry_count": len(entries),
        "entries": entries,
    }
    output.write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Inventoried {len(entries)} Win32 menu labels")


def apply(root: Path, catalog_path: Path, targets_path: Path, output: Path) -> None:
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    targets = json.loads(targets_path.read_text(encoding="utf-8"))
    by_id = {entry["id"]: entry for entry in catalog["entries"]}
    unknown = sorted(set(targets) - set(by_id))
    if unknown:
        raise ValueError("unknown Win32 menu IDs: " + ", ".join(unknown))
    if output.exists():
        raise FileExistsError(output)
    shutil.copytree(root, output)

    path = output / RC_REL
    text = path.read_text(encoding="utf-8")
    replacements: list[tuple[dict[str, Any], str]] = []
    for entry_id, target in targets.items():
        entry = by_id[entry_id]
        if not isinstance(target, str) or not target or '"' in target:
            raise ValueError(f"{entry_id}: invalid resource label")
        if text[entry["span_start"] : entry["span_end"]] != entry["source"]:
            raise ValueError(f"{entry_id}: baseline no longer matches")
        replacements.append((entry, target))

    for entry, target in sorted(
        replacements, key=lambda item: item[0]["span_start"], reverse=True
    ):
        text = (
            text[: entry["span_start"]]
            + target
            + text[entry["span_end"] :]
        )
    if replacements and not text.startswith(PRAGMA):
        text = PRAGMA + text
    path.write_text(text, encoding="utf-8", newline="")
    report = {
        "changed_count": len(replacements),
        "changed": sorted(
            (
                {
                    "id": entry["id"],
                    "source": entry["source"],
                    "target": target,
                }
                for entry, target in replacements
            ),
            key=lambda item: item["id"],
        ),
        "output": str(output),
    }
    report_path = output.parent / (output.name + "-win32-menu-apply-report.json")
    report_path.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Created {output}; changed {len(replacements)} Win32 menu labels")


def main() -> None:
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="command", required=True)
    p_inv = sub.add_parser("inventory")
    p_inv.add_argument("root", type=Path)
    p_inv.add_argument("output", type=Path)
    p_apply = sub.add_parser("apply")
    p_apply.add_argument("root", type=Path)
    p_apply.add_argument("catalog", type=Path)
    p_apply.add_argument("targets", type=Path)
    p_apply.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.command == "inventory":
        inventory(args.root, args.output)
    else:
        apply(args.root, args.catalog, args.targets, args.output)


if __name__ == "__main__":
    main()
