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
The time left SHALL be shown as still text, front and back. While more than 60 seconds remain, the lamp SHALL show the minutes left, rounded up: in blue (#0078ff) above 5 minutes, and in orange (#ff7800) at 5 minutes or fewer. In the last 60 seconds, it SHALL show the seconds left, rounded up, in red.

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
While the timer runs, the bottom row SHALL show a bar in the same color as the number. The bar SHALL be 16 pixels long, starting at column 8 and repeated starting at column 24. The last lit pixel SHALL fade as the bar shrinks. While more than 60 seconds remain, the bar SHALL show the part of the total time that is left. In the last minute, it SHALL show the part of 60 seconds that is left.

#### Scenario: Halfway
- **WHEN** half of a 20-minute timer is left
- **THEN** 8 pixels of each 16-pixel bar are lit

#### Scenario: Last minute bar
- **WHEN** 30 seconds remain
- **THEN** each bar is half lit, in red

### Requirement: DONE signal
When the countdown reaches zero, the lamp SHALL show `DONE` scrolling in green, with the bottom row pulsing green. After 60 seconds, it SHALL return to the remembered view.

#### Scenario: Timer ends
- **WHEN** the countdown reaches zero
- **THEN** `DONE` scrolls in green for 60 seconds, and then the remembered view comes back

### Requirement: Timer presets on the page
The control page SHALL offer timer buttons for 5, 10, 15, 25, 45 and 60 minutes, plus a Stop button. While a timer runs, the status text SHALL read `Timer: N min left`. When it ends, the status text SHALL read `Timer done`.

#### Scenario: Preset pressed
- **WHEN** the user presses 15
- **THEN** a 15-minute countdown starts
