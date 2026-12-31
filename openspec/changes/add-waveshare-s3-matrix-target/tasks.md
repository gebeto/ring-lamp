# Tasks

## 1. Board profile and build environments

- [ ] 1.1 Record a baseline: run `pio run -e esp32-c3-supermini` on the current code and note the flash and RAM sizes it prints
- [ ] 1.2 Add `include/ring/board.h` with `RING_*` profile macros that default to today's ring values (design decision 1). Derive `W`, `H`, `FRONT` and `FLAT` from them in `canvas.h`, and `DATA_PIN` in `src/config.h`. Verify that `pio run -e esp32-c3-supermini` builds with the same sizes as in 1.1
- [ ] 1.3 Restructure `platformio.ini`: move the shared settings into `[env]`, set `default_envs = esp32-c3-supermini`, and add `[env:waveshare-esp32-s3-matrix]` (decision 7, with the 8x8, flat, GPIO 14 and power flags, and GRB plus the ring layout as placeholders). Verify that `pio run -e waveshare-esp32-s3-matrix` builds, and that the C3 sizes still match 1.1

## 2. Flat drawing

- [ ] 2.1 In `text.h`, have `still()` draw one centered copy when `FLAT`, and set `STILL_MAX` to `min(12, W)`. Verify that the ring build's sizes are unchanged and the matrix build compiles
- [ ] 2.2 In `timer.h`, draw one bar across the full width at column 0 when `FLAT`, and keep 2×16 on the ring. Verify by reading `bar()` against the timer spec scenarios (8 of 16 lit at half on the ring, 4 of 8 on the matrix)
- [ ] 2.3 Add 3x7 `NARROW_DIGITS` to `font.h` and a `Strip` helper that writes them. In `drawTimer`, fall back to them when the normal strip is wider than `W`. Verify that `99` comes out 7 columns wide (3+1+3) and that the ring never takes the fallback, since `99` is 11 columns there
- [ ] 2.4 In `src/modes/test.cpp`, use `ABC` when it fits in `W` and `F` otherwise. Verify that the ring still shows `ABC` and the matrix build compiles

## 3. LED output and power

- [ ] 3.1 In `src/panel.cpp`, swap the first two color bytes when `RING_ORDER_GRB == 0`. Verify that the ring build's sizes are unchanged
- [ ] 3.2 In `src/settings.cpp`, take the brightness, current-limit and layout defaults from the profile, and clamp `ma`, `bright` and `turn` to the profile's ranges when loading. Verify by reading that the ring's defaults are still 90, 2000, bottom right, zigzag on and by rows off

## 4. Web API and control page

- [ ] 4.1 In `src/web.cpp`, clamp `turn` to `W - 1` and `ma` to `RING_MA_MIN..RING_MA_MAX`, and add `cols`, `maMin` and `maMax` to the state JSON. Verify with `curl http://ringlamp.local/api/state` on the ring that the reply includes `"cols":32,"maMin":500,"maMax":3000`, and that `/api/set?turn=40` gives `"turn":31`
- [ ] 4.2 In `include/page.h`, remove the hard-coded `max="31"` on turn and `min`/`max` on ma, and set them from the first state (`cols - 1`, `maMin`, `maMax`). Verify in a browser on the ring that turn still stops at 31 and ma at 500–3000

## 5. Hardware bring-up on the matrix

- [ ] 5.1 Flash the matrix with `pio run -e waveshare-esp32-s3-matrix -t upload`, entering boot mode if needed (hold BOOT, tap RESET, release BOOT). Verify that serial output appears on `pio device monitor -e waveshare-esp32-s3-matrix` and that the setup Wi-Fi network shows up
- [ ] 5.2 Confirm the data pin: show `/api/test` and check with a webcam photo that the matrix lights up. If it stays dark, find the pin in Waveshare's pinout or demo code and update `RING_DATA_PIN`
- [ ] 5.3 Set the color order and layout: change `RING_ORDER_GRB` and the `RING_LAYOUT_*` flags until a webcam photo of `/api/test` shows a green line above an upright, unmirrored white `F`, with no layout settings changed on the page
- [ ] 5.4 Heat check: show full white (lamp effect with color `ffffff`) at brightness 255 under the default 300 mA cap for 10 minutes. Verify that the board is warm at most, not hot. If it gets hot, lower `RING_MA_DEF`, `RING_MA_MAX` or `RING_BRIGHT_DEF` and update the brightness-power and web-control specs in this change to the new numbers
- [ ] 5.5 Check every view on the matrix with webcam photos: ticker scrolling right to left, a scrolling sign and a still `!` pulse sign, a 25-minute timer (narrow `25` and one bar), DONE, and each lamp effect. Verify that each matches its spec scenarios, and note any effect that is unusable at 8 columns

## 6. Documentation

- [ ] 6.1 Update `README.md`: add the S3-Matrix to the hardware section, the `-e waveshare-esp32-s3-matrix` build and flash commands, the boot-button sequence, and the heat warning, noting that its current cap is a software estimate. Point `config.h`'s pin note to the profile flags. Verify that the commands as written work on both boards

## 7. Integration check

- [ ] 7.1 Build both environments from clean (`pio run`, with each `-e` explicitly). Re-flash the ring, and check `/api/test`, a sign, a timer and the page's limits against its current behavior. Verify that nothing on the ring has changed
- [ ] 7.2 Run `openspec validate add-waveshare-s3-matrix-target --strict` and verify that it passes

## Workflow follow-up

- Archive the change after both boards are verified, so the deltas merge into the main specs.
