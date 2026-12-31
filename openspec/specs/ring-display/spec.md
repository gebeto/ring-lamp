# ring-display Specification

## Purpose

Defines the lamp's drawing surface: a 32x8 pixel ring with no edges, how text is drawn on it, and how text scrolls round it or stands still so it can be read from the front and the back.

## Requirements

### Requirement: Ring canvas
The display SHALL be a canvas 32 columns wide and 8 rows high, with row 0 at the top. Columns wrap round: a position past column 31 continues at column 0, and a negative position continues from column 31. Rows outside 0–7 SHALL be ignored.

#### Scenario: Drawing past the last column wraps
- **WHEN** a pixel is drawn at column 33, row 2
- **THEN** column 1, row 2 is lit

#### Scenario: Drawing outside the rows is ignored
- **WHEN** a pixel is drawn at row 8 or at row -1
- **THEN** no pixel on the canvas changes

### Requirement: Front and seam
The front of the ring SHALL be the line between columns 15 and 16. The seam, where column 31 meets column 0, SHALL be at the back.

#### Scenario: Text centered at the front
- **WHEN** a still text 10 columns wide is drawn at the front
- **THEN** it covers columns 11 to 20

### Requirement: Text font
Text SHALL be drawn in a 5x7 font for the printable ASCII characters (32–126), using rows 0–6, with one blank column between characters. Blank columns at the sides of each glyph SHALL be trimmed. A space SHALL be one column wide. The UTF-8 degree sign (°) SHALL have its own 3-column glyph. Any other character SHALL be drawn as `?`.

#### Scenario: Unsupported character
- **WHEN** the text contains `é`
- **THEN** a `?` is drawn in its place

#### Scenario: Degree sign
- **WHEN** the text is `21°C`
- **THEN** the degree sign is drawn as a small 3-column circle between `1` and `C`

### Requirement: Text length cap
A single line of drawn text SHALL hold at most 1200 columns. Columns past that limit SHALL be dropped silently.

#### Scenario: Overlong text is cut off
- **WHEN** a line needs more than 1200 columns
- **THEN** only the first 1200 columns are shown, and no error is reported

### Requirement: Endless scroll
Scrolling text SHALL move round the ring continuously. The text SHALL be followed by a 3-column gap, and the loop SHALL be at least 32 columns long. Between whole steps, each pixel SHALL fade from one column to the next, so the movement looks smooth.

#### Scenario: Short text
- **WHEN** a 10-column text scrolls
- **THEN** it comes round once every 32 columns of movement

#### Scenario: Long text
- **WHEN** a 100-column text scrolls
- **THEN** it comes round once every 103 columns of movement

### Requirement: Time-based scroll speed
When scrolling is driven by elapsed time, the text SHALL move at the configured speed, in columns per second. Whole-number arithmetic SHALL keep the movement smooth after days of uptime.

#### Scenario: Speed setting
- **WHEN** the speed is 8 and 1 second passes
- **THEN** the text has moved 8 columns

### Requirement: Still text front and back
Still text SHALL be drawn twice: centered on the front and centered on the seam at the back.

#### Scenario: Still text from either side
- **WHEN** the text `BUSY` is drawn still
- **THEN** one copy is centered on the front line and another is centered on the seam

### Requirement: Scrolling text enters at the seam
The seam at the back, where the panel's cable is, SHALL be where scrolling text starts. Text that appears SHALL start on a ring with none of its columns lit. Its first column SHALL come in at the seam, on the column next to it on the side the text scrolls from, and the rest SHALL follow at the text speed. Columns that have not come in yet SHALL stay dark. After its first lap, the text SHALL loop as usual.

#### Scenario: Text appearing
- **WHEN** scrolling text starts to appear
- **THEN** its first column is the only one lit when it first shows, next to the seam, and the text fills the ring from the seam round

#### Scenario: Short text after its first lap
- **WHEN** a 10-column text has come all the way round once
- **THEN** it carries on looping every 32 columns, as before

### Requirement: Scrolling text leaves at the seam
Scrolling text that leaves SHALL stop being fed in at the seam: from that moment no new column of it comes in. The columns already on the ring SHALL keep scrolling at the text speed and SHALL go out at the seam, at the end of the ring. The text is gone once its last column has passed the seam.

#### Scenario: Text running away
- **WHEN** scrolling text starts to leave
- **THEN** the dark area grows from the seam round the ring behind its last column, until no column is lit

#### Scenario: A long text leaving
- **WHEN** a 100-column text leaves part of the way through its loop
- **THEN** only the columns on the ring at that moment go round and out; the rest of the text is not shown

### Requirement: One text follows another
When scrolling text leaves and other scrolling text arrives, the arriving text SHALL come in at the seam 3 blank columns behind the last column of the leaving text, and both SHALL move at the same speed, so that they never overlap.

#### Scenario: Ticker to sign
- **WHEN** the ticker is scrolling and a scrolling sign is requested
- **THEN** the sign's first column comes in at the seam 3 columns behind the ticker's last fed column, and follows it round

### Requirement: Still text slides vertically
Still text SHALL appear by sliding up from below the bottom row into place, and SHALL leave by sliding down out of the bottom row, with both copies (front and back) and any line on the bottom row that belongs to it moving together. The slide SHALL move by fractions of a row, blending between rows, so that it has no visible steps.

#### Scenario: Still sign arrives
- **WHEN** `ON` is shown with the steady effect
- **THEN** both copies of `ON` and the underline rise from the bottom into place together

#### Scenario: Countdown leaves
- **WHEN** a running timer is stopped
- **THEN** the number and its bar slide down out of the bottom of the ring
