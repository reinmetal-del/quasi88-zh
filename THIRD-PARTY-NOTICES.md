# Third-party notices

This repository is a modified localization build of QUASI88 0.7.4. No single
license applies to every component. The original notices are kept intact in
`LICENSES/`.

## QUASI88

- Component: QUASI88 PC-8801 emulator, Windows SDL2 port
- Copyright: Showzoh Fukunaga
- License: Revised BSD / BSD 3-Clause
- Local notice: `LICENSES/QUASI88-BSD-3-Clause.txt`
- Original project page: <https://www.eonet.ne.jp/~showtime/quasi88/>

## MAME / XMAME sound output

- Component: MAME/XMAME-derived sound output inside QUASI88
- Copyright: 1997-2007 Nicola Salmoria and the MAME team
- License: `LICENSES/MAME/license.txt`
- Important conditions:
  - redistribution may not be sold or used in a commercial product/activity;
  - modified redistributions must include the complete corresponding source,
    including all components used by the binary;
  - the copyright notice and conditions must be reproduced.

## fmgen

- Component: FM sound generator
- Copyright: cisc, 1998, 2003
- Unmodified notice: `LICENSES/fmgen/readme.txt`
- Important conditions:
  - retain attribution and copyright;
  - distribute as free software;
  - clearly identify modifications;
  - include the original readme without modification.

## SDL2

- Component: SDL2 2.32.x runtime and build dependency
- Copyright: Sam Lantinga and contributors
- License: zlib-style license in `LICENSES/SDL2/LICENSE.txt`
- When distributing SDL2.dll, include `LICENSES/SDL2/LICENSE.txt` and
  `LICENSES/SDL2/README-SDL.txt`.

## GNU Unifont glyph subset

- Component: generated 16x16 bitmap subset used by `src/tk/zh_font.c`
- Source version: GNU Unifont 16.0.04
- License: dual-licensed under SIL OFL 1.1 and GPL 2+ with the font embedding
  exception; this repository uses the OFL 1.1 option.
- Files: `LICENSES/UNIFONT-OFL-1.1.txt`, `LICENSES/NOTICE-UNIFONT.txt`

## Other bundled assets

The license notices for the embedded icons and fonts are preserved in
`LICENSES/icooon-mono.txt` and `LICENSES/shinonome.txt`.

## ROMs, BIOS files and games

This repository does not contain NEC PC-8801 BIOS/ROM files, YM2608 sample
data, or any game disk images. Users must obtain those materials legally and
separately.
