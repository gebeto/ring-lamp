# Spec Delta

## MODIFIED Requirements

### Requirement: Ring canvas
The display SHALL be a canvas as wide and as high as the board profile says: 32 columns by 8 rows for the ring, 8 by 8 for the matrix. Row 0 is at the top. Columns wrap round: a position past the last column continues at column 0, and a negative position continues from the last column. Rows outside the canvas SHALL be ignored.

#### Scenario: Drawing past the last column wraps
- **WHEN** a pixel is drawn at column 33, row 2 on the 32-column ring
- **THEN** column 1, row 2 is lit

#### Scenario: Wrapping on the matrix
- **WHEN** a pixel is drawn at column 9, row 2 on the 8-column matrix
- **THEN** column 1, row 2 is lit

#### Scenario: Drawing outside the rows is ignored
- **WHEN** a pixel is drawn at row 8 or at row -1
- **THEN** no pixel on the canvas changes

### Requirement: Front and seam
The front SHALL be the line at the middle of the canvas, between columns W/2-1 and W/2 for a canvas W columns wide: between columns 15 and 16 on the ring, and between columns 3 and 4 on the matrix. The seam, where the last column meets column 0, SHALL be at the back of a ring. On a flat display the seam is the pair of side edges.

#### Scenario: Text centered at the front
- **WHEN** a still text 10 columns wide is drawn at the front of the ring
- **THEN** it covers columns 11 to 20

#### Scenario: Text centered on the matrix
- **WHEN** a still text 6 columns wide is drawn on the matrix
- **THEN** it covers columns 1 to 6

### Requirement: Endless scroll
Scrolling text SHALL move round the display continuously. The text SHALL be followed by a 3-column gap, and the loop SHALL be at least as long as the display is wide. Between whole steps, each pixel SHALL fade from one column to the next, so the movement looks smooth.

#### Scenario: Short text
- **WHEN** a 10-column text scrolls on the 32-column ring
- **THEN** it comes round once every 32 columns of movement

#### Scenario: Long text
- **WHEN** a 100-column text scrolls
- **THEN** it comes round once every 103 columns of movement

#### Scenario: Short text on the matrix
- **WHEN** a 4-column text scrolls on the 8-column matrix
- **THEN** it comes round once every 8 columns of movement

### Requirement: Still text front and back
On a ring, still text SHALL be drawn twice: centered on the front and centered on the seam at the back. On a flat display, it SHALL be drawn once, centered on the front.

#### Scenario: Still text from either side
- **WHEN** the text `BUSY` is drawn still on the ring
- **THEN** one copy is centered on the front line and another is centered on the seam

#### Scenario: Still text on the matrix
- **WHEN** the text `7` is drawn still on the matrix
- **THEN** exactly one copy is drawn, centered on the matrix

### Requirement: Still text slides vertically
Still text SHALL appear by sliding up from below the bottom row into place, and SHALL leave by sliding down out of the bottom row. Every copy of it (front and back on a ring, the single copy on a flat display) and any line on the bottom row that belongs to it SHALL move together. The slide SHALL move by fractions of a row, blending between rows, so that it has no visible steps.

#### Scenario: Still sign arrives
- **WHEN** `ON` is shown with the steady effect on the ring
- **THEN** both copies of `ON` and the underline rise from the bottom into place together

#### Scenario: Countdown leaves
- **WHEN** a running timer is stopped
- **THEN** the number and its bar slide down out of the bottom of the display
