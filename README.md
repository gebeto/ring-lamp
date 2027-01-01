# RingLamp

A Wi-Fi LED ring for your desk: a scrolling ticker with time, date and weather, an ON AIR sign, a countdown timer and an ambient lamp.

<!-- TODO: add a photo or GIF of the lamp scrolling the ticker as docs/images/hero.jpg, then uncomment the line below. -->
<!-- ![RingLamp scrolling the ticker](docs/images/hero.jpg) -->

RingLamp is a 32x8 WS2812B LED panel rolled into a ring and driven by an ESP32-C3 Super Mini. Text runs round the ring with no edges, so it can be read from any side. You control it from a web page on your phone or with simple HTTP requests. It needs no cloud account, no app and no API key.

## Features

- **Ticker**: the local time, the date, the current weather and your own message on one scrolling line. See [ticker](openspec/specs/ticker/spec.md).
- **Sign**: a colored desk sign with a matching line above the text. Presets are On air, Meeting, Busy, Focus, Back soon and Free, or you can set any text and color. It can scroll, stay still or pulse. See [sign](openspec/specs/sign/spec.md).
- **Timer**: a countdown from 1 to 99 minutes with a progress bar. It shows `DONE` at the end, then returns to what was showing before. See [timer](openspec/specs/timer/spec.md).
- **Lamp** (what the lamp starts on, with the campfire): ambient effects, namely campfire, calm fire, wild blaze, rainbow, plasma, lava lamp, aurora, police light, rising rings (full-width lines of your color rising up the ring, 1 to 4 at once), bouncing rings (the same lines bouncing up and down, easing at each end and crossing each other), warm white and any solid color. See [lamp-effects](openspec/specs/lamp-effects/spec.md).
- **Test pattern**: helps you match the firmware to how your panel is wired. See [panel-layout](openspec/specs/panel-layout/spec.md).
- **Web page**: works on a phone, follows your light or dark theme, and is served by the lamp itself.
- **HTTP API**: for scripts and home automation.
- **Night dimming** on a schedule, and an **estimated current cap** to protect your power supply.
- **Weather and time** from Open-Meteo and NTP. You only type your town name.

## Hardware

