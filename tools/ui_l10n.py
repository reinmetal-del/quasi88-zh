#!/usr/bin/env python3
"""Extract and apply QUASI88 Q8TK menu strings without rewriting C tables.

The UI message headers contain C initializers shaped as:

    { { "English", "Japanese", }, value }

Only the second C string literal is replaced.  All other source bytes,
comments, spacing, values and ordering are preserved.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import unicodedata
from dataclasses import dataclass
from pathlib import Path
from typing import Any


MESSAGE_GLOBS = (
    "src/ui/menu-top-message.h",
    "src/ui/menu/*-message.h",
)


@dataclass(frozen=True)
class Token:
    kind: str
    start: int
    end: int
    text: str


def lex_c(text: str) -> list[Token]:
    tokens: list[Token] = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c.isspace():
            i += 1
            continue
        if text.startswith("//", i):
            nl = text.find("\n", i + 2)
            i = n if nl < 0 else nl + 1
            continue
        if text.startswith("/*", i):
            end = text.find("*/", i + 2)
            if end < 0:
                raise ValueError(f"unterminated block comment at byte {i}")
            i = end + 2
            continue
        if c in ('"', "'"):
            quote = c
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == quote:
                    j += 1
                    break
                j += 1
            else:
                raise ValueError(f"unterminated literal at byte {i}")
            tokens.append(Token("string" if quote == '"' else "char", i, j, text[i:j]))
            i = j
            continue
        if c.isalpha() or c == "_":
            j = i + 1
            while j < n and (text[j].isalnum() or text[j] == "_"):
                j += 1
            tokens.append(Token("ident", i, j, text[i:j]))
            i = j
            continue
        if c.isdigit():
            j = i + 1
            while j < n and (text[j].isalnum() or text[j] in "._"):
                j += 1
            tokens.append(Token("number", i, j, text[i:j]))
            i = j
            continue
        tokens.append(Token("punct", i, i + 1, c))
        i += 1
    return tokens


def decode_c_string(raw: str) -> str:
    """Decode the subset of C string escapes used by QUASI88 source."""
    if len(raw) < 2 or raw[0] != '"' or raw[-1] != '"':
        raise ValueError(f"not a C string literal: {raw[:40]!r}")
    body = raw[1:-1]
    out: list[str] = []
    i = 0
    simple = {
        "a": "\a",
        "b": "\b",
        "f": "\f",
        "n": "\n",
        "r": "\r",
        "t": "\t",
        "v": "\v",
        "\\": "\\",
        '"': '"',
        "'": "'",
        "?": "?",
    }
    while i < len(body):
        if body[i] != "\\":
            out.append(body[i])
            i += 1
            continue
        i += 1
        if i >= len(body):
            raise ValueError("trailing backslash in C string")
        c = body[i]
        if c in simple:
            out.append(simple[c])
            i += 1
        elif c == "x":
            j = i + 1
            while j < len(body) and body[j] in "0123456789abcdefABCDEF":
                j += 1
            if j == i + 1:
                raise ValueError("empty hex escape")
            out.append(chr(int(body[i + 1 : j], 16)))
            i = j
        elif c in "01234567":
            j = i
            while j < min(i + 3, len(body)) and body[j] in "01234567":
                j += 1
            out.append(chr(int(body[i:j], 8)))
            i = j
        elif c == "\n":
            i += 1
        else:
            raise ValueError(f"unsupported C escape \\{c}")
    return "".join(out)


def encode_c_string(value: str) -> str:
    escaped: list[str] = ['"']
    for c in value:
        if c == "\\":
            escaped.append("\\\\")
        elif c == '"':
            escaped.append('\\"')
        elif c == "\n":
            escaped.append("\\n")
        elif c == "\r":
            escaped.append("\\r")
        elif c == "\t":
            escaped.append("\\t")
        elif ord(c) < 0x20 or ord(c) == 0x7F:
            escaped.append(f"\\x{ord(c):02x}")
        else:
            escaped.append(c)
    escaped.append('"')
    return "".join(escaped)


def matching_brace(tokens: list[Token], open_index: int) -> int:
    depth = 0
    for i in range(open_index, len(tokens)):
        if tokens[i].text == "{":
            depth += 1
        elif tokens[i].text == "}":
            depth -= 1
            if depth == 0:
                return i
    raise ValueError(f"unmatched brace near byte {tokens[open_index].start}")


FORMAT_RE = re.compile(
    r"%(?:%|[-+ #0']*(?:\d+|\*)?(?:\.(?:\d+|\*))?[hlLzjt]*[diouxXfFeEgGaAcspn])"
)


def protected_formats(value: str) -> list[str]:
    return sorted(FORMAT_RE.findall(value))


def display_width(value: str) -> int:
    width = 0
    for c in value:
        if unicodedata.combining(c):
            continue
        width += 2 if unicodedata.east_asian_width(c) in ("W", "F") else 1
    return width


def source_files(root: Path) -> list[Path]:
    files: set[Path] = set()
    for pattern in MESSAGE_GLOBS:
        for path in root.glob(pattern):
            if path.is_file():
                files.add(path)
    return sorted(files)


def extract_file(root: Path, path: Path) -> list[dict[str, Any]]:
    rel = path.relative_to(root).as_posix()
    text = path.read_text(encoding="utf-8")
    tokens = lex_c(text)
    entries: list[dict[str, Any]] = []

    i = 0
    while i + 3 < len(tokens):
        # Match both identifier [] = { and identifier [fixed_size] = {.
        if tokens[i].kind == "ident":
            j = i + 1
            if j < len(tokens) and tokens[j].text == "[":
                j += 1
                while j < len(tokens) and tokens[j].text != "]":
                    j += 1
                if j < len(tokens):
                    j += 1
            if (
                j + 1 < len(tokens)
                and tokens[j].text == "="
                and tokens[j + 1].text == "{"
            ):
                array_name = tokens[i].text
                array_open = j + 1
                array_close = matching_brace(tokens, array_open)
                entry_index = 0
                k_entry = array_open + 1
                while k_entry < array_close:
                    if tokens[k_entry].text == ",":
                        k_entry += 1
                        continue
                    if tokens[k_entry].text != "{":
                        k_entry += 1
                        continue
                    entry_close = matching_brace(tokens, k_entry)
                    k = k_entry + 1
                    while k < entry_close and tokens[k].text == ",":
                        k += 1
                    if k < entry_close and tokens[k].text == "{":
                        label_close = matching_brace(tokens, k)
                        inner = k + 1
                        if (
                            inner + 2 < label_close
                            and tokens[inner].kind == "string"
                            and tokens[inner + 1].text == ","
                            and tokens[inner + 2].kind == "string"
                        ):
                            english = decode_c_string(tokens[inner].text)
                            source = decode_c_string(tokens[inner + 2].text)
                            token = tokens[inner + 2]
                            uid_seed = f"{rel}|{array_name}|{entry_index}|ja".encode()
                            uid = hashlib.sha256(uid_seed).hexdigest()[:16]
                            entries.append(
                                {
                                    "uid": uid,
                                    "id": f"{rel}#{array_name}[{entry_index}].str[1]",
                                    "file": rel,
                                    "array": array_name,
                                    "index": entry_index,
                                    "line": text.count("\n", 0, token.start) + 1,
                                    "english": english,
                                    "source": source,
                                    "span_start": token.start,
                                    "span_end": token.end,
                                    "source_hash": hashlib.sha256(
                                        source.encode("utf-8")
                                    ).hexdigest(),
                                    "target": None,
                                }
                            )
                    entry_index += 1
                    k_entry = entry_close + 1
                i = array_close
        i += 1
    return entries


def extract(root: Path, output: Path) -> None:
    entries: list[dict[str, Any]] = []
    for path in source_files(root):
        entries.extend(extract_file(root, path))
    ids = [entry["id"] for entry in entries]
    if len(ids) != len(set(ids)):
        raise ValueError("duplicate stable message IDs")
    catalog = {
        "schema": 1,
        "source_revision": "quasi88-0.7.4-source-zip",
        "source_locale": "ja-JP",
        "target_locale": "zh-CN",
        "storage": "C initializer t_menulabel/t_menudata str[1]",
        "source_encoding": "UTF-8 without BOM",
        "entry_count": len(entries),
        "entries": entries,
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Extracted {len(entries)} string slots from {len(source_files(root))} headers")


def validate_entry(entry: dict[str, Any]) -> list[str]:
    warnings: list[str] = []
    target = entry.get("target")
    if target is None:
        return warnings
    if not isinstance(target, str):
        raise ValueError(f"{entry['id']}: target must be a string or null")
    if "\x00" in target:
        raise ValueError(f"{entry['id']}: NUL is not allowed")
    if protected_formats(target) != protected_formats(entry["source"]):
        raise ValueError(
            f"{entry['id']}: format placeholders changed "
            f"{protected_formats(entry['source'])} -> {protected_formats(target)}"
        )
    if display_width(target) > display_width(entry["source"]):
        warnings.append(
            f"{entry['id']}: width {display_width(target)} exceeds source "
            f"{display_width(entry['source'])}: {target!r}"
        )
    return warnings


def apply(root: Path, catalog_path: Path, output: Path) -> None:
    catalog = json.loads(catalog_path.read_text(encoding="utf-8"))
    if catalog.get("schema") != 1:
        raise ValueError("unsupported catalog schema")
    entries = catalog["entries"]
    if len(entries) != catalog.get("entry_count"):
        raise ValueError("entry_count does not match entries")

    by_file: dict[str, list[dict[str, Any]]] = {}
    warnings: list[str] = []
    for entry in entries:
        warnings.extend(validate_entry(entry))
        by_file.setdefault(entry["file"], []).append(entry)

    if output.exists():
        raise FileExistsError(f"output already exists: {output}")
    shutil.copytree(root, output)

    changed: list[dict[str, Any]] = []
    for rel, file_entries in sorted(by_file.items()):
        path = output / rel
        text = path.read_text(encoding="utf-8")
        # Verify the baseline before touching this file.
        raw = text.encode("utf-8")
        for entry in file_entries:
            expected = entry["source"]
            actual = decode_c_string(text[entry["span_start"] : entry["span_end"]])
            if actual != expected:
                raise ValueError(f"{entry['id']}: source span no longer matches catalog")
        replacements = [
            (entry, encode_c_string(entry["target"]))
            for entry in file_entries
            if entry.get("target") is not None and entry["target"] != entry["source"]
        ]
        for entry, encoded in sorted(replacements, key=lambda p: p[0]["span_start"], reverse=True):
            text = (
                text[: entry["span_start"]]
                + encoded
                + text[entry["span_end"] :]
            )
            changed.append(
                {
                    "id": entry["id"],
                    "source": entry["source"],
                    "target": entry["target"],
                }
            )
        path.write_bytes(text.encode("utf-8"))
        if not replacements and path.read_bytes() != raw:
            raise AssertionError(f"unchanged file was modified: {rel}")

    report = {
        "catalog": str(catalog_path),
        "source_root": str(root),
        "output_root": str(output),
        "entry_count": len(entries),
        "changed_count": len(changed),
        "warnings": warnings,
        "changed": sorted(changed, key=lambda item: item["id"]),
    }
    report_path = output.parent / (output.name + "-apply-report.json")
    report_path.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        f"Created {output}; changed {len(changed)} slots; "
        f"{len(warnings)} layout warning(s); report={report_path}"
    )
    for warning in warnings:
        print("WARNING:", warning)


def set_targets(source_catalog: Path, targets_path: Path, output: Path) -> None:
    catalog = json.loads(source_catalog.read_text(encoding="utf-8"))
    targets = json.loads(targets_path.read_text(encoding="utf-8"))
    if not isinstance(targets, dict) or not all(
        isinstance(key, str) and isinstance(value, str)
        for key, value in targets.items()
    ):
        raise ValueError("targets file must be a JSON object of id -> Chinese text")
    entries = catalog["entries"]
    by_id = {entry["id"]: entry for entry in entries}
    unknown = sorted(set(targets) - set(by_id))
    if unknown:
        raise ValueError("unknown IDs: " + ", ".join(unknown))
    for entry in entries:
        entry["target"] = targets.get(entry["id"])
    catalog["translated_count"] = len(targets)
    catalog["translation_status"] = "prototype-partial"
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(
        json.dumps(catalog, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Wrote {output} with {len(targets)} translated slots")


def update_from_catalog(
    root: Path, original_catalog_path: Path, translated_catalog_path: Path, output: Path
) -> None:
    """Apply a newer translation catalog to an already-localized source tree."""
    original = json.loads(original_catalog_path.read_text(encoding="utf-8"))
    translated = json.loads(translated_catalog_path.read_text(encoding="utf-8"))
    original_by_id = {entry["id"]: entry for entry in original["entries"]}
    translated_by_id = {entry["id"]: entry for entry in translated["entries"]}
    if set(original_by_id) != set(translated_by_id):
        raise ValueError("original and translated catalogs have different IDs")
    if output.exists():
        raise FileExistsError(output)
    shutil.copytree(root, output)

    changed: list[dict[str, Any]] = []
    warnings: list[str] = []
    for path in source_files(root):
        rel = path.relative_to(root).as_posix()
        current_entries = extract_file(root, path)
        out_path = output / rel
        text = out_path.read_text(encoding="utf-8")
        replacements: list[tuple[dict[str, Any], str]] = []
        for current in current_entries:
            target_entry = translated_by_id[current["id"]]
            target = target_entry.get("target")
            if target is None or target == current["source"]:
                continue
            check_entry = dict(target_entry)
            check_entry["target"] = target
            warnings.extend(validate_entry(check_entry))
            replacements.append((current, encode_c_string(target)))
        for current, encoded in sorted(
            replacements, key=lambda item: item[0]["span_start"], reverse=True
        ):
            target = decode_c_string(encoded)
            changed.append(
                {
                    "id": current["id"],
                    "before": current["source"],
                    "after": target,
                }
            )
            text = (
                text[: current["span_start"]]
                + encoded
                + text[current["span_end"] :]
            )
        out_path.write_bytes(text.encode("utf-8"))

    report = {
        "source_root": str(root),
        "output_root": str(output),
        "changed_count": len(changed),
        "warnings": sorted(set(warnings)),
        "changed": sorted(changed, key=lambda item: item["id"]),
    }
    report_path = output.parent / (output.name + "-update-report.json")
    report_path.write_text(
        json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(
        f"Created {output}; changed {len(changed)} slots; "
        f"warnings={len(report['warnings'])}; report={report_path}"
    )
    for warning in report["warnings"]:
        print("WARNING:", warning)


def main() -> None:
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="command", required=True)
    p_extract = sub.add_parser("extract")
    p_extract.add_argument("root", type=Path)
    p_extract.add_argument("output", type=Path)
    p_apply = sub.add_parser("apply")
    p_apply.add_argument("root", type=Path)
    p_apply.add_argument("catalog", type=Path)
    p_apply.add_argument("output", type=Path)
    p_targets = sub.add_parser("set-targets")
    p_targets.add_argument("source_catalog", type=Path)
    p_targets.add_argument("targets", type=Path)
    p_targets.add_argument("output", type=Path)
    p_update = sub.add_parser("update")
    p_update.add_argument("root", type=Path)
    p_update.add_argument("original_catalog", type=Path)
    p_update.add_argument("translated_catalog", type=Path)
    p_update.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.command == "extract":
        extract(args.root, args.output)
    elif args.command == "apply":
        apply(args.root, args.catalog, args.output)
    elif args.command == "set-targets":
        set_targets(args.source_catalog, args.targets, args.output)
    else:
        update_from_catalog(
            args.root, args.original_catalog, args.translated_catalog, args.output
        )


if __name__ == "__main__":
    main()
