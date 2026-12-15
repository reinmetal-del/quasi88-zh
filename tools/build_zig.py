#!/usr/bin/env python3
"""Build QUASI88's Visual C project layout with a portable Zig toolchain."""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path


DEFINES = [
    "WIN32",
    "NDEBUG",
    "_WINDOWS",
    "_CRT_SECURE_NO_WARNINGS",
    "QUASI88_SDL2",
    "USE_SOUND",
    "USE_FMGEN",
    "SUPPORT_DOUBLE",
    "USE_MONITOR",
    "HAVE_INTPTR_T",
    "CLIB_DECL=",
]

INCLUDE_DIRS = [
    "src",
    "src/osdepend",
    "src/osdepend/win",
    "src/sysdepend",
    "src/sysdepend/sdl2",
    "src/pc88",
    "src/screen",
    "src/screen/func",
    "src/screen/func/macro",
    "src/tk",
    "src/tk/q8tk",
    "src/ui",
    "src/ui/menu",
    "src/mon",
    "src/snddrv",
    "src/snddrv/xmame/quasi88",
    "src/snddrv/xmame/quasi88/SDL",
    "src/snddrv/xmame/src",
    "src/snddrv/xmame/src/sound",
    "src/snddrv/fmgen",
]


def quote_rsp(value: str) -> str:
    return '"' + value.replace("\\", "/").replace('"', '\\"') + '"'


def project_sources(source_root: Path) -> list[Path]:
    project = source_root / "visualc" / "QUASI88.vcxproj"
    root = ET.parse(project).getroot()
    ns = {"m": "http://schemas.microsoft.com/developer/msbuild/2003"}
    result: list[Path] = []
    for node in root.findall(".//m:ClCompile[@Include]", ns):
        include = node.attrib["Include"]
        if include.lower().endswith((".c", ".cpp")):
            result.append((project.parent / include).resolve())
    return result


