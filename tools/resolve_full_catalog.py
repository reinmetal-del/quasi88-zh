#!/usr/bin/env python3
"""Merge full-menu translations by stable ID and shared Japanese source."""

from __future__ import annotations

import argparse
import json
from collections import Counter
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--catalog", type=Path, required=True)
    parser.add_argument("--prototype", type=Path, required=True)
    parser.add_argument("--batch", type=Path, action="append", default=[])
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()

    catalog = json.loads(args.catalog.read_text(encoding="utf-8"))
    prototype = json.loads(args.prototype.read_text(encoding="utf-8"))
    by_source: dict[str, str] = {}
    conflicts: dict[str, set[str]] = {}
    for path in args.batch:
        mapping = json.loads(path.read_text(encoding="utf-8"))
        if not isinstance(mapping, dict):
            raise ValueError(f"{path}: expected object")
        for source, target in mapping.items():
            if source in by_source and by_source[source] != target:
                conflicts.setdefault(source, {by_source[source]}).add(target)
            else:
                by_source[source] = target
    if conflicts:
        raise ValueError(f"conflicting source translations: {conflicts}")

    missing = []
    translated = 0
    for entry in catalog["entries"]:
        if entry["id"] in prototype:
            target = prototype[entry["id"]]
        else:
            target = by_source.get(entry["source"])
        entry["target"] = target
        if target is not None and target != entry["source"]:
            translated += 1
        source = entry["source"]
        if (
            target is None
            and source.strip()
            and (
                any(ord(char) >= 128 for char in source)
                or source.strip().lower()
                in {
                    "light",
                    "dark",
                    "classic",
                    "ready",
                    "busy",
                }
            )
        ):
            missing.append(entry)

    catalog["translated_count"] = sum(
        entry["target"] is not None for entry in catalog["entries"]
    )
    catalog["changed_count"] = translated
    catalog["translation_status"] = "full-menu-candidate"
    args.output.write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    counts = Counter(entry["file"] for entry in missing)
    print(
        f"Resolved targets={catalog['translated_count']}, changed={translated}, "
        f"remaining human-source={len(missing)}, output={args.output}"
    )
    for path, count in sorted(counts.items()):
        print(f"  {count:3d}  {path}")
    for entry in missing[:80]:
        print(f"MISSING {entry['id']}: {entry['source']!r}")


if __name__ == "__main__":
    main()
