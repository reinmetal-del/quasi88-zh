# Upstream and source provenance

## Base project

- Project: QUASI88
- Version: 0.7.4
- Port: Windows SDL2
- Author: Showzoh Fukunaga
- Upstream project page: <https://www.eonet.ne.jp/~showtime/quasi88/>
- Build instructions from upstream: `doc/build-win.txt`

The base source used for this localization was the QUASI88 0.7.4 source
release. Its copyright and disclaimer are preserved in source headers and in
`LICENSES/QUASI88-BSD-3-Clause.txt`.

## Relationship to upstream

This repository is an independent third-party localization modification. It
is not affiliated with or endorsed by:

- Showzoh Fukunaga or the QUASI88 project;
- NEC Corporation;
- Nihon Falcom Corporation;
- the MAME team, cisc, SDL contributors or the GNU Unifont project.

## Included source

The repository contains the complete source used to build the localized
QUASI88 executable, including the modified C/C++ files, Win32 resource script,
build configuration, localization tools and translation tables. It does not
contain BIOS files, sound ROM data or game disk images.

## External build inputs

The CI or developer must additionally obtain:

- SDL2 2.32.10 development libraries;
- Zig 0.15.2 for the portable GNU-target build, or Visual Studio 2022 with the
  Visual C++ toolset;
- GNU Unifont 16.0.04 `unifont_all-16.0.04.hex.gz` only when regenerating the
  Chinese glyph table.

Those external packages are not committed to this repository.
