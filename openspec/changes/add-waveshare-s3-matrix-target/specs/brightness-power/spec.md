# Spec Delta

## MODIFIED Requirements

### Requirement: Brightness setting
Output brightness SHALL be set by a value from 5 to 255. Out-of-range values SHALL be clamped. The default SHALL come from the board profile: 90 on the ring and 40 on the matrix.

#### Scenario: Clamp
- **WHEN** brightness 1 is requested
- **THEN** brightness is set to 5

#### Scenario: Matrix default
- **WHEN** the matrix board starts with no saved settings
- **THEN** brightness is 40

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

## ADDED Requirements

### Requirement: Current-limit range per board
The ring SHALL accept a current limit from 500 to 3000 mA, with a default of 2000. The matrix SHALL accept 100 to 500 mA, with a default of 300. The idle estimate counts 256 pixels on the ring and 64 on the matrix.

#### Scenario: Ring defaults
- **WHEN** the ring starts with no saved settings
- **THEN** the current limit is 2000 mA, and it can be set from 500 to 3000 mA

#### Scenario: Matrix defaults
- **WHEN** the matrix board starts with no saved settings
- **THEN** the current limit is 300 mA, and it can be set from 100 to 500 mA
