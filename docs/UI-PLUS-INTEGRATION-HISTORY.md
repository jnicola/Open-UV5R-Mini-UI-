# Historical UI+ integration notes

Snapshot of the fork documentation before the 2026-12-28 integration. For current behavior and storage semantics, see [CHANNEL-NAMES.md](CHANNEL-NAMES.md).

# Optional 16-character channel names

Enable **16-character channel names** under **Programming and memory** in the web builder, or build with
`make ENABLE_CHANNEL_NAMES16=1`. The default is off: 12-character names, no `UIN1` capability, no virtual
suffix window and no suffix-sector writes. Turning it off preserves the suffix sectors; restoring the option
can recover names whose stock prefix and RX bytes still match. A legacy edit can invalidate them.
This option is independent of `ENABLE_UI_PLUS_FONT` and includes the 9×12 name font. An uploaded font is optional because the same font is bundled as a fallback.

With the option on, edit up to 16 printable ASCII characters in CHANNEL → CH NAME, through connected settings,
or through this repository's capable CPS. Radio and zone names remain 12 characters. Existing apps and CHIRP
continue to see the 12-character prefix; the stock record and app ABI are unchanged.

The option always uses **one 9×12 line with scrolling, never wrapped channel names**. It brings the 9×12
font into the build independently of the other UI+ changes. Optionally upload
`assets/fonts/uploadable/ui-plus-9x12.fnt` to either available font slot and select it for **NAME**; a selected
valid 9×12 slot takes priority. An empty, corrupt or differently sized slot uses the bundled 9×12 font instead.
The 2,048-byte slot holds font glyphs, not channel suffixes; 1,184 bytes contain this font's header and glyphs.
Leave SYSTEM on its current font: the 9×12 font is too large for that role, and 6×6 is not required.
Selecting NAME's built-in font again keeps the same single-line presentation and does not delete suffixes.

This applies in NAME and NAME + FREQ, in single and dual layouts, including short channel names.
The active overflowing name waits three seconds, advances one 9-pixel cell every 350 ms (clipping partial
edge glyphs), holds at the end for three seconds, then returns to the beginning without repeating.
The available width accounts for the receive-only icon. Names that fit and the inactive side stay still.
Selection, layout, font reload, scanning, transmission and frequency entry reset it. The legacy wrapped
layout remains available only in builds with the 16-character option disabled.

## Compatibility and storage

Upstream maintainer feedback, supplied by the user on 2026-12-12, recommends keeping the stock record and
`Channel_t` unchanged and storing the extra four characters separately. UI+ already follows this design.
This remains a fork feature: upstream's inclusion of our fonts does not imply support for 16-character names.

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
An erase/rewrite affects a whole 4 KB sector, so an interruption can damage multiple suffix records in that
sector. CRC validation detects invalid records; it does not provide atomic writes or recovery. Also, a legacy
tool can leave a suffix behind: restoring exactly the same RX bytes and 12-byte prefix in that slot can make
the old suffix valid again. The CRC binds content, not a unique channel identity or edit generation.

The existing channel sector buffer is reused. The external-flash driver allows exactly these two additional
sectors. Calibration, physical zone extensions, stock fonts, the boot picture, app storage and patch staging
are outside this allocation. No core, loader or SoC flash layout change is needed.

Programming advertises `UIN1` in a read-only four-byte response at `0x9044`. Virtual clone addresses
`0xD000–0xEFFF` map to the extension; they never write those physical addresses. The UI+ editor checks this
capability before any writes in an upload containing long-name changes, and refuses older firmware.

## Maintenance contract

| Boundary | Preserve in UI+ |
| --- | --- |
| Stock channel record | Exactly 32 bytes; name bytes 20–31 remain the 12-byte prefix. Do not repurpose other fields for the suffix. |
| Installed-app ABI | `Channel_t.name[13]`, total size 36 bytes, and every offset checked by `src/module/abi.h`. Existing apps receive at most 12 characters. Any future full-name app API must be a separate compatible addition. |
| Full-name buffers | 17 bytes including the terminator. Review the editor, A/B cached names, main-screen text, remote settings and both display layouts. Radio and zone names remain 12 characters; do not globally replace every 12/13 limit. |
| Physical storage | Reserve `[0x0BE000, 0x0C0000)` for UI+ suffixes: two aligned 4 KB sectors, 8,192 bytes, of which 7,992 hold 999 eight-byte records. |
| Protected/other allocations | No overlap with calibration, stock resources, themes, zones, boot picture, uploaded fonts, patch staging or apps. Compare actual current definitions and write paths, not only historical dumps. |
| Wire format | `UIN1` at read-only clone address `0x9044`; virtual `[0xD000, 0xF000)` maps to the suffix sectors. Never treat the virtual range as permission to write those physical addresses. |
| Editor and backups | Gate extension writes on capability; retain suffixes across CSV, sorting, moves, deletion and version-2 backups. Stock/CHIRP/upstream-only exports are not full long-name backups. |
| Format changes | Moving sectors or changing record/checksum/capability semantics requires an explicit migration and editor compatibility plan. Do not silently reuse the allocation. |

Blank space was observed in particular radio dumps, not established for every hardware/stock-firmware variant.
Before supporting another variant, verify its layout and the proposed sectors' contents. The green NRF's
successful boot does not establish suitability for the black radio or every NRFB.

