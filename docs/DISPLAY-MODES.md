# Display choices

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
names use the existing 6×8 font on one line. Both fit all 12 stored characters. With UI+ fonts enabled, the header,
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
in `appdata_host`; the display, settings, codeplug and preview tests passed separately. These changes have not
been flashed or tested on a physical LCD.

Previews: run `python tests/ui_preview.py --font9x12`; see `build/ui-font9x12/main_name_freq.png` and
`main_name_freq_single.png`. Run without the flag to check the fallback font.