def compile_one(
    zig: Path,
    source_root: Path,
    sdl_root: Path,
    build_root: Path,
    source: Path,
    index: int,
    total: int,
) -> tuple[str, int, str]:
    rel = source.relative_to(source_root).as_posix()
    is_cpp = source.suffix.lower() == ".cpp"
    obj = build_root / "obj" / (
        f"{index:03d}-" + rel.replace("/", "__") + ".o"
    )
    compiler = "c++" if is_cpp else "cc"
    cmd = [
        str(zig),
        compiler,
        "-target",
        "x86_64-windows-gnu",
        "-O2",
        "-fno-sanitize=all",
        "-std=gnu++17" if is_cpp else "-std=gnu11",
    ]
    cmd.extend(f"-D{name}" for name in DEFINES)
    cmd.append(f"-I{sdl_root / 'include' / 'SDL2'}")
    cmd.extend(f"-I{source_root / directory}" for directory in INCLUDE_DIRS)
    cmd.extend(["-c", str(source), "-o", str(obj)])
    proc = subprocess.run(
        cmd,
        cwd=source_root,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    return rel, proc.returncode, proc.stdout


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("source_root", type=Path)
    parser.add_argument("build_root", type=Path)
    parser.add_argument("--zig", type=Path, required=True)
    parser.add_argument("--sdl-root", type=Path, required=True)
    parser.add_argument("--resource", type=Path)
    parser.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4))
    parser.add_argument("--only", default="", help="substring filter for rebuild diagnostics")
    args = parser.parse_args()

    source_root = args.source_root.resolve()
    build_root = args.build_root.resolve()
    zig = args.zig.resolve()
    sdl_root = args.sdl_root.resolve()
    (build_root / "obj").mkdir(parents=True, exist_ok=True)
    (build_root / "logs").mkdir(parents=True, exist_ok=True)

    sources = project_sources(source_root)
    if args.only:
        sources = [path for path in sources if args.only in path.name]
    if not sources:
        raise SystemExit("no project sources found")

    failures: list[tuple[str, str]] = []
    objects: list[Path] = []
    total = len(sources)
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {
            pool.submit(
                compile_one,
                zig,
                source_root,
                sdl_root,
                build_root,
                source,
                index,
                total,
            ): source
            for index, source in enumerate(sources, 1)
        }
        finished = 0
        for future in concurrent.futures.as_completed(futures):
            rel, code, output = future.result()
            finished += 1
            if code != 0:
                failures.append((rel, output))
                print(f"[{finished:03d}/{total:03d}] FAIL {rel}")
            elif finished % 10 == 0 or total < 20:
                print(f"[{finished:03d}/{total:03d}] ok")
    for index, source in enumerate(sources, 1):
        rel = source.relative_to(source_root).as_posix()
        objects.append(
            build_root / "obj" / (f"{index:03d}-" + rel.replace("/", "__") + ".o")
        )

    if failures:
        for rel, output in failures:
            log = build_root / "logs" / (rel.replace("/", "__") + ".log")
            log.write_text(output, encoding="utf-8")
            print(f"--- {rel} ---")
            print(output[-5000:])
        print(f"Compilation failed: {len(failures)}/{total}", file=sys.stderr)
        raise SystemExit(1)
    if args.only:
        print(f"Compiled {total} filtered source(s) successfully")
        return

    resource_object = None
    if args.resource:
        resource = args.resource.resolve()
        resource_object = build_root / "quasi88.resource.o"
        rc_cmd = [
            str(zig),
            "rc",
            "/fo",
            str(resource_object),
            "/d",
            "USE_SOUND",
            "/d",
            "USE_FMGEN",
            str(resource),
        ]
        rc_proc = subprocess.run(
            rc_cmd,
            cwd=resource.parent,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
        (build_root / "logs" / "rc.log").write_text(
            rc_proc.stdout, encoding="utf-8"
        )
        if rc_proc.returncode != 0:
            print(rc_proc.stdout)
            print("Resource compilation failed", file=sys.stderr)
            raise SystemExit(1)

    rsp = build_root / "link.rsp"
    rsp_lines = [quote_rsp(str(obj)) for obj in objects]
    if resource_object:
        rsp_lines.append(quote_rsp(str(resource_object)))
    rsp_lines.extend(
        [
            quote_rsp(str(sdl_root / "lib" / "libSDL2main.a")),
            quote_rsp(str(sdl_root / "lib" / "libSDL2.dll.a")),
            "-lmingw32",
            "-mwindows",
            "-static-libgcc",
            "-static-libstdc++",
            "-o",
            quote_rsp(str(build_root / "QUASI88.exe")),
        ]
    )
    rsp.write_text("\n".join(rsp_lines) + "\n", encoding="utf-8")
    link_cmd = [
        str(zig),
        "c++",
        "-target",
        "x86_64-windows-gnu",
        "-O2",
        "-Wl,--subsystem,windows",
        f"@{rsp}",
    ]
    proc = subprocess.run(
        link_cmd,
        cwd=source_root,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    (build_root / "logs" / "link.log").write_text(proc.stdout, encoding="utf-8")
    if proc.returncode != 0:
        print(proc.stdout[-10000:])
        print(f"Link failed with exit code {proc.returncode}", file=sys.stderr)
        raise SystemExit(1)
    exe = build_root / "QUASI88.exe"
    digest = hashlib.sha256(exe.read_bytes()).hexdigest()
    manifest = {
        "source_root": str(source_root),
        "zig_version": subprocess.check_output([str(zig), "version"], text=True).strip(),
        "sdl_version": "2.32.10",
        "target": "x86_64-windows-gnu",
        "defines": DEFINES,
        "source_count": total,
        "resource": str(args.resource.resolve()) if args.resource else None,
        "resource_sha256": (
            hashlib.sha256(args.resource.resolve().read_bytes()).hexdigest()
            if args.resource
            else None
        ),
        "exe": str(exe),
        "sha256": digest,
        "size": exe.stat().st_size,
    }
    (build_root / "build-manifest.json").write_text(
        json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Built {exe} ({exe.stat().st_size} bytes), SHA256={digest}")


if __name__ == "__main__":
    main()
