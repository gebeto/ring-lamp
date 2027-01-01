# timer Specification

## Purpose

Defines the countdown timer: starting and stopping it, how the time left and the progress bar are shown, the DONE signal at the end, and the return to the view that was showing before.

## Requirements

### Requirement: Starting a timer
The lamp SHALL start a countdown when it is asked for a whole number of minutes from 1 to 99. Values above 99 SHALL be clamped to 99. The view that was showing SHALL be remembered so it can come back later. Starting a timer while one is running or showing DONE SHALL restart the countdown and keep the view remembered from the first start.

#### Scenario: Timer from a sign
- **WHEN** a sign is showing and a 25-minute timer is started
- **THEN** the countdown begins at 25 minutes, and the sign is remembered

#### Scenario: Restarting a running timer
- **WHEN** a 10-minute timer is running and a 5-minute timer is started
- **THEN** the countdown restarts at 5 minutes, and the view from before the first timer is still the one remembered

### Requirement: Stopping a timer
A request for 0 minutes or fewer SHALL stop a running timer, or end a DONE display, and bring back the remembered view. If no timer is running, the request SHALL change nothing.

#### Scenario: Stop
- **WHEN** a timer is running and the user presses Stop
- **THEN** the remembered view comes back

### Requirement: Time-left display
The time left SHALL be shown as still text: front and back on a ring, once and centered on a flat display. While more than 60 seconds remain, the display SHALL show the minutes left, rounded up: in blue (#0078ff) above 5 minutes, and in orange (#ff7800) at 5 minutes or fewer. In the last 60 seconds, it SHALL show the seconds left, rounded up, in red.

#### Scenario: Many minutes left
- **WHEN** 12 min 10 s remain
- **THEN** `13` is shown in blue

#### Scenario: Few minutes left
- **WHEN** 4 min 30 s remain
- **THEN** `5` is shown in orange

#### Scenario: Last minute
- **WHEN** 42.3 seconds remain
- **THEN** `43` is shown in red

### Requirement: Progress bar
While the timer runs, the top row SHALL show a bar in the same color as the number, above it. The last lit pixel SHALL fade as the bar shrinks. On the ring, the bar SHALL be 16 pixels long, starting at column 8 and repeated starting at column 24. On a flat display, there SHALL be one bar across the full width, starting at column 0. While more than 60 seconds remain, the bar SHALL show the part of the total time that is left. In the last minute, it SHALL show the part of 60 seconds that is left.

#### Scenario: Halfway
- **WHEN** half of a 20-minute timer is left on the ring
- **THEN** 8 pixels of each 16-pixel bar are lit

#### Scenario: Last minute bar
- **WHEN** 30 seconds remain on the ring
- **THEN** each bar is half lit, in red

#### Scenario: Halfway on the matrix
- **WHEN** half of a 20-minute timer is left on the 8-column matrix
- **THEN** the 4 leftmost pixels of the top row are lit, and there is no second bar

#### Scenario: Bar above the number
- **WHEN** a timer is running on the ring
- **THEN** the bar lights on row 0 and the number on rows 1–7

### Requirement: DONE signal
When the countdown reaches zero, the lamp SHALL show `DONE` scrolling in green, with the top row pulsing green above it. After 60 seconds, it SHALL return to the remembered view.

#### Scenario: Timer ends
- **WHEN** the countdown reaches zero
- **THEN** `DONE` scrolls in green for 60 seconds, with the top row pulsing green, and then the remembered view comes back

### Requirement: Timer presets on the page
The control page SHALL offer timer buttons for 5, 10, 15, 25, 45 and 60 minutes, plus a Stop button. While a timer runs, the status text SHALL read `Timer: N min left`. When it ends, the status text SHALL read `Timer done`.

#### Scenario: Preset pressed
- **WHEN** the user presses 15
- **THEN** a 15-minute countdown starts

### Requirement: Narrow digits when the number does not fit
When the time left drawn in the normal font is wider than the display, it SHALL be drawn in narrow digits instead: each digit 3 columns wide and 7 rows high, on rows 1–7, with one blank column between digits. Every number from 1 to 99 SHALL then fit within 7 columns.

#### Scenario: Two digits on the matrix
- **WHEN** 25 minutes remain on the 8-column matrix
- **THEN** `25` is drawn in narrow digits, 7 columns wide, centered

#### Scenario: One digit on the matrix
- **WHEN** 4 minutes remain on the matrix
- **THEN** `4` is drawn in the normal font, because it fits

#### Scenario: Ring keeps the normal font
- **WHEN** 25 minutes remain on the 32-column ring
- **THEN** `25` is drawn in the normal font
