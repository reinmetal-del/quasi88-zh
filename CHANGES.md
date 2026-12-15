# Modification declaration / 修改声明

This file identifies the changes made to QUASI88 0.7.4 in this repository.
It is intended to satisfy the modification-disclosure requirements of the
QUASI88, MAME and fmgen notices.

## Build and runtime

- Added `tools/build_zig.py` for reproducible Windows builds with Zig
  0.15.2 targeting `x86_64-windows-gnu`.
- Added Win32 resource compilation with `USE_SOUND` and `USE_FMGEN` defined.
- Explicitly links with the Windows GUI subsystem so direct launch does not
  create a console/PowerShell host window.
- Added the generated Chinese glyph module to `Makefile` and
  `visualc/QUASI88.vcxproj`.

## Chinese UI rendering

- Added `src/tk/zh_font.c` and `src/tk/zh_font.h`, containing a generated subset
  of GNU Unifont 16.0.04 16x16 bitmap glyphs.
- Extended Q8TK with `FONT_ZH_L` and `FONT_ZH_R` so Simplified Chinese
  characters outside the JIS mapping can be rendered without modifying BIOS
  files.
- Updated `q8tk-glib.c`, `menu-screen.c` and the screen menu drawing macro to
  consume the new glyph table.

## Q8TK full menu

- Corrected the extraction tool to recognize both `array[]` and fixed-length
  arrays such as `array[2]`.
- Inventory total: 546 string slots.
- Translated 374 language slots into Simplified Chinese.
- Retained 172 slots that are blanks, numbers, versions, frequencies,
  shortcut letters, arrows, full-width button letters or punctuation.
- Updated menu text in:
  - `src/ui/menu-top-message.h`
  - `src/ui/menu/menu-about-message.h`
  - `src/ui/menu/menu-common-message.h`
  - `src/ui/menu/menu-cpu-message.h`
  - `src/ui/menu/menu-disk-message.h`
  - `src/ui/menu/menu-graph-message.h`
  - `src/ui/menu/menu-key-message.h`
  - `src/ui/menu/menu-misc-message.h`
  - `src/ui/menu/menu-mouse-message.h`
  - `src/ui/menu/menu-reset-message.h`
  - `src/ui/menu/menu-tape-message.h`
  - `src/ui/menu/menu-volume-message.h`

## Quick dialogs and file selection

- Translated direct UI strings in the six `ask*-top.c` dialogs and the shared
  Q8TK file selection/viewer widgets.
- Fixed the complete file selector's file count encoding: the dynamic
  `N 个文件` label is set under UTF-8 and then restores the previous OS
  filename code page.
- Kept the `DIR = ` path prefix in ASCII so CP932 directory names are not
  mixed with UTF-8 text in the same label.
- Retained the ASCII `(No File)` placeholder in the tape filename entry
  because that entry uses the OS filename code page.
- Translated the `(none)` item in the key assignment selector.

## Toolbar

- Added `src/ui/toolbar_zh.c` and `src/ui/toolbar_zh.h`.
- Kept the original toolbar bitmap icons and button callbacks unchanged.
- Replaced 16 bitmap labels in normal, highlighted and disabled states by
  redrawing the label area at runtime.

## Win32 menu resource

- Localized 65 visible labels in `src/sysdepend/win32/quasi88.rc`; 42
  technical identifiers were retained.
- Added `#pragma code_page(65001)` for the UTF-8 resource source.
- Verified the compiled resource contains 107 labels and 14 separators.
- QUASI88 0.7.4 does not attach this native menu to its runtime window; the
  resource was localized without enabling dormant UI.

## Layout corrections

- Aligned the three `(-cpu 0)`, `(-cpu 1)` and `(-cpu 2)` options so each
  starts at display column 44.
- Translated the complete CPU help/documentation dialog and its OK button.
- Normalized all volume percentage row labels to 18 display cells so the
  percentage column, value column, arrows and slider tracks align.

## Menu language default fix

- Removed the automatic `menu_lang = MENU_ENGLISH` assignment when
  `N88KNJ1.ROM` is absent.
- The Chinese localization lives in the Japanese/second-language column and
  uses its own generated glyph table, so it does not need the Japanese kanji
  ROM to display the translated menu.
- With a normal default configuration the menu now remains Simplified Chinese
  even if the user has not supplied `N88KNJ1.ROM`; an explicit `-english`
  option can still select the original English column.

## No bundled proprietary data

This repository does not add or redistribute:

- NEC PC-8801 BIOS/ROM files;
- YM2608 ADPCM or rhythm sample data;
- Xanadu or any other game disk image;
- prebuilt runtime folders containing the above.

## Review status

The Chinese text has been checked by automated syntax/width checks and visual
UI tests. It has not received an independent native-speaker review or a
Visual Studio 2022 build verification in the development environment.