## Upstream merge checklist

Use this checklist for each upstream integration; record the compared commit and results in `testing.md`.

- [ ] Compare upstream's flash definitions and all new erase/write users with the reserved suffix range above.
      Stop the integration if an allocation overlaps; design a migration before using the new firmware.
      A clean Git merge or successful link does not establish storage compatibility.
- [ ] Check `channels.h`, `abi.h`, channel encode/decode/save/delete and app interfaces for layout or semantic
      changes. Preserve the stock record and existing ABI assertions.
- [ ] Review name editor limits, main-screen buffers, A/B state copies, remote settings, font selection and
      scrolling. Keep name retrieval compatible with old apps; inspect both UI+ font-on and font-off layouts.
- [ ] Review the firmware programming capability/mapping and each supported editor's long-name handling.
      Check channel moves, backups, legacy writes and firmware downgrade behavior. A downgrade sees the
      12-character prefix; preservation of the suffix sectors by another firmware is not guaranteed.
- [ ] Run the focused checks below. Build NRF and NRFB debug with default features and SDK libraries present;
      check program space and RAM separately. Record platform-blocked checks explicitly.
- [ ] Before distributing a newly supported variant, validate its storage layout. Record hardware persistence,
      scrolling and editor round trips separately from host tests and firmware boot/identity verification.

Focused checks (from the firmware repository, using the configured Python and Node executables):

```sh
python tests/channel_names_host.py
python tests/channel_names_program_host.py
python tests/extflash_fence_host.py
python tests/extflash_map_host.py
python tests/abi_host.py
python tests/display_host.py
python tests/ui_preview.py
python tests/ui_preview.py --font9x12
node tests/cps_host.mjs
```

`tests/extflash_map_host.py` discovers every declared allocation in `src/driver/extflash_map.h` and checks
alignment, device bounds and every pair for overlap, including calibration and stock-resource ranges.
Compile-time assertions also guard the suffix capacity and stock-resource/picture boundaries. The map header
is covered by the repository's protected-path review. New layouts still require source and hardware review.
Simulated interrupted sector programming verifies CRC fallback and preservation of the stock prefix; it does
not make the storage atomic. The legacy exact-prefix/RX restoration test demonstrates stale suffix revival.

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

Upstream 1.0.26 (`e89fffe`) was integrated into `UI-plus-main` on 2026-12-17. The manual
allocation review found no overlap with the suffix sectors. Name storage, programming,
CPS and both display layouts pass their host checks; NRF and NRFB debug builds link with
all default features and SDK libraries. The NRF package is
`build/catchup-1.0.26/UI-plus-1.0.26-NRF.ufw`, build `ui-plus-1.0.26-a6d975a3`.
Boot, update entry and the expanded app-storage API pass actual-image emulator checks.
This package was flashed to the green NRF on 2026-12-17 and answered with its expected build
identity. Further cable queries timed out, so postflash name comparison remains pending.
See `testing.md` for evidence and pending radio checks.


Final single-line revision `ui-names16-bb1f9bb7` was installed and cold-start tested on the connected NRF.
The 16-character option now always includes 9×12 single-line scrolling; empty/corrupt/wrong-sized optional
slots use the bundled font, with no wrapping. The actual 9×12 asset was installed into NAME slot 1,
read back exactly and retained after power cycling; SYSTEM and slot 2 were unchanged. All six codeplug
areas, including 249 channels and 166 extended names, matched before/after; installed apps matched too.
The operator confirmed correct one-pass scrolling with no wrapping. NRF/NRFB debug builds and host tests
pass. The complete option costs +1,840 B system and +32 B static RAM in paired builds without other UI+
changes. NRFB has no hardware test here. Evidence: `build/names16-nowrap/final-verification.json`.


## Current upstream integration, 2026-12-19

Integrated upstream `917c2de` on UI-plus-main. Review of all intervening allocations,
channel/programming interfaces and write paths found no change to the suffix range,
stock record or installed-app channel ABI. All original local refinements were
preserved; the pre-integration patch and file archive are retained outside Git.

The complete Linux host recipe passes. Both display previews and the actual CHIRP
long-name upload test pass. CHIRP commit 02f134126cf2967766882ff86f07f20a8f3b66e3
was used unchanged over cable, Bluetooth and cable in a Bluetooth-enabled build.
It preserves matching tails, ignores mismatched tails after legacy moves/edits,
and does not write suffix storage. Legacy tools still cannot move all 16 characters.

Candidate `uiplus19-5048a248` has both ENABLE_CHANNEL_NAMES16 and ENABLE_UI_PLUS_FONT
on. NRF system: 230,424 / 311,296 bytes (80,872 free); NRFB: 230,856 bytes
(80,440 free), with debug/default features and SDK libraries. NRF boot and held-key
update entry pass in the actual-image emulator; installer/container checks pass.
The core ELF matches current upstream on both variants. The exact candidate has
not been installed on hardware. Artifacts: `build/ui-plus-current/`.

The separate upstream contributions are `optional-channel-names16` and
`optional-name-frequency`, both based on 917c2de. They exclude personalized startup
artwork and unrelated fork history. The NAME + FREQ contribution retains upstream's
existing menu order and existing-mode/scan typography; those presentation preferences
remain available in the combined UI+ fork.
