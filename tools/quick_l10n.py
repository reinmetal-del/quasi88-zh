#!/usr/bin/env python3
"""Inventory and replace selected direct C-string UI resources in quick dialogs."""

from __future__ import annotations

import argparse
import hashlib
import json
import shutil
from pathlib import Path
from typing import Any

from ui_l10n import (
    decode_c_string,
    display_width,
    encode_c_string,
    lex_c,
    protected_formats,
)


FILE_GLOBS = (
    "src/ui/ask*-top.c",
    "src/tk/q8tk/q8tk-fselection.c",
    "src/tk/q8tk/q8tk-fviewer.c",
)


def files(root: Path) -> list[Path]:
    found: set[Path] = set()
    for pattern in FILE_GLOBS:
        for path in root.glob(pattern):
            if path.is_file():
                found.add(path)
    return sorted(found)


def scan(root: Path) -> list[dict[str, Any]]:
    entries: list[dict[str, Any]] = []
    for path in files(root):
        rel = path.relative_to(root).as_posix()
        text = path.read_text(encoding="utf-8")
        tokens = lex_c(text)
        occurrences: dict[str, int] = {}
        for index, token in enumerate(tokens):
            if token.kind != "string":
                continue
            source = decode_c_string(token.text)
            occurrence = occurrences.get(source, 0) + 1
            occurrences[source] = occurrence
            uid = hashlib.sha256(
                f"{rel}|{source}|{occurrence}|quick-ui".encode("utf-8")
            ).hexdigest()[:16]
            previous = tokens[index - 1].text if index else ""
            next_token = tokens[index + 1].text if index + 1 < len(tokens) else ""
            entries.append(
                {
                    "uid": uid,
                    "id": f"{rel}#{uid}",
                    "file": rel,
                    "source": source,
                    "occurrence": occurrence,
                    "line": text.count("\n", 0, token.start) + 1,
                    "span_start": token.start,
                    "span_end": token.end,
                    "neighbor_before": previous,
                    "neighbor_after": next_token,
                    "target": None,
                }
            )
    return entries


def inventory(root: Path, output: Path) -> None:
    entries = scan(root)
    catalog = {
        "schema": 1,
        "source_revision": "quasi88-0.7.4-source-zip",
        "resource_kind": "direct UTF-8 C string literals",
        "entry_count": len(entries),
        "entries": entries,
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Inventoried {len(entries)} direct string literals in {len(files(root))} files")


def apply(root: Path, catalog_path: Path, targets_path: Path, output: Path) -> None:
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    targets = json.loads(targets_path.read_text(encoding="utf-8"))
    by_id = {entry["id"]: entry for entry in catalog["entries"]}
    unknown = sorted(set(targets) - set(by_id))
    if unknown:
        raise ValueError("unknown direct UI IDs: " + ", ".join(unknown))
    if output.exists():
        raise FileExistsError(output)
    shutil.copytree(root, output)

    by_file: dict[str, list[tuple[dict[str, Any], str]]] = {}
    warnings: list[str] = []
    for entry_id, target in targets.items():
        entry = by_id[entry_id]
        if not isinstance(target, str) or "\x00" in target:
            raise ValueError(f"{entry_id}: invalid target")
        if protected_formats(target) != protected_formats(entry["source"]):
            raise ValueError(
                f"{entry_id}: placeholders changed "
                f"{protected_formats(entry['source'])} -> {protected_formats(target)}"
            )
        if display_width(target) > display_width(entry["source"]):
            warnings.append(
                f"{entry_id}: width {display_width(target)} > "
                f"{display_width(entry['source'])}: {target!r}"
            )
        by_file.setdefault(entry["file"], []).append((entry, target))

    changed = []
    for rel, items in by_file.items():
        path = output / rel
        text = path.read_text(encoding="utf-8")
        for entry, target in sorted(
            items, key=lambda item: item[0]["span_start"], reverse=True
        ):
            actual = decode_c_string(text[entry["span_start"] : entry["span_end"]])
            if actual != entry["source"]:
                raise ValueError(f"{entry['id']}: baseline no longer matches")
            text = (
                text[: entry["span_start"]]
                + encode_c_string(target)
                + text[entry["span_end"] :]
            )
            changed.append(
                {"id": entry["id"], "source": entry["source"], "target": target}
            )
        if rel.startswith("src/ui/") or rel.startswith("src/tk/"):
            path.write_bytes(text.encode("utf-8"))

    report = {
        "changed_count": len(changed),
        "warnings": warnings,
        "changed": sorted(changed, key=lambda item: item["id"]),
        "output": str(output),
    }
    report_path = output.parent / (output.name + "-quick-apply-report.json")
    report_path.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        f"Created {output}; changed {len(changed)} strings; "
        f"warnings={len(warnings)}; report={report_path}"
    )
    for warning in warnings:
        print("WARNING:", warning)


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
