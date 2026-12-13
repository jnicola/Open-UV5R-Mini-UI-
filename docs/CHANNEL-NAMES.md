# UI+ channel names

Channel names hold up to 16 printable ASCII characters. Edit them on the radio under CHANNEL → CH NAME,
through connected settings, or in this repository's codeplug editor. Radio names and zone names remain 12 characters.
The optional 9×12 font uses a 113-pixel window: 12 complete characters plus five pixels of the next.
Names longer than 12 wait three seconds, then advance one character every 350 ms. The final partial step
shows the last 12 complete characters with part of the preceding character. That position stays for three
seconds, then the name jumps to the beginning and remains there. It does not repeat. The inactive side stays
at the beginning, and names of 12 characters or fewer never scroll.
Selecting a different channel or side restarts the scroll. Scanning, transmitting and frequency entry reset it.
This works in NAME and NAME + FREQ, in single- and dual-channel layouts. Without UI+ fonts, the existing two-line
small-font layout fits all 16 characters without scrolling.

## Compatibility and storage

Stock records remain 32 bytes with 12 ASCII name bytes. `Channel_t` remains 36 bytes, preserving the existing app
ABI. Legacy apps and CHIRP see the first 12 characters. UI+ reads a separate extension for the remaining four.
A legacy edit to the stock name or RX frequency invalidates that extension. Legacy tools cannot carry the extra
characters when moving channels or exporting their images; use the UI+ editor or its version-2 backup for that.
Version-1 backups still import with no suffixes. CSV import rejects names longer than 16 instead of truncating them.

The extension occupies two previously blank sectors at external flash `0xBE000–0xBFFFF`, inside the blank range
recorded in [RE-NOTES](RE-NOTES.md). There are 999 eight-byte records: four zero-padded ASCII suffix bytes followed
by a little-endian CRC32. The CRC starts at `0x55494E31`, uses reflected polynomial `0xEDB88320` and final XOR
`0xFFFFFFFF`, and covers the stock record's four RX bytes, its twelve name bytes, then the four suffix bytes.
An invalid checksum, suffix or stock prefix falls back to the stock name. Changes to power, tones or scan status
keep the suffix; the firmware rebinds it when saving a changed RX frequency with the same name. Deletion clears it.
The stock channel and suffix are separate writes, not a transaction; interruption can lose the extended name.

The existing channel sector buffer is reused. The external-flash driver allows exactly these two additional
sectors. Calibration, physical zone extensions, stock fonts, the boot picture, app storage and patch staging
are outside this allocation. No core, loader or SoC flash layout change is needed.

Programming advertises `UIN1` in a read-only four-byte response at `0x9044`. Virtual clone addresses
`0xD000–0xEFFF` map to the extension; they never write those physical addresses. The UI+ editor checks this
capability before any writes in an upload containing long-name changes, and refuses older firmware.

## Validation

Host checks cover the 16-character limit, 12-character app ABI, rename/delete/reload, first/last slots and sector
boundaries, failed writes, CRC damage, C/JavaScript interoperability, CSV/backup/sort/compact operations,
legacy-firmware refusal, real programming-protocol mapping over simulated cable and Bluetooth links, and
pixel comparisons of scrolling and reset behavior. The flash fence test includes the new boundaries and still
rejects all calibration writes. NRF font-off/font-on and NRFB debug builds retain all default features and SDK libraries.
The NRF build has been flashed and booted; the connected CH NAME editor reports a 16-character limit.
Long-name persistence and physical scrolling/readability still need a radio test.

Local build `ui-plus-names-e99d1b40`: NRF system 217,732 / 311,296 bytes (93,564 free), NRFB debug
218,276 bytes (93,020 free). The NRF container passed its CRC, pinned-loader, stock-byte and app-window checks.
The build manifest and checked package are under `build/ui-plus-long-names-*`; the NRF package was flashed successfully on 2026-12-10.
The full host suite still has the pre-existing macOS ELF-section incompatibility; focused tests above passed.

The one-pass scrolling revision `ui-plus-once-b1e23865` was flashed and boot-verified on NRF on 2026-12-10.
Its system is 217,780 bytes (93,516 free); NRFB debug is 218,324 bytes (92,972 free), with no features disabled.
The 57,600-baud loader transfer completed in 403.97 seconds, about 12% less time than the previous 38,400-baud
run. The 19,200-baud app stage and packet pacing were unchanged. Host pixel tests cover both clipped edges,
three-second holds, the one-pass reset, all 13–16-character lengths and screen transitions; physical timing
and readability still need the operator's review. Evidence is under `build/ui-plus-one-pass-*`.
