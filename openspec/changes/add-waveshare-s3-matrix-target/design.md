# Design

## Context

See proposal.md for the motivation. Today:

- The canvas size is set by `const int W = 32, H = 8, FRONT = 16` in `include/ring/canvas.h`. Almost all drawing, scrolling, effects, power and layout code already reads these constants. The exceptions are `STILL_MAX = 12` (`text.h`), the timer bar's hard-coded 16/8 (`timer.h`), the test pattern's `ABC`, the `turn` clamp of 31 (`web.cpp`, `page.h`), and the current-limit range 500–3000 (`web.cpp`, `page.h`).
- The LEDs are driven through RMT in `src/panel.cpp`, always in GRB order, on `DATA_PIN` from `src/config.h`.
- `include/ring/` holds hardware-free drawing code, and `src/` holds the Arduino side.
- `platformio.ini` has one environment, pinned to a pioarduino platform release for Arduino core 3.x.

Board facts, from Waveshare's product page and wiki: an ESP32-S3FH4R2 (4 MB flash, 2 MB PSRAM), 64 WS2812B LEDs, USB-C power through an 800 mA LDO, and the "ESP32S3 Dev Module" board setting. The wiki's example drives the LEDs on GPIO 14. There is a warning against high brightness because of heat. Not documented: the color order, the chain's start corner and whether it zigzags.

## Goals / Non-Goals

**Goals:**
- One codebase and two environments. Each board is chosen entirely at compile time, with no board checks at run time.
- The ring build stays the same in behavior. Ideally it compiles to the same code paths.
- The board's own facts live in one place per board.

**Non-Goals:**
- Choosing the display size at run time, or a generic W×H for any panel. Only the two profiles are supported and tested.
- Using the S3's PSRAM, second core or IMU.
- Separate settings namespaces per board. Each board has its own flash.

## Decisions

### 1. The board profile is a set of build flags with ring defaults

Each environment passes `-D` flags, and a new header, `include/ring/board.h`, gives the ring's values as defaults when a flag is missing:

```
RING_W, RING_H          32, 8
RING_FLAT               0
RING_DATA_PIN           4
RING_ORDER_GRB          1        (0 = RGB)
RING_MA_MIN/MAX/DEF     500, 3000, 2000
RING_BRIGHT_DEF         90
RING_LAYOUT_CORNER/ZIG/ROWS   3, 1, 0
```

`canvas.h` derives `W`, `H`, `FRONT = W / 2` and `constexpr bool FLAT` from these flags. `config.h` reads its `DATA_PIN` from `RING_DATA_PIN`. The C3 environment sets no profile flags, so its code is the current code with the same constants.

*Alternatives considered:* a `board_*.h` header per board selected by one `-DBOARD_X` flag. That is slightly tidier, but it adds an indirection, and an unknown board name fails less clearly. A runtime profile struct would cost RAM and branches in hot loops, and gives nothing because the hardware can't change.

### 2. "Flat" changes only how still text and the timer bar are drawn

- `ring::still()` draws only the front copy when `FLAT`.
- `STILL_MAX` becomes `min(12, W)`, so the sign mode and anything else that tests it follow automatically.
- `ring::bar()` draws one bar `W` long at column 0 when `FLAT`, and keeps today's 2×16 at `FRONT - 8` on the ring.
- Scrolling, the enter and leave edges, slides and effects need no change: on a wrapping 8-column canvas the "seam" between columns 7 and 0 already is the right and left edges, as the specs describe.

The branches are `if constexpr (FLAT)`, or plain `if` on a `constexpr bool`, so the ring build compiles away the flat path.

### 3. Narrow digits for the timer

Add `NARROW_DIGITS[10][3]` (3x7) to `font.h`, and a `Strip::digits()` helper that writes them. `drawTimer` builds the normal strip first, and if `s.n > W` it rebuilds the strip with narrow digits. That keeps the ring on the normal font, because the widest ring number, `99` at 11 columns, never exceeds 32, and it uses narrow digits on the matrix only when needed.

