# board-targets Specification

## Purpose

Defines which boards the firmware builds for and the board profile each build carries: display size and shape, LED data pin and color order, and power limits. Adding a board must not change how any existing board behaves.

## Requirements

### Requirement: Supported build targets
The project SHALL build two firmware targets:
- `esp32-c3-supermini`: an ESP32-C3 Super Mini driving a 32x8 panel rolled into a ring.
- `waveshare-esp32-s3-matrix`: a Waveshare ESP32-S3-Matrix with its built-in 8x8 matrix.

Each target SHALL be built and flashed by naming its environment.

#### Scenario: Flash the matrix board
- **WHEN** the user runs the upload for the `waveshare-esp32-s3-matrix` environment with that board connected
- **THEN** the firmware is built for the ESP32-S3 and flashed to it

#### Scenario: Flash the ring
- **WHEN** the user runs the upload for the `esp32-c3-supermini` environment
- **THEN** the ring firmware is built and flashed as before

### Requirement: Board profile
Each target SHALL be built with a fixed board profile: display width, display height, display shape (`ring` or `flat`), LED data pin, LED color order, the current-limit range and default, and the default brightness. These values SHALL NOT be changeable at run time.

#### Scenario: Profile values
- **WHEN** the firmware for a target is built
- **THEN** it uses that target's width, height, shape, pin, color order and power values, and no request can change them

### Requirement: Ring profile
The `esp32-c3-supermini` profile SHALL be: 32x8, ring shape, data on GPIO 4, green-red-blue color order, current limit 500 to 3000 mA with a default of 2000, and default brightness 90. Its behavior SHALL be the same as before this target was added.

#### Scenario: Ring unchanged
- **WHEN** the ring firmware is built after the matrix target is added
- **THEN** every view, setting, range and default behaves as it did before

#### Scenario: Ring unchanged by the row shift
- **WHEN** the ring firmware is built after the row shift is removed
- **THEN** lamp effects and the test pattern light every pixel where they did before

### Requirement: Matrix profile
The `waveshare-esp32-s3-matrix` profile SHALL be: 8x8, flat shape, data on the board's matrix pin, the matrix's own color order, a current limit no higher than 500 mA with a lower default, and a low default brightness. The pin, color order and power values SHALL be confirmed on the board before the target is called finished.

#### Scenario: Colors on the matrix
- **WHEN** the matrix board shows a pure red pixel
- **THEN** that LED lights red

#### Scenario: Matrix stays cool
- **WHEN** the matrix board shows full white at the highest brightness for 10 minutes
- **THEN** the current limit keeps the estimate within the board's cap, and the board does not get hot enough to be uncomfortable to touch

#### Scenario: Matrix picture one row lower
- **WHEN** the matrix board shows a sign
- **THEN** the text lights on display rows 1–7 and the sign's line on row 0 above it, because the view draws them there, as on the ring

#### Scenario: Matrix lamp effects the right way up
- **WHEN** the matrix board shows the campfire
- **THEN** the fire's glowing base lights on the bottom display row, not the top

### Requirement: Flat display shape
A flat display SHALL be a single flat panel, read from the front only. Columns SHALL still wrap for drawing and scrolling, and text SHALL enter at the right edge and leave at the left edge, which take the place of the ring's seam.

#### Scenario: Text crossing the matrix
- **WHEN** the ticker scrolls on the 8x8 matrix
- **THEN** text comes in at the right edge and goes out at the left edge
