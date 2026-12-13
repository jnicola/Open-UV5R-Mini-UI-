# UI+ startup screen concept

## Variable-length callsign concept (v3)

The personalized `ui-plus-alpine-n2dyl-v3.png` was created with the built-in image tool using
`n2dyl-v3-prompt.txt`. Its `ui-plus-alpine-n2dyl-v3-128.png` export has been inspected at native
size; `ui-plus-alpine-n2dyl-v3-128.rgb565` is the 32,768-byte radio export, low byte first.
Uploaded to the green NRF running `ui-plus-main-33a1480d`; all 32,768 bytes match readback.
Evidence: `build/startup-n2dyl-v3-upload.json`. The picture appears at the next power-on.

`ui-plus-alpine-blank-v3.png` is the current callsign-free master. Its fixed navy panel extends
nearly edge to edge, with approximately 5% margin on either side. Keep the panel and branding
fixed regardless of callsign length.

- `ui-plus-alpine-wz8t-concept-v3.png`: shorter, four-character example, centered with extra space.
- `ui-plus-alpine-km7ear-concept-v3.png`: longer, six-character example within the same panel.
- Exact image-generation prompts: `blank-v3-prompt.txt`, `wz8t-v3-prompt.txt`, `km7ear-v3-prompt.txt`.

Future text fitting should use natural character proportions and a preferred maximum capital
height of approximately 10.5% of the canvas. Measure the rendered text, including italic overhang,
and reduce its size proportionally only when it exceeds the usable width (approximately 82% of
the canvas). Center it in both directions. Do not stretch, crop, truncate, or expand letter spacing
to fill the panel. Extremely long inputs still need a readability limit determined at native size.

These are concept images; no automatic text renderer is implemented. The v3 examples still need
128 × 128 export and readability review before radio use. The green radio currently has the
approved N2DYL v2 image below as of the v3 concept save, uploaded and verified by a complete
byte-for-byte readback. The personalized N2DYL v3 export has now replaced it, with a complete matching readback.

## Saved artwork and radio export

- `ui-plus-alpine-blank-v2.png`: callsign-free concept master. Its navy panel is intentionally blank
  for future personalization. Created by editing the approved alpine concept with the built-in
  image-generation tool; exact edit instructions are in `blank-v2-prompt.txt`.
- `ui-plus-alpine-concept-v2.png`: approved N2DYL artwork at full resolution.
- `ui-plus-alpine-n2dyl-128.png`: 128 × 128 export of the approved artwork, inspected at native size.
- `ui-plus-alpine-n2dyl-128.rgb565`: the radio-format export, 32,768 bytes, RGB565 low byte first.

The blank artwork is a saved concept, not a finished callsign generator. Keep it unchanged when
developing that generator later. Radio export uses the approved N2DYL artwork, not a new rendering
from the blank master.

## Alpine concept (v2)

`ui-plus-alpine-concept-v2.png` is the approved N2DYL concept, generated with the built-in
image-generation tool using the user's photograph of their IC-5200 startup artwork as a style reference.
It carries the mountain silhouette, sunset colors, radio-wave motif and slanted lettering into a square
composition. `N2DYL` is the example callsign shown in that reference; keep the callsign region replaceable.
Fixed text: `UI+`, `by`, `Repeater-scores.app`. The small slogan is omitted for the Mini's lower resolution.
The exact prompt is in `concept-v2-prompt.txt`.

The full-resolution file is a design preview. The named 128 × 128 export above has been inspected;
the callsign generator remains to be implemented.

## Earlier plain concept (v1)

`ui-plus-concept-v1.png` is an enlarged design preview generated with the built-in image-generation tool.
It is not an installable radio image. `N0CALL` is a placeholder, not a user's callsign.

The upper area is reserved for the user's callsign. The fixed branding is `UI+`, followed by
`by` and `Repeater-scores.app`. Keep the black background, white text and blue accent high contrast.
Do not add a simulated progress indicator to this static screen.

The production generator should render the callsign from text into a fixed template so every user's
image retains the same branding and layout. Validate text fit at the actual display resolution;
do not simply stretch a longer callsign or regenerate the entire design for each user.
This generator and website integration are not implemented yet.

Radio output: 128 × 128 pixels, RGB565, low byte first, exactly 32,768 bytes. The current firmware
already accepts this through the power-on-picture protocol (`web/lib/settings.js` `writeBoot`),
which reads it back and compares every byte. The image replaces the existing picture in external
flash; it does not require a firmware rebuild. The startup display has a minimum hold of 1.5 seconds.

This concept has not been uploaded to the radio. The generation prompt is in `concept-v1-prompt.txt`.
