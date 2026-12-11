# UV-5R Mini UI fork TODO

This fork builds on [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).
Our public repository is [jnicola/Open-UV5R-Mini-UI-](https://github.com/jnicola/Open-UV5R-Mini-UI-).
Keep changes focused, preserve upstream attribution and licensing, and incorporate upstream fixes regularly.

## Repository setup

- [x] Create a local checkout and `custom-ui` branch.
- [x] Create `UI-plus-main` for the initial UI-plus working state.
- [x] Configure our fork as `origin`, the original project as `upstream`, and default pushes to our fork.
- [x] Verify our fork and local branch match upstream at setup: `6c43763f37ca41e64d0cad51f21c567128198aed`.
- [ ] Publish our changes in focused commits with validation notes.
- [ ] Check upstream before each development batch, particularly for button fixes.
- [ ] Identify changes suitable for contributing upstream; coordinate pull requests with the owner.

## First build and radio baseline

- [x] Identify the first target: NRF, original V0.27, hardware V1.7, initially running MM9PDY (user confirmed 2026-12-10; exact MM9PDY release unknown).
- [x] Confirm the target responds through `/dev/cu.usbserial-130` (Prolific 067b:2303); USB reconnection restored communication.
- [x] Resolve backup preference: user explicitly chose to proceed without a backup for this test radio (2026-12-10).
- [ ] Record the recovery route available for this radio.
- [x] Set up a local build on this Mac using upstream's WebAssembly pi32v2 compiler, SDK libraries, portable Node and project-local pyserial.
- [x] Obtain the matching NRF/V0.27 stock container and loader patch; verify their pinned hashes and keep vendor files untracked.
- [x] Build the unchanged upstream baseline from the recorded commit, with all default features included.
- [x] Pass NRF container, CRC, loader, write-area and unchanged-stock-byte checks, zone host tests, and simulated cable-flash/readback checks.
- [x] Record compiler, dependency hashes, build options and image SHA-256 in `build/baseline-build.json` and `build/dependency-manifest.json`.
- [ ] Resolve macOS host-test portability: `make check`, `radio_host.py` and `update_host.py` stop at ELF-style section attributes rejected by Apple Clang. Do not report the full suite as passing.
- [x] Flash the matching baseline to the identified radio; loader reported success on 2026-12-10.
- [x] Verify startup and build identity over the cable: `!ping` matched `6c43763-web-9269a36c-c5e5edf`; `!state` and `!screen` reported the main screen in receive mode.
- [ ] Verify channel/settings retention, buttons, actual RF reception, zones and scanning on hardware.

Baseline prepared on 2026-12-10 from the unchanged source commit above:

- Build ID: `6c43763-web-9269a36c-c5e5edf`.
- Image: `build/open-uv5r-mini-nrf-v0.27-baseline.ufw` (520,704 bytes).
- SHA-256: `5f218d483b9d5f54f5f4e4d29bb8a98fc2eef2a5a3ab6729bb3f3868ac4f4773`.
- Simulated flash matches the image byte for byte. This simulates the update protocol and flash, not execution of the firmware on the CPU.
- The complete host suite remains blocked by the Mac compiler issue above. Hardware flash and startup are verified; RF and feature behavior remain to be tested.

The user has two different radio variants. Only the NRF/V0.27/hardware V1.7 unit is the current target;
the other radio remains unidentified. Backup was declined explicitly.

First hardware attempt (2026-12-10): user confirmed the target connected and showing UPDATE. The only USB serial
adapter was `/dev/cu.usbserial-130` (Prolific 067b:2303). All image checks passed, but the updater received no bytes
in response to its pings at supported rates. It stopped before sending firmware or erasing anything. User was asked
to reseat the two-pin plug and restart update mode before retrying. Evidence: `build/baseline-hardware-flash.json`
and `build/flash-logs/flash-20261210-174614.log`. No successful hardware flash or startup verification yet.

Follow-up ping-only diagnostics: opening the port with control lines set before open, testing all four DTR/RTS
combinations at 9600 and other supported rates, produced only zero bytes (roughly 49–52 KB per case) and no valid
pong. Evidence: `build/update-link-probe.json`. macOS 26.7.3 binds the cable to `AppleUSBPLCOM`.
The protocol and normal low-control-line settings agree with Codeplug Studio's firmware documentation.
A [reported AppleUSBPLCOM/Web Serial issue](https://bugzilla.mozilla.org/show_bug.cgi?id=2098038) describes a stuck
adapter requiring USB reconnection; this is a hypothesis, not a confirmed diagnosis for our cable. Requested a USB-end
disconnect/reconnect before a fixed-9600 ping. No image bytes or erase commands were sent during these diagnostics.

Successful retry (2026-12-10): after unplugging/reconnecting the USB end, the fixed-9600 probe received the valid
pong `aa55010001a582`. Flashed the same verified NRF image at 9600 for the app stage and 19200 for the loader.
The loader reached 100% and returned success. Read-only runtime queries then returned the exact expected build ID
and the MAIN screen at 144.925 MHz in RX/memory mode, with CH-001 displayed on A and B. This verifies startup and
runtime identity, not a complete hardware flash readback or RF performance. No backup or before/after settings
comparison was performed, per the user's preference. Evidence: `build/baseline-hardware-flash.json`,
`build/baseline-runtime-verification.json`, and `build/flash-logs/flash-20261210-175152.log`.
The first failed result is retained in `build/baseline-hardware-flash-attempt1.json`.

## Display improvements

- [x] Add a selectable Channel + Frequency mode with channel name, channel number and frequency visible together (host-tested).
- [x] Keep the zone name visible without replacing the frequency (host-tested).
- [x] Add optional original 9×12 and 6×6 fonts, compact rounded badges and the reviewed line spacing.
- [ ] Add an optional layout with a larger selected A/B channel panel and a compact secondary panel.
- [ ] Follow the selected primary side when resizing; incoming traffic alone should not rearrange the display.
- [ ] Review which status details to keep, reduce or hide on the 128 × 128 display.
- [x] Handle 12-character channel names, empty names, frequency precision and direct frequency entry in host checks.
- [ ] Improve long zone-name presentation beyond the current header space.
- [ ] Generate and inspect PC previews for A-primary, B-primary, receive, transmit, scanning and long names.
- [ ] Verify saved display preferences, redraws and readability on the radio.

Current implementation and build options: [display modes](docs/DISPLAY-MODES.md) and [UI+ fonts](docs/FONT-9X12.md).
The new UI is validated on the host and in target links; it has not been flashed. Build with `ENABLE_UI_PLUS_FONT=1`
and select `NAME + FREQ` to use the reviewed layout.

## Buttons

- [x] Merge upstream PR #56 (`b6038d0`): hold `*` to lock/unlock, hold `#` to scan; merged UI+ hardware testing remains pending.
- [ ] Record each incorrect physical button: current action, expected action, short press and long press.
- [ ] Compare the installed build with current upstream fixes before changing mappings.
- [ ] Correct confirmed mappings and keep the button help consistent.
- [ ] Test main-screen, menu, app and locked-keypad behavior, plus physical buttons on hardware.

## Zones

- [ ] Verify upstream's new zone support and zone programming on our radio.
- [ ] Verify independent A/B selection, multi-zone membership, persistence, navigation and scan boundaries.
- [ ] Decide whether to add MM9PDY custom channel order and separate per-zone scan sets, which the current reader ignores.
- [ ] Check empty zones, deleted channels, scan-excluded channels and nuisance skips.

## Scan performance

- [ ] Measure baseline scan time over a fixed channel list; record radio variant, settings, channel count and signal conditions.
- [ ] Check weak-signal detection and CTCSS/DCS acquisition before reducing delays.
- [ ] Profile channel/zone lookups, RF settling, candidate confirmation and screen redraw overhead.
- [ ] Improve measured bottlenecks; consider selectable speed/sensitivity profiles if useful.
- [ ] Compare scan speed and missed signals with the baseline using the same test setup.

## Validation and sharing

- [ ] Run the checks required by `AGENTS.md` for each code change, including target builds and image-size checks.
- [ ] Keep hardware results separate from host/emulator results in `testing.md` and release notes.
- [ ] Document our display modes, button mappings, supported variants and installation/recovery steps.
- [ ] Publish source and permitted artifacts with upstream attribution and exact build identification; exclude vendor firmware and personal radio backups.
