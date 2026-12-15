# QUASI88 0.7.4 Simplified Chinese localization

This is an independent third-party localization of the Windows SDL2 build of
QUASI88 0.7.4.

The repository contains source code, localization tables, generation tools and
license notices only. It does **not** contain BIOS/ROM data, YM2608 sample data
or game disk images.

## Highlights

- 374 of 546 full-menu string slots localized; the remaining 172 are blanks,
  numbers, version strings, shortcut letters, arrows or symbols.
- Quick dialogs, shared file selection/viewer windows, toolbar labels, CPU help,
  display/about text and Win32 menu resources localized.
- File-count labels in the complete file selector correctly use UTF-8 without
  mixing with the CP932 filename code page.
- Chinese glyphs are generated from a GNU Unifont 16.0.04 subset and rendered
  through a new Q8TK glyph path; BIOS fonts are not modified.
- GUI-subsystem linking avoids an unnecessary console/PowerShell host window.

See [CHANGES.md](CHANGES.md), [UPSTREAM.md](UPSTREAM.md),
[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) and `LICENSES/`.

## Build

Use Visual Studio 2022 as described in `doc/build-win.txt`, or the portable Zig
build described in [README.md](README.md). SDL2 2.32.10 and Zig 0.15.2 are
external dependencies and are not committed to this repository.

## Legal

Multiple licenses apply. In particular, the MAME/XMAME license restricts
commercial redistribution and requires complete corresponding source for
modified binaries. The fmgen terms require attribution, free distribution,
modification disclosure and inclusion of its original notice.

This repository is not affiliated with or endorsed by NEC, Nihon Falcom,
Showzoh Fukunaga, the MAME team, cisc, SDL contributors or the GNU Unifont
project.