| Part | Notes | Example |
|---|---|---|
| ESP32-C3 Super Mini | Board `nologo_esp32c3_super_mini` in PlatformIO | TODO: supplier link |
| 32x8 WS2812B LED panel | 256 LEDs, flexible, rolled into a ring | TODO: exact product and supplier |
| Level shifter, 3.3 V → 5 V | For the data line. The ESP32 outputs 3.3 V and the panel expects 5 V logic | TODO: part used (for example a 74AHCT125-type buffer) |
| 5 V power supply | Rated above the current cap you set (see [Power and safety](#power-and-safety)) | TODO: rating and model used |
| Wires and connectors | Thick enough for the supply current on the 5 V and GND runs | TODO: gauge used |
| Enclosure and diffuser | Holds the panel as a ring | TODO: describe or link the design |

### Other board: Waveshare ESP32-S3-Matrix

The same firmware also builds for the [Waveshare ESP32-S3-Matrix](https://www.waveshare.com/wiki/ESP32-S3-Matrix), an ESP32-S3 board with an 8x8 WS2812B matrix on it. It needs no other parts and no wiring: plug it into USB-C. On the flat 8x8, still text and the timer are drawn once, centered, text that is wider than 8 columns scrolls, the timer uses narrow digits for two-digit numbers, and the test pattern shows `F` instead of `ABC`. Its board profile (size, data pin, color order, power limits and pixel layout) is in the `waveshare-esp32-s3-matrix` section of [platformio.ini](platformio.ini).

## Wiring

```
 +------------+  5 V / GND   +----------------+
 | 5 V supply |------------->| WS2812B panel  |
 +------------+              |                |
       |                     |      DIN       |
       | 5 V / GND           +----------------+
       |                             ^
       v                             | 5 V data
 +--------------+  3.3 V data  +---------------+
 | ESP32-C3     |------------->| Level shifter |
 | Super Mini   |   (GPIO 4)   |  3.3 V -> 5 V |
 +--------------+              +---------------+

 All grounds are joined.
```

| From | To |
|---|---|
| Supply +5 V | Panel 5V, ESP32 5V, level shifter HV |
| Supply GND | Panel GND, ESP32 GND, level shifter GND |
| ESP32 3V3 | Level shifter LV |
| ESP32 GPIO 4 | Level shifter low-voltage input |
| Level shifter high-voltage output | Panel DIN |

- The panel, the ESP32 and the level shifter **must share ground**.
- The data line goes from GPIO 4, through the level shifter, to the panel's **DIN**. To use another pin, set `-DRING_DATA_PIN=<pin>` in the environment's `build_flags` in [platformio.ini](platformio.ini). The defaults are in [include/ring/board.h](include/ring/board.h).
- Feed 5 V straight from the supply to the panel. Don't route it through the ESP32 board.
- TODO: confirm how your build powers the ESP32 (from the supply's 5 V pin, as drawn, or from USB), and whether you added a capacitor across the panel's supply or a resistor on the data line.

## Power and safety

> [!WARNING]
> 256 LEDs at full white could draw about 15 A at 5 V in theory. The firmware estimates the current of every frame and dims the whole frame when the estimate goes over the cap. The cap is set from 500 to 3000 mA and is 2000 mA by default. This is an **estimate in software, not a fuse**. Choose a supply and wires rated above the cap you set, and don't power the panel from the ESP32's USB port.

> [!WARNING]
> **ESP32-S3-Matrix:** Waveshare warns that the board overheats at high brightness, because its 64 LEDs are powered from USB through the board. Its firmware caps the current at 100–500 mA, 300 mA by default, and starts at brightness 40. This cap is also an **estimate in software**, not a measurement. Don't raise brightness and the cap together for long, and unplug the board if it gets hot to the touch.

Details are in [brightness-power](openspec/specs/brightness-power/spec.md).

## Build and flash

You need [PlatformIO](https://platformio.org/), either the CLI or the VS Code extension. The project uses the community [pioarduino](https://github.com/pioarduino/platform-espressif32) platform, because the firmware needs Arduino core 3.x and the official espressif32 platform only ships 2.x. PlatformIO downloads it on the first build. No other libraries are needed.

Connect the ESP32-C3 over USB, then:

```sh
pio run -t upload       # build and flash the esp32-c3-supermini environment
pio device monitor      # serial console at 115200 baud
```

The serial console prints the lamp's address once it is online.

For the Waveshare ESP32-S3-Matrix, name its environment:

```sh
pio run -e waveshare-esp32-s3-matrix -t upload     # build and flash the matrix
pio device monitor -e waveshare-esp32-s3-matrix    # serial console over its USB-C port
```

If the upload can't connect, put the board in download mode: hold **BOOT**, tap **RESET**, release **BOOT**, then upload again. Tap **RESET** afterwards to start the new firmware.

## First start

1. Power the lamp. With no saved network, it opens its own Wi-Fi network named **`RingLamp`**, password **`ringlamp`**, and the ticker shows `WI-FI: RingLamp`. Once it has a network, the lamp starts on the campfire.
2. Join `RingLamp` from your phone. The control page should open by itself. If it doesn't, open any web address.
3. In **Connect to your Wi-Fi**, choose your network, type its password and save. The lamp restarts and joins your network.
4. Open **http://ringlamp.local** from a device on the same network.
5. Type your **town** and choose °C or °F. The lamp looks the town up, then shows its weather and uses its time zone.

If the lamp can't reach your network for 40 seconds, it opens `RingLamp` again and keeps retrying your network every 60 seconds. The campfire doesn't show this: if the lamp seems offline, look for the `RingLamp` network, or press **Ticker** to see the `WI-FI: RingLamp` hint. See [wifi-provisioning](openspec/specs/wifi-provisioning/spec.md) and [weather-time](openspec/specs/weather-time/spec.md).

## Setting up the pixels

Panels are wired in different ways, and the ring can be rolled with the first LED anywhere. Match the firmware to your build in **Set up the pixels** on the control page:

1. Press **Show test**. The lamp shows `ABC` in white at the front, with a green line above it (`F` on the 8x8 matrix). If the line is red, the board's color order is wrong.
2. Adjust these settings until `ABC` reads upright, left to right, with the green line on top. Each change applies straight away and is saved.
   - **Corner** where the first LED is, seen from outside with the lamp upright. The default is bottom right.
   - **Every other line runs backward** (zigzag). On by default.
   - **Lines run round the ring** (by rows) instead of up and down. Off by default.
   - **Turn**: rotates the picture 0–31 columns round the ring, to move the front (0–7 on the matrix). The default is 0.
3. Choose any other view to leave the test pattern.

See [panel-layout](openspec/specs/panel-layout/spec.md).

## Using the lamp

The control page has buttons for each view:

- **Ticker**: the scrolling time, date and weather line. Its message field takes up to 120 characters.
- **Signs**: the presets, plus custom text (up to 60 characters) with a color picker.
- **Timer**: 5, 10, 15, 25, 45 and 60 minutes, and Stop.
- **Lamp**: Campfire, Calm fire, Wild blaze, Rainbow, Plasma, Lava lamp, Aurora, Police, Warm white, a color picker with **Use this color**, and **Rising rings** and **Bouncing rings**, which share one color picker and a choice of 1 to 4 lines.

The status line at the top shows what the lamp is doing, and it is updated every 5 seconds.

Settings are saved in flash and survive a restart:

| Setting | Range | Default |
|---|---|---|
| Brightness | 5–255 | 90 (matrix: 40) |
| Night brightness | 0–255 | 25 |
| Dim from hour / until hour | 0–23 | 23 / 7 |
| Current cap | 500–3000 mA (matrix: 100–500 mA) | 2000 mA (matrix: 300 mA) |
| Text speed | 3–20 columns per second | 12 |
| Fire intensity | 0–100 | 50 |
| Temperature unit | °C or °F | °C |

Night brightness applies only when it is lower than normal brightness, and only once the clock is set. The current view isn't saved: after a restart the lamp always starts on the campfire (or on the ticker with the setup hint, when no network is saved). See [settings-persistence](openspec/specs/settings-persistence/spec.md).

## HTTP API

Every endpoint takes a plain GET request with query parameters and replies with the state JSON, except where noted.

| Endpoint | What it does |
|---|---|
| `/api/state` | Returns the state JSON |
| `/api/ticker` | Shows the ticker |
| `/api/sign?text=&color=&fx=` | Shows a sign. `color` is 6-digit hex without `#`, red by default. `fx` is `scroll` (default), `steady` or `pulse` |
| `/api/timer?min=` | Starts a timer of 1–99 minutes. `0` stops it |
| `/api/lamp?effect=&color=&lines=` | Shows a lamp effect: `fire`, `calm`, `blaze`, `rainbow`, `plasma`, `lava`, `aurora`, `police`, `rings`, `bounce`, `warm` or `solid`. `solid`, `rings` and `bounce` take `color` (6-digit hex without `#`, `ff8a2a` by default). `rings` and `bounce` take `lines`, 1–4 (default 1) |
| `/api/test` | Shows the pixel test pattern |
| `/api/set?...` | Changes settings: any of `text`, `city`, `units` (`c`/`f`), `bright`, `nb`, `nf`, `nt`, `ma`, `speed`, `fire`, `corner`, `turn`, `zig`, `rows` |
| `/api/scan` | Returns nearby Wi-Fi network names as a JSON array |
| `/api/wifi` (POST `ssid`, `pass`) | Saves Wi-Fi credentials and restarts |

Examples:

```sh
# Turn on the ON AIR sign
curl "http://ringlamp.local/api/sign?text=ON%20AIR&color=ff0000"

# Start a 25-minute focus timer
curl "http://ringlamp.local/api/timer?min=25"

# Dim the lamp and switch to the lava lamp
curl "http://ringlamp.local/api/set?bright=40"
curl "http://ringlamp.local/api/lamp?effect=lava"

# Two green rings rising up the lamp
curl "http://ringlamp.local/api/lamp?effect=rings&color=00ff80&lines=2"

# Three blue rings bouncing up and down
curl "http://ringlamp.local/api/lamp?effect=bounce&color=2a6bff&lines=3"
```

> [!CAUTION]
> The API and the control page have **no authentication**. Anyone who can reach the lamp on your network can change it, including its Wi-Fi settings. Keep it on a trusted network and don't expose it to the internet.

The full contract, including limits and the state JSON fields, is in [web-control](openspec/specs/web-control/spec.md).

## Claude Code status light

The lamp can show what [Claude Code](https://claude.com/claude-code) is doing, so you notice from across the room when it needs you. This repo is also a Claude Code plugin marketplace with one plugin, `ringlamp`, which calls the HTTP API above from Claude Code hooks. The firmware needs no change.

| Lamp shows | When |
|---|---|
| Red, pulsing `ACTION` | Claude asks you to approve a tool, or asks you a question |
| Green, steady `DONE` | Claude finished its turn |
| The campfire | You send a prompt, a tool runs after you approve it, or the session ends |

`ACTION` and `DONE` stay until you act. The idle reminder Claude sends a minute later does not replace `DONE`. The plugin sends a request only when the state changes, runs it in the background, and stays silent if the lamp is off, so it never slows Claude down.

Install it in Claude Code from GitHub:

```
/plugin marketplace add gebeto/ring-lamp
/plugin install ringlamp@ring-lamp
```

Or from a local clone, with `/plugin marketplace add /path/to/ring-lamp` as the first line. Run `/hooks` to see the six hooks the plugin adds, and turn the plugin off or on from `/plugin`.

- The lamp is reached at `ringlamp.local`. If mDNS doesn't work on your network, set the lamp's IP address in `~/.claude/settings.json`: `"env": { "RINGLAMP_HOST": "192.168.1.50" }`.
- An installed plugin is a copy. After changing files in `claude-plugin/`, update the plugin from `/plugin` to pick up the change.
- With several Claude Code sessions open, the last event wins.
- Try the script by hand: `sh claude-plugin/ringlamp.sh action`, then `done`, then `fire`.

## Troubleshooting

| Problem | What to try |
|---|---|
| No `RingLamp` network appears | Wait 40 seconds after power-on, since the lamp tries the saved network first. Check the serial console with `pio device monitor`. |
| `ringlamp.local` doesn't open | Some devices and networks don't support mDNS (common on Android). Open the IP address printed on the serial console, or find it in your router. |
| Text is mirrored, upside down or scrambled | The layout doesn't match your wiring. Follow [Setting up the pixels](#setting-up-the-pixels). |
| Text reads correctly but sits at the side or back | Change **Turn** to move the front. |
| No weather | The status line reads "That town wasn't found" if the lookup failed, so try a different spelling. Otherwise check that the lamp is online. Weather older than 2 hours is hidden. |
| Time is wrong | Until a town is found, the lamp takes the time zone from the phone that opens the page. Set a town for a fixed time zone. |
| Flicker or random colors | Check the level shifter, the shared ground, and that the supply is strong enough. |
| Lamp dims at full white | This is the current cap working. Raise **Current cap** only if your supply can take it. |

## Project structure

```
src/
  main.cpp          setup and the main loop, about 60 frames a second
  config.h          network names, and the data pin from the board profile
  settings.*        the saved settings (Preferences)
  clock.*           local time
  panel.*           LED output, night dimming, current cap
  weather.*         weather and town lookup, in a background task
  wifi_link.*       home network, setup network, captive page, mDNS
  web.*             the web page and /api routes
  modes/            one file per view, each with its own enter and leave, plus modes.cpp, which runs the
                    leaving and arriving views side by side and merges their pictures
include/ring/       drawing code with no hardware calls: canvas, font, text, effects, layout, and board.h,
                    the board profile (size, shape, pin, color order, power limits) with the ring's defaults
openspec/specs/     the behavior of the lamp, one folder per capability
platformio.ini      build settings, one environment per board
.claude-plugin/     makes this repo a Claude Code plugin marketplace
claude-plugin/      the Claude Code status light plugin: hooks and ringlamp.sh
```

## Development and specs

The lamp's behavior is written down as [OpenSpec](https://github.com/Fission-AI/OpenSpec) specifications in [openspec/specs/](openspec/specs/). They are the reference for every default, range and message. When you change behavior, propose it as an OpenSpec change in `openspec/changes/` and update the matching spec.

| Capability | Covers |
|---|---|
| [brightness-power](openspec/specs/brightness-power/spec.md) | Brightness, night dimming, current cap, frame rate |
| [lamp-effects](openspec/specs/lamp-effects/spec.md) | Fire, rainbow, plasma, lava lamp, aurora, police light, warm and solid |
| [panel-layout](openspec/specs/panel-layout/spec.md) | Pixel mapping and the test pattern |
| [ring-display](openspec/specs/ring-display/spec.md) | The 32x8 ring canvas, font and scrolling |
| [settings-persistence](openspec/specs/settings-persistence/spec.md) | What is saved, defaults and ranges |
| [sign](openspec/specs/sign/spec.md) | Desk signs and presets |
| [ticker](openspec/specs/ticker/spec.md) | The scrolling time, date and weather view |
| [timer](openspec/specs/timer/spec.md) | Countdown, progress bar and DONE |
| [weather-time](openspec/specs/weather-time/spec.md) | NTP, town lookup, weather, time zone |
| [web-control](openspec/specs/web-control/spec.md) | Control page, API, state JSON |
| [wifi-provisioning](openspec/specs/wifi-provisioning/spec.md) | Setup network, captive portal, mDNS |

## Credits

- Weather and geocoding by [Open-Meteo](https://open-meteo.com/). Their data is licensed CC BY 4.0, and their free API is for non-commercial use.
- Time from the `pool.ntp.org` and `time.google.com` NTP servers.

## License

TODO: choose a license (for example MIT for the code), add a `LICENSE` file, and name it here.
