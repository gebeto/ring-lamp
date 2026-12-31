# Proposal

## Why

The firmware only builds for the ESP32-C3 Super Mini driving a 32x8 panel rolled into a ring. A Waveshare ESP32-S3-Matrix (an ESP32-S3 with an 8x8 WS2812B matrix on the board) is on hand, and the same firmware (ticker, signs, timer, lamp effects, web control) would be useful on it. The display size already comes from constants, but several views assume a 32-column ring with a front and a back. On a flat 8x8 they overlap or don't fit, and the ring's power defaults would overheat a board that powers its LEDs over USB.

## What Changes

- Add a second PlatformIO environment, `waveshare-esp32-s3-matrix`, next to `esp32-c3-supermini`. Each environment chooses a **board profile** at compile time: display width and height, ring or flat shape, data pin, LED color order, and power limits.
- Keep the ring profile exactly as it is today. The C3 build's behavior does not change.
- Add a **flat** display shape for the 8x8:
  - Still text is drawn once, centered, instead of front and back.
  - Text stands still only if it fits the display's width. Otherwise it scrolls.
  - The timer's bar fits the width, and the number uses narrow digits when the normal font is too wide.
  - The pixel test pattern fits 8 columns.
- Derive the `turn` range from the display width (0 to width-1) instead of a fixed 0–31.
- Make the current-limit range and default, the default brightness, the data pin and the color order board settings. The S3-Matrix gets low limits because Waveshare warns that high brightness overheats the board.
- Report the display width and the current-limit range in the state JSON, so the control page sets its input limits from the board instead of hard-coding them.
- Document the new board in the README: build and flash commands, the boot-mode button sequence, and the heat warning.

## Capabilities

### New Capabilities
- `board-targets`: the supported boards, the compile-time board profile each build environment selects (size, shape, pin, color order, power limits), and the guarantee that adding a target leaves the existing ring build unchanged.

### Modified Capabilities
- `ring-display`: the canvas size comes from the board profile. A flat shape draws still text once, centered, and has no back.
- `panel-layout`: the `turn` range follows the display width, the color order and data pin come from the board profile, and the test pattern fits narrow displays.
- `sign`: the width limit for a still sign is the smaller of 12 columns and the display width.
- `timer`: on a flat display the time left is shown once, a narrow-digit fallback is added, and the bar's length and position follow the display width.
- `brightness-power`: the idle-current estimate counts the board's actual pixels, and the current-limit range, the limit default and the brightness default come from the board profile.
- `web-control`: the state JSON adds the display width and the current-limit range, and the page takes its `turn` and current-limit input limits from them.

## Impact

- **Build**: `platformio.ini` gains an `[env:waveshare-esp32-s3-matrix]` with S3 board settings (4 MB flash, 2 MB PSRAM, USB CDC on boot) and profile build flags. The default `pio run` builds both environments unless `default_envs` is set.
- **Code**: `include/ring/canvas.h` (size and shape constants from the profile), `text.h` (`still`, `STILL_MAX`), `timer.h` (bar, narrow digits), `font.h` (narrow digits), `power.h`, `src/config.h` (pin, color order), `src/panel.cpp` (color order), `src/settings.cpp` and `src/web.cpp` (clamping ranges, state JSON), `include/page.h` (input limits), `src/modes/test.cpp`.
- **Hardware unknowns, to settle on the board**: the matrix data pin (GPIO 14 according to Waveshare's example), the color order (RGB or GRB), the chain's start corner and zigzag, and a current limit the board can run at without getting hot.
- **Out of scope**: the S3-Matrix's QMI8658 motion sensor, chaining more matrices from its DOUT pad, and any display sizes other than 32x8 and 8x8.
- **No new dependencies.**
