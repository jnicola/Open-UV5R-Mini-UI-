# UI+ channel-name and supporting fonts

**Historical fork notes.** Since the 2026-12-28 integration, the UI+ fonts are built in upstream. `ENABLE_UI_PLUS_FONT` is retired. Enable `ENABLE_CHANNEL_NAMES16=1` for extended names; see [CHANNEL-NAMES.md](CHANNEL-NAMES.md) for current font selection and scrolling.

An original, editable pixel font for community firmware builds. It lives in the repository and is excluded from
the default build. The font and renderer use the repository's [licence](../LICENSE.md). No external font was copied.

For firmware with upstream v1.0.25's font-upload feature, [uploadable `.fnt` versions](../assets/fonts/uploadable/README.md)
are available separately, with editable artwork, previews and an exporter. They do not require a firmware rebuild.

Each cell is **9 pixels wide × 12 pixels high**, including one blank column on the right and one blank row below.
The ink area is at most 8×11. Twelve characters occupy 108 pixels, leaving 20 pixels across the 128-pixel screen.
The glyph data occupies 704 bytes of read-only storage; the renderer adds code, but no static RAM.

The companion **6×6** font has a 5×5 ink area and one blank row/column. Its 64 glyphs add 320 read-only bytes.
Compared with the existing 6×8 font, its cells are 25% shorter and keep the six-pixel advance. NAME + FREQ uses it
for the channel/zone header, frequency and status indicators so the 9×12 name dominates. Header and frequency
use plain muted gray text; status indicators use compact rounded badges in their information colors.

## Use it

Add `ENABLE_UI_PLUS_FONT=1` to your usual build command:

```sh
make ENABLE_UI_PLUS_FONT=1 TOOLCHAIN=/path/to/pi32v2-llvm/bin
```

This enables one-line rendering for 10–12-character names on the main screen. Shorter names and frequency displays
keep their current font in the original display modes. In **NAME + FREQ**, all names use 9×12 and the full frequency
appears underneath in 6×6. UI+ stores up to 16 characters; names beyond 12 scroll on the selected side ([details](CHANNEL-NAMES.md)). The original two-line layout remains
available by building with the switch off. The new font is system-only; the boot/update core uses its existing font.

Other system screens can use the shared renderer when the build switch is enabled:

```c
#include "ui/font9x12.h"
UI_PrintString9x12("NORTH COUNTY", 10, 30, COLOR_TEXT, COLOR_BG);
```

The companion renderer is `UI_PrintString6x6` in `ui/font6x6.h`, with the same arguments.

For an optional rounded perimeter, use `UI_PrintBadge6x6` instead. It draws the same text inside a filled badge
7 pixels high and `6 * characters + 3` pixels wide, with rounded corner pixels. Text, fill and surrounding colors
are separate arguments. It returns the badge's right edge without a gap; an empty label or one that cannot fit
fully on screen draws nothing. This is a per-call drawing choice, not a new radio setting.

```c
#include "ui/font6x6.h"
UI_PrintString6x6("146.52000", 10, 40, COLOR_DIM, COLOR_BG);  /* plain */
UI_PrintBadge6x6("FM", 2, 50, COLOR_BG, COLOR_INFO, COLOR_BG); /* rounded */
```

It paints foreground and background, stops before any cell would cross the screen edge, and returns the next x
coordinate. Callers clear or pad their own text area when replacing a longer string with a shorter one. This function
is not yet exported through the dynamically loaded app API.

The 64 glyphs cover ASCII space through underscore (0x20–0x5F): uppercase letters, digits and punctuation.
Lowercase displays as uppercase, matching the existing font. Unsupported bytes display as `?`; this is not a Unicode
renderer. Zero has a slash to distinguish it from O.

## Edit and preview

Edit [assets/fonts/ui-plus-9x12.txt](../assets/fonts/ui-plus-9x12.txt): each `@` hexadecimal code point has eleven rows
of eight pixels, `#` for ink and `.` for background. Spacing is added by the renderer. Keep all 64 glyphs present.
The compact font is [assets/fonts/ui-plus-6x6.txt](../assets/fonts/ui-plus-6x6.txt), with five rows of five pixels.
The generator below updates and checks both font tables.

```sh
python tools/mkfont9x12.py
python tools/mkfont9x12.py --check
python tests/ui_preview.py --font9x12
```

The last command runs the real C renderer against a simulated LCD and writes enlarged previews to
`build/ui-font9x12/`: `font_glyphs.png`, `font_compact.png`, `font_comparison.png`, `main_names_12.png`, and the regular screen examples.
Review these after changing a glyph. Community contributions can refine the letter shapes or add other optional
font assets; include metrics, provenance, licence and previews with each font.

## Validation

Local checks on 2026-12-10: original and optional-font UI previews passed, including bounds, spacing, fallback,
lowercase, single/dual layouts, receive-only icons, typed frequency entry, and partial versus full redraws.
NRF builds with the font off/on and NRFB with the font on plus debugging linked with every default feature enabled,
including the FM and Bluetooth SDK libraries, using the project's WebAssembly pi32v2 toolchain.

After merging upstream's keypad fix, NRF uses 214,676 bytes without the optional fonts and
216,308 with them and rounded badges; NRFB with the fonts and debugging uses 216,852 of 311,296 bytes.
The combined image has fixed module positions, so its file size
does not show this increase. These figures apply to this working tree based on `6c43763`, not every future build.

`make check` reached the existing macOS failure in `tests/appdata_host.py`: Apple Clang rejects the ELF section name
`.ram2.appdata` on Mach-O. The UI tests were run separately. Physical LCD readability and remote-screen behavior
still need a radio test; this font has not been flashed.
