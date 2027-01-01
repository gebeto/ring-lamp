# sign Specification

## Purpose

Defines the desk-sign view: a short colored text such as ON AIR or BUSY, drawn with a matching line above the text, that scrolls, stands still or pulses until another view replaces it.

## Requirements

### Requirement: Showing a sign
The lamp SHALL show a sign when it receives sign text that is not empty, with an optional color and effect. The text SHALL be cut to 120 characters. If no valid 6-digit hex color is given, red SHALL be used. A request with empty text SHALL leave the current view unchanged.

#### Scenario: Custom sign
- **WHEN** a sign is requested with text `LUNCH`, color `00c828` and effect `scroll`
- **THEN** `LUNCH` scrolls round the ring in green

#### Scenario: Empty text
- **WHEN** a sign is requested with empty text
- **THEN** the current view keeps showing

#### Scenario: Bad color
- **WHEN** a sign is requested with color `zzz`
- **THEN** the sign is shown in red

### Requirement: Sign effects
A sign SHALL use one of three effects: `scroll` (the default), `steady` or `pulse`. An unknown effect value SHALL be treated as `scroll`.

#### Scenario: Unknown effect
- **WHEN** a sign is requested with effect `blink`
- **THEN** the sign scrolls

### Requirement: Still signs only when short
With the `steady` or `pulse` effect, a sign SHALL stand still if it is no wider than 12 columns and no wider than the display: front and back on a ring, once and centered on a flat display. A wider sign SHALL scroll at the configured text speed.

#### Scenario: Short steady sign
- **WHEN** `ON` is shown with the steady effect on the ring
- **THEN** it stands still at the front and at the back

#### Scenario: Long steady sign
- **WHEN** `MEETING` (more than 12 columns) is shown with the steady effect
- **THEN** it scrolls

#### Scenario: Steady sign wider than the matrix
- **WHEN** `ON` (11 columns) is shown with the steady effect on the 8-column matrix
- **THEN** it scrolls

#### Scenario: Steady sign that fits the matrix
- **WHEN** `!` is shown with the pulse effect on the matrix
- **THEN** it stands still once, centered, and pulses

### Requirement: Pulse
With the `pulse` effect, the text and the top line SHALL swell in brightness between about 35% and 100%, once every 3 seconds.

#### Scenario: Pulsing sign
- **WHEN** a sign is shown with the pulse effect
- **THEN** its brightness rises and falls smoothly with a 3-second period

### Requirement: Sign top line
While a sign is showing, the top row (row 0) SHALL be lit all the way round in the sign's color, at 60% brightness, above the text. With the pulse effect, the top line SHALL also pulse.

#### Scenario: Underline color
- **WHEN** a red sign is showing
- **THEN** the whole top row glows red at 60%, and the bottom row lights only where the letters reach it

### Requirement: Scrolling signs start from the beginning
A scrolling sign SHALL start from its first column at the moment it is shown: the ring starts with none of the sign's text lit, and its first column comes in at the seam. When a new sign replaces a scrolling sign, the old text SHALL scroll out at the seam and the new text SHALL follow it in from its first column.

#### Scenario: Sign replaced
- **WHEN** a new sign is shown while another sign is scrolling
- **THEN** the old sign runs out at the seam, and the new sign starts scrolling from its beginning, coming in at the seam behind the old one

#### Scenario: Sign shown over the lamp
- **WHEN** a scrolling sign is requested while a lamp effect is showing
- **THEN** the sign's first column comes in at the seam while the effect slides down

### Requirement: Preset signs
The control page SHALL offer these preset signs, all with the scroll effect: On air (`ON AIR`, red), Meeting (`MEETING`, orange-red), Busy (`BUSY`, red), Focus (`FOCUS`, purple), Back soon (`BACK SOON`, orange) and Free (`FREE`, green). The page SHALL also offer a custom sign with a color picker, limited to 60 characters, which always uses the scroll effect.

#### Scenario: Preset pressed
- **WHEN** the user presses the Focus button
- **THEN** `FOCUS` scrolls in purple (#7800ff)

### Requirement: Top line during transitions
A still sign's top line SHALL slide with its text. A scrolling sign's top line SHALL fade in over about 0.4 seconds when the sign arrives, and fade out over about 0.4 seconds when the sign starts to leave, while the text keeps scrolling out. When one sign replaces another, the two top lines SHALL cross-fade.

#### Scenario: Scrolling sign arrives
- **WHEN** a scrolling red sign is requested
- **THEN** the whole top row fades up to red at 60% within about 0.4 seconds, while the text is still coming in

#### Scenario: Red sign replaced by green sign
- **WHEN** a scrolling red sign is replaced by a scrolling green sign
- **THEN** the top line changes from red to green over about 0.4 seconds
