# panel-layout Specification

## Purpose

Defines how canvas pixels map to positions on the LED chain, so the same firmware works however the panel is wired and wrapped. Also defines the test pattern used to set the mapping up.

## Requirements

### Requirement: Configurable pixel mapping
Each canvas pixel SHALL go to one position in a 256-LED chain, based on four settings:
- **Corner**: the first pixel, seen from outside with the lamp upright. Values: 0 top left, 1 top right, 2 bottom left, 3 bottom right. Default: bottom right.
- **Zigzag**: every other line runs backward. Default: on.
- **By rows**: lines run round the ring instead of up and down. Default: off.
- **Turn**: 0–31 columns of rotation round the ring. Default: 0.

#### Scenario: Default wiring
- **WHEN** the defaults are in use
- **THEN** the chain starts at the bottom-right pixel, runs in columns, and every other column runs backward

#### Scenario: Turning the picture
- **WHEN** turn is set to 4
- **THEN** the whole picture moves 4 columns round the ring

### Requirement: Mapping changes apply at once
A change to a layout setting SHALL be saved, and it SHALL apply from the next frame without a restart. Out-of-range values SHALL be clamped: corner to 0–3, turn to 0–31.

#### Scenario: Change corner
- **WHEN** the user picks Top left
- **THEN** the next frame uses the new mapping, and the setting survives a reboot

### Requirement: LED color order and signal
Pixels SHALL be sent in green-red-blue order with WS2812B timing on the data pin (GPIO 4 by default).

#### Scenario: Red pixel
- **WHEN** a canvas pixel is pure red
- **THEN** that LED lights red

### Requirement: Calibration test pattern
On request, the lamp SHALL show a test pattern: `ABC` in white, centered at the front on rows 1–7, with a green line on row 0 above it. The test pattern SHALL stay until another view is chosen. Night dimming SHALL NOT apply to it.

#### Scenario: Correct wiring
- **WHEN** the layout is correct and the test is shown
- **THEN** `ABC` reads upright and left to right at the front, with the green line above it

### Requirement: Layout section on the page
The control page SHALL have a "Set up the pixels" section. It SHALL have a Show test button and controls for corner, zigzag, by rows and turn. Each control SHALL send its change as soon as it is edited.

#### Scenario: Toggle zigzag
- **WHEN** the user ticks "Every other line runs backward"
- **THEN** the new mapping is applied right away
