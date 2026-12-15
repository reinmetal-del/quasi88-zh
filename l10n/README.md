# Localization data

- `ui-catalog.json`: complete 546-slot baseline inventory.
- `zh-CN.prototype.json`: initial verified menu translations.
- `full-zh-batch1.json` ... `full-zh-batch6.json`: incremental full-menu
  translations keyed by exact Japanese source.
- `ui-zh-CN.full.catalog.json`: resolved complete catalog with stable IDs and
  final targets.
- `quick-ui-catalog.json` / `quick-zh-CN.json`: direct quick-dialog and file
  selector strings.
- `toolbar-zh-CN.json`: localized toolbar labels.
- `win32-menu-catalog.json` / `win32-menu-zh-CN.json`: Win32 MENU resource
  labels.
- `remaining-direct-zh.json`: About/key direct strings and CPU help OK label.
- `cpu-help-zh.json`: complete CPU help dialog text used to generate glyphs.

Keep the stable IDs unchanged when updating translations. Preserve printf
placeholders, control characters and fixed display widths.