*Alternative considered:* scrolling the number. Rejected because a moving countdown is hard to read at a glance.

### 4. Color order is a compile-time swap in `panel::output`

The first two bytes written are swapped when `RING_ORDER_GRB == 0`. The RMT timing stays the same, since both chips are WS2812B.

### 5. Test pattern picks the letters by width

`test.cpp` uses `ABC` when its strip fits in `W`, and `F` otherwise. `F` shows both a mirror and a vertical flip at once. The green line on row 0 doubles as the color-order check, because a red–green swap shows it red.

### 6. Ranges flow from the profile to the API and the page

`web.cpp` clamps `turn` to `W - 1` and `ma` to `RING_MA_MIN..MAX`. `settings.cpp` uses the profile's defaults and clamps values on load. The state JSON adds `cols`, `maMin` and `maMax`. `page.h` sets `turn.max = cols - 1`, and sets `ma.min` and `ma.max` from the first state. The page stays a single static string, the same for both boards.

### 7. PlatformIO environment

```ini
[env:waveshare-esp32-s3-matrix]
platform = <same pioarduino release as the C3 env>
board = esp32-s3-devkitc1-n4r2     ; 4 MB flash, 2 MB QSPI PSRAM
framework = arduino
monitor_speed = 115200
monitor_filters = esp32_exception_decoder
build_flags =
  -DARDUINO_USB_CDC_ON_BOOT=1      ; Serial over the USB-C port
  -DRING_W=8 -DRING_H=8 -DRING_FLAT=1
  -DRING_DATA_PIN=14
  -DRING_ORDER_GRB=?               ; settled on hardware
  -DRING_MA_MIN=100 -DRING_MA_MAX=500 -DRING_MA_DEF=300
  -DRING_BRIGHT_DEF=40
  -DRING_LAYOUT_CORNER=? -DRING_LAYOUT_ZIG=? -DRING_LAYOUT_ROWS=?
```

Add `default_envs = esp32-c3-supermini`, so that a plain `pio run -t upload` keeps flashing the ring as the README says. The matrix is flashed with `-e waveshare-esp32-s3-matrix`. The shared settings move into a `[env]` section.

*Alternative considered:* the generic `esp32-s3-devkitc-1` board with flash and PSRAM overrides. Use it if `esp32-s3-devkitc1-n4r2` is not in the pinned pioarduino release.

### 8. Verifying on hardware with the webcam

The unknowns (pin, color order, chain layout, heat) are settled on the board. Flash, show `/api/test`, take a webcam photo, then change the order and layout flags until a green line sits above an upright, unmirrored `F`. For heat, run full white at brightness 255 under the default cap for 10 minutes and check the board by touch. The chosen values then become the profile defaults.

## Risks / Trade-offs

- **The matrix pin isn't GPIO 14** → the panel stays dark. Mitigation: check the wiki's pinout image or the demo code, and try that pin.
- **Heat at 300 mA is still too much** → lower `RING_MA_DEF` and `RING_MA_MAX`. The current limit is an estimate in software, so the README must say so for this board too.
- **The effects look poor at 8 columns** (fire tongues, lava wave periods scaled to `W`) → acceptable for a first version. Check each effect during the hardware check, and tune it only if it's unusable, with matrix-only constants if needed.
- **The ticker on 8 columns is slow to read** → the existing speed setting covers it. Nothing new is needed.
- **Moving shared settings into `[env]` could change the C3 build** → compare `pio run -e esp32-c3-supermini` sizes before and after. They should be the same.

## Migration Plan

No migration is needed. Existing C3 devices keep their saved settings, and every range and default for the ring stays the same. To roll back, remove the environment and the profile flags. The ring defaults in `board.h` match today's constants.

## Open Questions

- The color order, start corner, zigzag and by-rows defaults for the matrix. These are settled on the hardware by decision 8, and fill in flag values without changing the design.
- The final heat-safe `RING_MA_DEF`, `RING_MA_MAX` and `RING_BRIGHT_DEF` for the matrix. The spec numbers (300, 500, 40) are starting points, and they get updated in the specs if testing moves them.
