# QUASI88 0.7.4 简体中文化修改版

这是对 **QUASI88 0.7.4（Windows SDL2 版）** 的独立第三方简体中文化修改版。

本仓库只发布源码、翻译资源、生成工具和许可证，**不包含 BIOS、ROM、YM2608 采样或任何游戏磁盘镜像**。

## 当前汉化范围

- Q8TK 完整菜单：546 个物理字符串槽位中，374 个语言槽位已替换为简体中文；其余 172 个为空白、数字、版本号、频率、快捷键字母、箭头或符号。
- 快捷确认、退出、重置、加速、磁盘选择、状态文件、打开文件窗口及共用文件选择/查看器已汉化。
- 工具栏 16 个位图标签已汉化，保留原图标和按钮回调。
- 显示页字体名称、关于页系统消息、CPU 说明窗口、音量页面布局均已处理。
- Win32 原生菜单资源完成中文化；0.7.4 本身不会把该休眠菜单挂到窗口。
- “磁盘 → 装入”完整文件选择器的文件计数已修复，例如正确显示 `4 个文件`。
- 中文字符来自 GNU Unifont 16.0.04 的 16×16 位图子集，不修改 BIOS 字库。

详细修改见 [CHANGES.md](CHANGES.md)，上游来源见 [UPSTREAM.md](UPSTREAM.md)。

## 你需要自行准备的文件

本仓库不提供版权数据。请自行准备合法取得的：

- 除 QUASI88 主程序外，还需 SDL2 运行时 `SDL2.dll`。
- NEC PC-8801 BIOS/ROM，例如 `N88.ROM`、`N88EXT0.ROM`～`N88EXT3.ROM`、`N88SUB.ROM`、`N88N.ROM`、汉字 ROM 等。
- 你想运行的游戏磁盘镜像，例如 `.d88` 文件。

推荐目录：

```text
QUASI88.exe
SDL2.dll
QUASI88.ini
KEYCONF.ini
TOUCHKEY.ini
ROM/     ← 自行放入 BIOS/ROM
DISK/    ← 自行放入游戏镜像
TAPE/
SNAP/
STATE/
INI/
```

直接双击 `QUASI88.exe`，不需要通过 PowerShell 启动脚本。

## 从源码构建

### 方式一：Visual Studio 2022

构建步骤与上游一致，见 `doc/build-win.txt`：

1. 下载 SDL2 2.32.10 Visual C++ 开发包。
2. 把 `include` 和 `lib` 放入 `visualc/SDL2/`。
3. 打开 `visualc/QUASI88.sln`。
4. 构建 `quasi88` 项目。
5. 将 SDL2 的 `SDL2.dll` 放到生成的 EXE 旁边。

### 方式二：便携 Zig 工具链

测试构建使用 Zig 0.15.2 和 SDL2 2.32.10 MinGW x64 开发包：

```powershell
python -X utf8 tools/build_zig.py . build `
  --zig C:\path\to\zig.exe `
  --sdl-root C:\path\to\SDL2-2.32.10\x86_64-w64-mingw32 `
  --resource src\sysdepend\win32\quasi88.rc `
  --jobs 8
```

输出为 `build/QUASI88.exe`。复制 SDL2 开发包中的 `bin/SDL2.dll` 到 EXE 旁即可。

工具链下载包不提交到仓库，`.gitignore` 已排除它们。

## 重新生成或扩展翻译

翻译表和工具位于：

- `l10n/`：原日文目录、中文补丁、字模来源文本和合并目录。
- `tools/ui_l10n.py`：完整菜单字符串抽取与回填。
- `tools/quick_l10n.py`：快捷窗口直接字符串抽取与回填。
- `tools/win32_menu_l10n.py`：Win32 菜单资源替换。
- `tools/resolve_full_catalog.py`：合并分页翻译表。
- `tools/make_zh_font.py`：从 GNU Unifont `.hex` 生成 `src/tk/zh_font.c`。

重新生成字模前，需要另行取得 GNU Unifont 16.0.04 的
`unifont_all-16.0.04.hex.gz`：

```powershell
python -X utf8 tools/make_zh_font.py `
  l10n/ui-zh-CN.full.catalog.json `
  C:\path\to\unifont_all-16.0.04.hex.gz `
  src/tk/zh_font.h `
  src/tk/zh_font.c `
  --targets l10n/quick-zh-CN.json `
  --targets l10n/toolbar-zh-CN.json `
  --targets l10n/remaining-direct-zh.json `
  --targets l10n/cpu-help-zh.json
```

完整菜单重建流程：

```powershell
python -X utf8 tools/resolve_full_catalog.py `
  --catalog l10n/ui-catalog.json `
  --prototype l10n/zh-CN.prototype.json `
  --batch l10n/full-zh-batch1.json `
  --batch l10n/full-zh-batch2.json `
  --batch l10n/full-zh-batch3.json `
  --batch l10n/full-zh-batch4.json `
  --batch l10n/full-zh-batch5.json `
  --batch l10n/full-zh-batch6.json `
  --output l10n/ui-zh-CN.full.catalog.json
```

## 编码注意事项

- C/C++ 源码是 UTF-8（无 BOM）。
- `visualc/KEYCONF.ini`、`QUASI88.ini` 和 `TOUCHKEY.ini` 示例是 CP932/Shift-JIS，`.gitattributes` 已关闭这些文件的文本转换。
- 完整文件选择器的动态计数标签使用 UTF-8；系统文件名仍按 Windows 文件名字码显示。

## 许可证

本项目包含多个许可证不同的组件，**不是单一 MIT 项目**：

- QUASI88：BSD 3-Clause 风格的原始许可证；
- MAME/XMAME：非商业条款，修改版二进制需提供完整对应源码；
- fmgen：保留署名、免费分发、注明修改并附带原说明；
- SDL2：zlib 风格许可证；
- GNU Unifont：SIL OFL 1.1。

完整说明见 [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) 和 `LICENSES/`。

发布预编译 EXE 时，请同时附带完整对应源码、所有许可证和 `SDL2.dll` 的许可文件，并确保不包含 BIOS 或游戏镜像。
