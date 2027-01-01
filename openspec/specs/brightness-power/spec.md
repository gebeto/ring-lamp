# brightness-power Specification

## Purpose

Defines how bright the ring is: the user's brightness setting, automatic dimming at night, and a cap on estimated current that protects the power supply.

## Requirements

### Requirement: Brightness setting
Output brightness SHALL be set by a value from 5 to 255. Out-of-range values SHALL be clamped. The default SHALL come from the board profile: 90 on the ring and 40 on the matrix.

#### Scenario: Clamp
- **WHEN** brightness 1 is requested
- **THEN** brightness is set to 5

#### Scenario: Matrix default
- **WHEN** the matrix board starts with no saved settings
- **THEN** brightness is 40

### Requirement: Night dimming
When the clock is set and the local hour is in the night window, brightness SHALL be the night brightness, but only if that is lower than the normal brightness. The window SHALL start at the "dim from" hour (inclusive) and end at the "until" hour (exclusive), and it SHALL wrap past midnight when "dim from" is later than "until". When both hours are equal, there SHALL be no night window. The defaults SHALL be from 23 until 7, dimmed to 25. Night dimming SHALL NOT apply to the pixel test pattern.

#### Scenario: Window crossing midnight
- **WHEN** the window is 23 to 7 and the local time is 02:15
- **THEN** night brightness is used

#### Scenario: Window ends
- **WHEN** the window is 23 to 7 and the local time is 07:00
- **THEN** normal brightness is used

#### Scenario: Night brightness higher than normal
- **WHEN** normal brightness is 20 and night brightness is 25, during the night window
- **THEN** brightness stays at 20

#### Scenario: Clock not set
- **WHEN** the clock is not set
- **THEN** normal brightness is used

### Requirement: Current limit
Before each frame is sent, the display SHALL estimate its current. The estimate SHALL count 20 mA for each full-intensity color channel, scaled by brightness, plus 1 mA idle current for each pixel on the display. When the estimate is above the limit, the whole frame SHALL be scaled down until it fits the limit. The limit's range and default SHALL come from the board profile, and out-of-range values SHALL be clamped.

#### Scenario: All white at full brightness
- **WHEN** every pixel is full white, brightness is 255 and the limit is 2000 mA on the ring
- **THEN** the frame is dimmed so that the estimate does not exceed 2000 mA

#### Scenario: Under the limit
- **WHEN** the estimate is below the limit
- **THEN** the frame is sent at the brightness that was set

#### Scenario: Matrix limit clamped
- **WHEN** a limit of 2000 mA is requested on the matrix
- **THEN** the limit is set to 500 mA

#### Scenario: Matrix full white
- **WHEN** every pixel on the matrix is full white at brightness 255, with the default limit
- **THEN** the frame is dimmed so that the estimate does not exceed 300 mA

### Requirement: Frame rate
The lamp SHALL redraw and send a frame about every 16 ms, which is about 60 frames per second.

#### Scenario: Smooth fades
- **WHEN** text is scrolling
- **THEN** new frames are sent about 60 times a second

### Requirement: Dark at power-on
At power-on, the lamp SHALL turn off every pixel before showing anything else.

#### Scenario: Boot
- **WHEN** the lamp powers on
- **THEN** the panel is dark until the first frame is drawn

### Requirement: Current-limit range per board
The ring SHALL accept a current limit from 500 to 3000 mA, with a default of 2000. The matrix SHALL accept 100 to 500 mA, with a default of 300. The idle estimate counts 256 pixels on the ring and 64 on the matrix.

#### Scenario: Ring defaults
- **WHEN** the ring starts with no saved settings
- **THEN** the current limit is 2000 mA, and it can be set from 500 to 3000 mA

#### Scenario: Matrix defaults
- **WHEN** the matrix board starts with no saved settings
- **THEN** the current limit is 300 mA, and it can be set from 100 to 500 mA
