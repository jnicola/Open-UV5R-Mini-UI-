# Display choices

**Historical fork notes.** Since the 2026-12-28 integration, use [NAME-FREQUENCY.md](NAME-FREQUENCY.md) and [CHANNEL-NAMES.md](CHANNEL-NAMES.md). The UI+ fonts are built in upstream; `ENABLE_UI_PLUS_FONT` is retired. Display-mode storage now uses upstream's compatible private record, not stock display value 3.

Initial UI-plus working state on branch `UI-plus-main`. Enable the optional fonts with `ENABLE_UI_PLUS_FONT=1`
to reproduce these host-rendered previews:

![Name and frequency, dual-channel layout](screenshots/ui_plus_main_name_freq.png)

[Single-channel preview](screenshots/ui_plus_main_name_freq_single.png)

Under **MENU → SYSTEM → SHOW A AS / SHOW B AS**, each side has these choices:

| Choice | Display |
| --- | --- |
| NAME | Existing name layout, including its current secondary header information. |
| CH # | Existing large channel number. |
| FREQ | Existing large frequency. |
| NAME + FREQ | Full channel name on one row, full receive frequency immediately below it; channel number and zone remain in the header. |

NAME + FREQ uses the optional UI+ 9×12 font for names when built with `ENABLE_UI_PLUS_FONT=1`. Without that asset,
names use the existing 6×8 font on one line. UI+ names now hold 16 characters; the 9×12 layout scrolls names beyond 12 on the selected side ([details](CHANNEL-NAMES.md)). With UI+ fonts enabled, the header,
frequency and status indicators use a compact 6×6 font; header/frequency are plain muted gray, and status indicators
have rounded badges 7 pixels high. Without UI+ fonts, these details use the existing 6×8 font and 9-pixel badges.
The frequency keeps all five decimal places (for example `446.00625`). Empty names show `CH-001` in the name row. VFO mode retains its
normal frequency display. The selection is independent for A/B and works in single and dual VFO layouts.

The saved bytes retain their existing meanings: 0 = Name, 1 = Freq, 2 = CH #; 3 adds Name + Freq. Only the menu
order swaps 1 and 2. The radio menu, connected settings API and codeplug editor use the same visible order.
Older firmware/programmers may not recognize value 3. No settings migration is needed for existing values.

Host checks cover menu-to-storage mapping, A/B selection, name/frequency formatting, zones, unnamed channels,
settings save/reload, codeplug settings, and partial/full redraws when switching layouts, typing, receiving or
transmitting. NRF builds with/without the font and NRFB with the font plus debugging linked with all default
features, including FM/Bluetooth libraries. `make check` remains blocked by the existing macOS ELF-section error
in `appdata_host`; the display, settings, codeplug and preview tests passed separately. Build `3ad376b-ui-plus` was flashed on an NRF radio (original V0.27 / hardware V1.7); runtime queries confirmed
the build ID and both four-choice display lists. Physical LCD review and display-mode behavior remain pending.

Previews: run `python tests/ui_preview.py --font9x12`; see `build/ui-font9x12/main_name_freq.png` and
`main_name_freq_single.png`. Run without the flag to check the fallback font.

## Daylight readability

The unselected channel uses RGB 148/153/163 for its name or frequency, label, side marker and status tags.
The selected channel retains white main text and its blue selection marker. RX/TX colors retain precedence.
This improves text contrast; it does not change backlight output. BACKLIGHT controls its timeout only.
Host UI previews pass. NRF build `ui-plus-day-fb397423` was flashed and its runtime identity verified on
2026-12-12; visibility in direct sunlight still needs a radio check.
