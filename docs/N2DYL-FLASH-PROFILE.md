# N2DYL radio flash defaults

Standing preference confirmed by Jesse on 2026-12-28. Apply to every new radio and reflash unless he requests an exception.

1. **16-character channel names:** build with `ENABLE_CHANNEL_NAMES16=1`. Check the `UIN1` capability before transferring extended names. This is an explicit build setting; upstream's general default remains off.
2. **Existing channels:** use the saved N2DYL channels, full names and zones. The current local profile has 249 channels, including 166 extended names. Use its binary/JSON data to retain the exact names and zone membership.
3. **UI+ N2DYL startup screen:** upload the profile's `artwork/startup-n2dyl.rgb565` through the supported picture interface. The tracked original is `assets/boot/ui-plus-alpine-n2dyl-v3-128.rgb565`.
4. **Nearby Repeaters:** install NEAR RPTRS from `jnicola/UV5R-Mini-Nearby-Repeaters` through the compatible standard app installer. Keep Bluetooth enabled. Record the app version and source revision, then verify that it opens.

The authoritative local data and workflow are in `../radio-profiles/n2dyl/README.md` and its `manifest.json`, relative to the firmware checkout. Personal channel backups and stock packages stay outside Git. Startup artwork and Nearby are separate installation steps; a system `.ufw` alone does not apply the complete profile.

Identify each target's hardware, NRF/NRFB variant and original stock version; make a fresh backup before writing. Match the loader and package to that target. Never reuse one radio's calibration or clone its complete flash onto another. Transfer only channels, extended names and zones, retaining the target's settings, VFO, DTMF data, calibration and channel-area padding.

After installation, read back the channels/full names/zones and picture, verify the app, and request a cold restart and visual check. Check Nearby pairing and List/Scan with the Android companion when available. Record any pending hardware checks. Saved firmware snapshots are historical evidence, not automatically current builds.

## Current preparation, 2026-12-28

Upstream `12175f9768bb759d25187a4949a44a6259af84e4` (current main after v1.0.28) is integrated into `UI-plus-main`. Upstream now supplies the UI+ fonts, NAME + FREQ, scan display and optional extended names. The obsolete `ENABLE_UI_PLUS_FONT` switch is no longer needed.

Local artifacts: `build/catchup-20261228-current/`, build `n2dyl28-b745abbc`, with names16, Bluetooth and debugging enabled and all other features at their defaults. Separate packages cover NRF stock V0.27 and NRFB stock V0.04. The NRFB package is not a V0.05 package.

The included NEAR RPTRS 1.3 source bundle and compiled app use published repository commit `2633aebaf3956f4b7aef959f0fff5df33af2f901`. Local uncommitted 1.4 app work is preserved separately. Each future flash should recheck the published app revision.

Both packages pass installer checks; the Linux host suite passes after adding a missing `<stddef.h>` include to an upstream test. NRF boot and held-key update entry pass in the actual-image emulator. These exact packages have not been flashed or validated on physical radios. See `testing.md` and the local artifact manifest.
