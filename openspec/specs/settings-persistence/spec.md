# settings-persistence Specification

## Purpose

Defines which lamp settings are kept in flash across reboots, what their defaults and ranges are, and what is deliberately not kept.

## Requirements

### Requirement: Saved settings
The lamp SHALL keep the Wi-Fi credentials, the ticker message, the town, the place coordinates, the UTC offset, the temperature unit, brightness, the night dimming settings, the current limit, the text speed, the fire intensity and the panel layout in flash. It SHALL load them at start-up.

#### Scenario: Survives reboot
- **WHEN** the brightness is set to 120 and the lamp is power-cycled
- **THEN** the brightness is 120 after it starts

### Requirement: Setting defaults and ranges
Each saved setting SHALL have the range and the default below. A setting that has never been saved SHALL use its default.

#### Scenario: Fresh lamp
- **WHEN** the lamp starts with nothing saved
- **THEN** its settings have these defaults:

| Setting | Range | Default |
|---|---|---|
| Wi-Fi name and password | – | see the known issue in design.md |
| Ticker message | up to 240 chars | empty |
| Town | up to 120 chars | empty |
| Place coordinates and whether they are known | – | not known |
| UTC offset | seconds | 0 |
| Temperature unit | C or F | C |
| Brightness | 5–255 | 90 |
| Night brightness | 0–255 | 25 |
| Dim from hour, until hour | 0–23 | 23, 7 |
| Current limit | 500–3000 mA | 2000 |
| Text speed | 3–20 columns per second | 12 |
| Fire intensity | 0–100 | 50 |
| Layout: corner, zigzag, by rows, turn | 0–3, on/off, on/off, 0–31 | bottom right, on, off, 0 |

#### Scenario: Text speed default on a fresh lamp
- **WHEN** the lamp starts with no text speed saved and the ticker is showing
- **THEN** the text moves 12 columns each second

#### Scenario: Saved text speed is kept
- **WHEN** the lamp starts with a text speed of 8 saved in flash
- **THEN** the text speed is 8, not the default

### Requirement: Write only on change
Brightness, night brightness, the night hours, the current limit, the text speed and the fire intensity SHALL be written to flash only when their value actually changes. The town, the place coordinates and the UTC offset SHALL also be written only when they change. The ticker message, the temperature unit and the layout settings SHALL be written each time they are sent.

#### Scenario: Same value
- **WHEN** `/api/set?speed=8` is sent while the speed is already 8
- **THEN** nothing is written to flash

### Requirement: View state is not kept
The current view, a running timer and the lamp effect SHALL NOT be kept. After a reboot, the lamp SHALL always show the campfire, or the ticker when it starts with no saved Wi-Fi network.

#### Scenario: Reboot during a sign
- **WHEN** the lamp is showing `ON AIR` and loses power
- **THEN** it shows the campfire when it starts again

#### Scenario: Reboot during a timer
- **WHEN** a timer is running and the lamp loses power
- **THEN** it shows the campfire when it starts again, with no timer running

### Requirement: Fixed build-time constants
The data pin (GPIO 4), the setup network name and password (`RingLamp` / `ringlamp`) and the host name (`ringlamp`) SHALL be fixed at build time and SHALL NOT be changeable at runtime.

#### Scenario: Host name
- **WHEN** the lamp comes online
- **THEN** it is always reachable as `ringlamp.local`
