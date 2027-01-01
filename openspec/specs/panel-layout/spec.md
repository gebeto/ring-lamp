# panel-layout Specification

## Purpose

Defines how canvas pixels map to positions on the LED chain, so the same firmware works however the panel is wired and wrapped. Also defines the test pattern used to set the mapping up.

## Requirements

### Requirement: Configurable pixel mapping
Each canvas pixel SHALL go to one position in the LED chain, one LED per canvas pixel, based on four settings:
- **Corner**: the first pixel, seen from outside with the display upright. Values: 0 top left, 1 top right, 2 bottom left, 3 bottom right.
- **Zigzag**: every other line runs backward.
- **By rows**: lines run across the display instead of up and down.
- **Turn**: 0 to W-1 columns of rotation, for a canvas W columns wide. Default: 0.

#### Scenario: Default wiring
- **WHEN** the ring's defaults are in use
- **THEN** the chain starts at the bottom-right pixel, runs in columns, and every other column runs backward

#### Scenario: Turning the picture
- **WHEN** turn is set to 4
- **THEN** the whole picture moves 4 columns round

### Requirement: Mapping changes apply at once
A change to a layout setting SHALL be saved, and it SHALL apply from the next frame without a restart. Out-of-range values SHALL be clamped: corner to 0–3, and turn to 0 through W-1 for a canvas W columns wide.

#### Scenario: Change corner
- **WHEN** the user picks Top left
- **THEN** the next frame uses the new mapping, and the setting survives a reboot

#### Scenario: Turn past the width on the matrix
- **WHEN** turn 12 is requested on the 8-column matrix
- **THEN** turn is set to 7

### Requirement: LED color order and signal
Pixels SHALL be sent with WS2812B timing, on the data pin and in the color order that the board profile gives: green-red-blue on GPIO 4 for the ring, and the matrix's own order and pin for the matrix.

#### Scenario: Red pixel
- **WHEN** a canvas pixel is pure red
- **THEN** that LED lights red, on either board

### Requirement: Calibration test pattern
On request, the display SHALL show a test pattern: white letters centered at the front on rows 1–7, with a green line on row 0 above them. The letters SHALL be `ABC` when they fit the display's width and `F` when they don't. The test pattern SHALL stay until another view is chosen. Night dimming SHALL NOT apply to it. These rows are display rows: the row shift SHALL NOT move the test pattern.

#### Scenario: Correct wiring
- **WHEN** the layout is correct and the test is shown on the ring
- **THEN** `ABC` reads upright and left to right at the front, with the green line above it

#### Scenario: Test on the matrix
- **WHEN** the layout and color order are correct and the test is shown on the matrix
- **THEN** a white `F` reads upright and not mirrored, with a green line above it

#### Scenario: Test unaffected by the row shift
- **WHEN** the test is shown on the matrix, whose row shift is 1
- **THEN** the green line lights on the top display row and the `F` on the 7 rows below it, with no part of the `F` wrapped to the top

#### Scenario: Wrong color order
- **WHEN** the test is shown and the line above the letters lights red instead of green
- **THEN** the board profile's color order is wrong

### Requirement: Layout section on the page
The control page SHALL have a "Set up the pixels" section. It SHALL have a Show test button and controls for corner, zigzag, by rows and turn. Each control SHALL send its change as soon as it is edited.

#### Scenario: Toggle zigzag
- **WHEN** the user ticks "Every other line runs backward"
- **THEN** the new mapping is applied right away

### Requirement: Layout defaults per board
The defaults for corner, zigzag and by rows SHALL come from the board profile. On the ring they SHALL be bottom right, zigzag on and by rows off. On the matrix they SHALL match how its LEDs are wired, so that no layout setting needs changing.

#### Scenario: Matrix default wiring
- **WHEN** the matrix starts with no saved settings and the test pattern is shown
- **THEN** the pattern reads correctly without changing any layout setting

#### Scenario: Ring defaults kept
- **WHEN** the ring starts with no saved settings
- **THEN** corner is bottom right, zigzag is on and by rows is off

#### Scenario: Saved settings keep the row shift
- **WHEN** the matrix starts with saved layout settings from before this change
- **THEN** those settings still apply, and the picture is moved down one row on top of them

### Requirement: Row shift
The pixel mapping SHALL move the whole picture down by the board profile's row shift: canvas row y SHALL light on display row (y + shift) mod H, for a display H rows high. Rows pushed past the bottom SHALL wrap round to the top. The shift SHALL apply to every view, transition and effect, and SHALL NOT be changeable at run time.

#### Scenario: Text moved down on the matrix
- **WHEN** a still text is shown on the matrix, whose row shift is 1
- **THEN** the letters light on display rows 1–7 instead of 0–6

#### Scenario: Bottom row wraps to the top
- **WHEN** the sign view with its underline is shown on the matrix
- **THEN** the underline that the view draws on its bottom row lights on the top display row, above the letters

#### Scenario: No shift on the ring
- **WHEN** any view is shown on the ring, whose row shift is 0
- **THEN** every pixel lights where it did before this change
