# lamp-effects Specification

## Purpose

Defines the lamp's ambient lighting: three fire simulations, rainbow, plasma, a lava lamp, an aurora, a police light, warm white and a single color, plus how the fire intensity setting changes the fires.

## Requirements

### Requirement: Choosing an effect
The lamp SHALL switch to lamp mode with one of these effects: `fire` (campfire), `calm` (calm fire), `blaze` (wild blaze), `rainbow`, `plasma`, `lava` (lava lamp), `aurora`, `police`, `rings` (rising rings), `bounce` (bouncing rings), `warm` or `solid`. An unknown or missing effect SHALL select `warm`.

#### Scenario: Unknown effect
- **WHEN** lamp mode is requested with effect `disco`
- **THEN** the ring glows warm white

#### Scenario: Lava lamp selected
- **WHEN** lamp mode is requested with effect `lava`
- **THEN** the ring shows the lava lamp effect

#### Scenario: Aurora selected
- **WHEN** lamp mode is requested with effect `aurora`
- **THEN** the ring shows the aurora effect

#### Scenario: Police selected
- **WHEN** lamp mode is requested with effect `police`
- **THEN** the ring shows the police light effect

#### Scenario: Rising rings selected
- **WHEN** lamp mode is requested with effect `rings`
- **THEN** the ring shows the rising rings effect

#### Scenario: Bouncing rings selected
- **WHEN** lamp mode is requested with effect `bounce`
- **THEN** the ring shows the bouncing rings effect

### Requirement: Fire effects
The three fire effects SHALL draw flames that rise from the bottom of the ring all the way round, with a glowing base that never goes out. Flame tongues SHALL change height and drift, gusts SHALL lean the flames sideways and push them round the ring, and sparks SHALL rise and fade. Fire colors SHALL run from dark red through orange to a bright yellow-orange, and SHALL never reach white.

#### Scenario: Calm fire and wild blaze
- **WHEN** calm fire, campfire and wild blaze are compared
- **THEN** calm fire is lower and slower than campfire, and wild blaze is taller and faster, with more gusts and sparks

#### Scenario: Campfire
- **WHEN** the campfire effect is selected
- **THEN** flickering flames of varying height move round the whole ring, with occasional sparks

#### Scenario: Resume without a jump
- **WHEN** drawing pauses for longer than 0.1 s
- **THEN** the fire carries on as if only 0.1 s had passed

### Requirement: Fire intensity
The fire intensity setting, from 0 to 100, SHALL scale the fire effects: higher values give taller flames, more frequent changes, gusts and sparks, and more flicker. It SHALL NOT affect the other effects.

#### Scenario: Low intensity
- **WHEN** the fire intensity is 0
- **THEN** the flames are smaller and calmer than at 100

### Requirement: Rainbow
The rainbow effect SHALL spread a full hue cycle round the ring with no visible seam, tilted slightly from row to row. It SHALL rotate through the hues over about 14 seconds.

#### Scenario: Rainbow is seamless
- **WHEN** the rainbow effect is showing
- **THEN** the colors at columns 31 and 0 blend with no visible step

### Requirement: Plasma
The plasma effect SHALL show slowly moving waves of color and brightness that join up round the ring with no visible seam. The hue SHALL center on blue and swing toward green at one extreme and magenta at the other.

#### Scenario: Plasma
- **WHEN** the plasma effect is selected
- **THEN** waves, mostly blue, move slowly round the ring, with green and magenta at their peaks and troughs

### Requirement: Lava lamp wax
The lava lamp effect SHALL show glowing wax on a black background: only wax is lit, and every pixel away from the wax is fully off. A thin pool of wax SHALL lie along the bottom of the ring, and blobs SHALL leave it, rise, linger near the top, sink and rejoin it. Blobs SHALL blend smoothly where they meet, and the effect SHALL join up round the ring with no visible seam.

#### Scenario: Only wax glows
- **WHEN** no blob or pool wax is near a pixel
- **THEN** that pixel is fully off (black)

#### Scenario: Pool on the bottom
- **WHEN** the lava lamp effect is showing
- **THEN** wax glows along the bottom row, with a slowly rippling surface that thins to dark in places instead of forming one solid stripe

#### Scenario: Blobs leave and rejoin the pool
- **WHEN** the lava lamp effect is watched for half a minute
- **THEN** blobs bulge up out of the pool, pinch off and rise, and sinking blobs melt back into the pool instead of vanishing

#### Scenario: Blobs move at lava lamp pace
- **WHEN** a blob rises from the pool to the top
- **THEN** the trip takes a few seconds (roughly 2 to 6), speeding up after it leaves the pool and slowing near the top, with no sudden jumps

#### Scenario: Sinking is slower than rising
- **WHEN** a blob's rise and its later sink are compared
- **THEN** the sink takes longer than the rise

#### Scenario: Shape follows motion
- **WHEN** a blob is rising quickly
- **THEN** it looks taller than it is wide, and it looks wider and flatter while it lingers near the top

#### Scenario: Color follows temperature
- **WHEN** a blob that just left the pool is compared with one that has lingered at the top
- **THEN** the fresh blob is bright orange to yellow-orange and the cooled blob is a dimmer deep red, and neither is ever white

#### Scenario: Blobs merge
- **WHEN** two blobs pass close to each other
- **THEN** they blend into one larger glowing shape instead of overlapping with a hard edge

#### Scenario: Clean edges
- **WHEN** a blob moves slowly across a pixel at its edge
- **THEN** that pixel fades smoothly to fully off, without lingering at a faint level or flickering on and off

#### Scenario: Seamless round the ring
- **WHEN** a blob crosses between columns 31 and 0
- **THEN** it moves across with no visible step or cut

#### Scenario: Resume without a jump
- **WHEN** drawing pauses for longer than 0.1 s
- **THEN** the wax carries on as if only 0.1 s had passed

#### Scenario: Fire intensity has no effect
- **WHEN** the fire intensity setting is changed while the lava lamp is showing
- **THEN** the lava lamp looks and moves the same

#### Scenario: Keeps the frame rate
- **WHEN** the lava lamp effect is drawn on the lamp
- **THEN** drawing a frame takes well under the 16 ms frame interval, so the lamp holds about 60 frames a second

### Requirement: Warm white and solid color
The warm effect SHALL light every pixel #ff8a2a. The solid effect SHALL light every pixel with the requested color, or #ff8a2a when no valid color is given.

#### Scenario: Solid color
- **WHEN** solid is requested with color `3060ff`
- **THEN** every pixel shows #3060ff, before brightness and the current limit are applied

### Requirement: Lamp controls on the page
The control page SHALL offer buttons for Campfire, Calm fire, Wild blaze, Rainbow, Plasma, Lava lamp, Aurora, Police and Warm white. It SHALL also offer a color picker with a "Use this color" button for solid, a rising rings row, a brightness slider (5–255) and a fire intensity slider (0–100). A slider SHALL send its value about 120 ms after the user stops moving it.

#### Scenario: Moving the brightness slider
- **WHEN** the user drags the brightness slider and lets go
- **THEN** the new brightness is saved once, shortly after the movement stops

#### Scenario: Lava lamp button
- **WHEN** the user presses the Lava lamp button
- **THEN** the lamp switches to the lava lamp effect

#### Scenario: Aurora button
- **WHEN** the user presses the Aurora button
- **THEN** the lamp switches to the aurora effect

#### Scenario: Police button
- **WHEN** the user presses the Police button
- **THEN** the lamp switches to the police light effect

### Requirement: Campfire at start-up
When the lamp starts with a saved Wi-Fi network, it SHALL show lamp mode with the campfire effect, exactly as if `/api/lamp?effect=fire` had been requested. The campfire SHALL use the saved brightness and fire intensity. The effect that was showing before the restart SHALL NOT be restored.

#### Scenario: Power on
- **WHEN** the lamp powers on with a saved Wi-Fi network
- **THEN** the ring shows the campfire, and the page's state line reads `Lamp on`

#### Scenario: Previous effect not restored
- **WHEN** the lamp is showing the lava lamp and is power-cycled
- **THEN** it starts on the campfire

#### Scenario: Saved fire intensity applies
- **WHEN** the fire intensity was set to 80 and the lamp is power-cycled
- **THEN** the start-up campfire is drawn at intensity 80

#### Scenario: Timer over the start-up campfire
- **WHEN** a timer is started while the start-up campfire is showing, and it is then stopped
- **THEN** the campfire comes back

### Requirement: Effects slide up to appear and down to leave
A lamp effect SHALL appear by sliding up from below the bottom row into place, and SHALL leave by sliding down out of the bottom row. The whole picture SHALL move as one, rows that are not yet on the ring SHALL stay dark, and the effect SHALL keep moving while it slides. This SHALL apply to every lamp effect.

#### Scenario: Campfire appears
- **WHEN** the campfire is requested while the ticker is showing
- **THEN** the flames rise into view from the bottom of the ring, still flickering, until the fire is in its usual place

#### Scenario: Solid color leaves
- **WHEN** a solid color is showing and a sign is requested
- **THEN** the color moves down and goes out of the bottom row, leaving the top rows dark first

#### Scenario: Lava keeps moving while it slides
- **WHEN** the lava lamp is sliding in
- **THEN** its blobs keep rising and sinking during the slide

### Requirement: Smooth slide between rows
The slide SHALL move by fractions of a row: between whole rows, each pixel SHALL blend between the rows above and below, so that the slide has no visible steps even though the ring is only 8 rows high.

#### Scenario: Halfway through a row
- **WHEN** a warm white effect has slid half a row into view
- **THEN** the bottom row glows at about half its full warm white

### Requirement: Switching from one effect to another
Switching from one lamp effect to another SHALL slide the old effect down while the new one slides up, in parallel. Each SHALL keep its own motion: the outgoing fire keeps flickering while it sinks. Choosing a new solid color while a solid color is showing SHALL do the same, and so SHALL choosing a new color or line count while rising rings are showing.

#### Scenario: Calm fire to wild blaze
- **WHEN** the calm fire is showing and the wild blaze is requested
- **THEN** the calm fire sinks out of the bottom while the blaze rises into place, both still moving

#### Scenario: New solid color
- **WHEN** solid `3060ff` is showing and solid `ff0000` is requested
- **THEN** the blue slides down while the red slides up

#### Scenario: New ring count
- **WHEN** rising rings with 1 line are showing and rings with 3 lines in the same color are requested
- **THEN** the single line slides down while the three lines slide up

#### Scenario: Same rings again
- **WHEN** rising rings are showing and rings with the same color and line count are requested
- **THEN** the rings keep rising with no slide

### Requirement: Aurora curtains on a dark sky
The aurora effect SHALL show soft curtains of light on a dark sky. Pixels away from any curtain SHALL be fully off. Each curtain SHALL be brightest along its lower edge and fade out toward its top, and its lower edge SHALL ripple up and down along the curtain instead of lying flat. There SHALL be gaps of dark sky between curtains.

#### Scenario: Dark sky between curtains
- **WHEN** the aurora effect is showing
- **THEN** some columns are fully off, between the lit curtains

#### Scenario: Bright lower edge
- **WHEN** a lit column is looked at from bottom to top
- **THEN** its brightest pixel is near the curtain's lower edge and the pixels above it get dimmer toward the top

#### Scenario: Wavy lower edge
- **WHEN** one curtain is looked at across its width
- **THEN** its lower edge is higher in some columns than in others

### Requirement: Aurora colors
Aurora colors SHALL run from green at a curtain's lower edge through teal to violet toward its top. Green SHALL be the strongest color overall. The effect SHALL never show white, and SHALL never show warm colors (red, orange or yellow) on their own.

#### Scenario: Green edge, violet top
- **WHEN** a tall curtain is showing
- **THEN** its lower edge is green and its top is violet, with teal between

#### Scenario: Never white
- **WHEN** the aurora is at its brightest
- **THEN** no pixel is white: at least one color channel stays well below the brightest one

### Requirement: Aurora motion
The curtains SHALL drift slowly round the ring and change slowly in height, brightness and shape, so the picture never repeats in an obvious loop. Faint vertical rays SHALL shimmer along the curtains, faster than the curtains move but never as a flicker between frames. Every change SHALL be smooth, with no jumps.

#### Scenario: Slow drift
- **WHEN** the aurora is watched for 10 seconds
- **THEN** the curtains have moved round the ring by a few columns and have changed shape, without any sudden jump

#### Scenario: Rays shimmer
- **WHEN** one curtain is watched for a few seconds
- **THEN** thin vertical streaks of slightly brighter and dimmer light move along it

#### Scenario: Clean edges
- **WHEN** the edge of a curtain moves slowly across a pixel
- **THEN** that pixel fades smoothly to fully off, without lingering at a faint level or flickering on and off

#### Scenario: Resume without a jump
- **WHEN** drawing pauses for longer than 0.1 s
- **THEN** the aurora carries on as if only 0.1 s had passed

### Requirement: Aurora is seamless round the ring
On the ring, the aurora SHALL join up round the ring with no visible seam: curtains and rays SHALL cross between columns 31 and 0 with no step or cut.

#### Scenario: Curtain crosses the seam
- **WHEN** a curtain drifts across from column 31 to column 0
- **THEN** it moves across with no visible step or cut

### Requirement: Aurora cost and settings
The fire intensity setting SHALL NOT affect the aurora. Drawing an aurora frame SHALL take well under the 16 ms frame interval on both boards, so the lamp holds about 60 frames a second.

#### Scenario: Fire intensity has no effect
- **WHEN** the fire intensity setting is changed while the aurora is showing
- **THEN** the aurora looks and moves the same

#### Scenario: Keeps the frame rate
- **WHEN** the aurora effect is drawn on the ring
- **THEN** drawing a frame takes well under 16 ms, so the lamp holds about 60 frames a second

### Requirement: Police light bar
The police effect SHALL light a bar across the top two rows: one half of the columns blue (#0000ff) and the other half red (#ff0000). Under the half that is lit, the row below the bar SHALL glow faintly in the same color, at well under half the bar's brightness. Every row below that SHALL be fully off. No pixel SHALL ever mix red and blue into purple, except within the one column at each border.

#### Scenario: Bar on top
- **WHEN** the police effect is showing and both halves are lit
- **THEN** rows 0 and 1 are half blue and half red, row 2 glows dimly in the color above it, and rows 3 to 7 are fully off

#### Scenario: Only red and blue
- **WHEN** any column away from a border is looked at
- **THEN** its lit pixels are pure red or pure blue, never white or purple

### Requirement: Police light spins
The two halves SHALL spin round the ring together at about 1.5 turns a second, always in the same direction, with the halves staying opposite each other. Each border between red and blue SHALL move smoothly: the border column SHALL blend between the two colors by how far the border has crossed it, so the spin shows no steps. On the ring, the halves SHALL cross between columns 31 and 0 with no step or cut.

#### Scenario: Fast spin
- **WHEN** the police effect is watched for 2 seconds
- **THEN** each color has gone round the ring about three times

#### Scenario: Smooth border
- **WHEN** a border is halfway across a column
- **THEN** that column shows about half of each color's brightness, not a jump from one color to the other

#### Scenario: Seamless round the ring
- **WHEN** a half crosses from column 31 to column 0
- **THEN** it moves across with no visible step or cut

### Requirement: Police light strobes
While spinning, the halves SHALL flash in alternating double flashes: the red half flashes twice, then the blue half flashes twice, then a short dark gap, and then the pattern repeats. It SHALL repeat about every 0.6 seconds. The half that is not flashing SHALL be dark. Each flash SHALL switch fully on and fully off, with no slow fade.

#### Scenario: Alternating double flashes
- **WHEN** the police effect is watched for one second
- **THEN** red flashes twice, then blue flashes twice, with a short dark pause, and the pattern starts again

#### Scenario: One color at a time
- **WHEN** the red half is flashing
- **THEN** the blue half is dark, and the other way round

#### Scenario: Spin continues through the flashes
- **WHEN** the red half flashes, then blue, then red again
- **THEN** each flash appears further round the ring than the last, as the bar keeps spinning while dark

### Requirement: Police light on a flat panel
On a flat panel, the police effect SHALL draw the same bar over the panel's width: half the columns blue and half red. Instead of spinning round, the halves SHALL scroll sideways at the same angular speed, wrapping from one side edge to the other.

#### Scenario: Matrix board
- **WHEN** the police effect is showing on the 8x8 matrix
- **THEN** the top two rows show 4 columns of blue and 4 of red, which scroll sideways and wrap from one edge to the other, flashing in the same pattern as on the ring

### Requirement: Police light cost and settings
The fire intensity setting and the solid color SHALL NOT affect the police effect. Drawing a police frame SHALL take well under the 16 ms frame interval on both boards, so the lamp holds about 60 frames a second. After drawing pauses, the spin and strobe SHALL carry on as if only 0.1 s had passed.

#### Scenario: Fire intensity has no effect
- **WHEN** the fire intensity setting is changed while the police effect is showing
- **THEN** the police effect looks and moves the same

#### Scenario: Keeps the frame rate
- **WHEN** the police effect is drawn on the ring
- **THEN** drawing a frame takes well under 16 ms, so the lamp holds about 60 frames a second

#### Scenario: Slides with the bar
- **WHEN** the police effect slides in from the ticker
- **THEN** the flashing, spinning bar rises from the bottom row to the top two rows, and keeps spinning and flashing during the slide

### Requirement: Rising rings look
The rising rings effect SHALL draw one or more lines, each one row high and lit across every column, in a single color on a dark background. Every pixel that is not part of a line SHALL be fully off. On the ring each line forms a closed ring; on a flat panel it spans the panel's full width.

#### Scenario: Full-width line
- **WHEN** rising rings with 1 line are showing and the line sits exactly on a row
- **THEN** every column of that row is lit in the chosen color and every other row is fully off

#### Scenario: Matrix board
- **WHEN** rising rings are showing on the 8x8 matrix
- **THEN** each line lights all 8 columns of its row

### Requirement: Rising rings motion
Each line SHALL rise at a steady speed of 14 rows a second, from the bottom row to the top row in about 0.5 seconds, leave through the top and come back in at the bottom, in an endless loop. A line SHALL move by fractions of a row: between rows it SHALL be shared between the two rows by how far it has moved, so the motion shows no steps. After drawing pauses, the rings SHALL carry on as if only 0.1 s had passed.

#### Scenario: Steady rise
- **WHEN** one line is watched from the bottom row
- **THEN** it reaches the top row about 0.5 seconds later, moving at the same speed the whole way

#### Scenario: Halfway between rows
- **WHEN** a line is halfway between two rows
- **THEN** both rows glow at about half the line's full brightness

#### Scenario: Loops round
- **WHEN** a line leaves through the top row
- **THEN** it comes back in through the bottom row, with no jump in the spacing between lines

#### Scenario: Resume without a jump
- **WHEN** drawing pauses for longer than 0.1 s
- **THEN** the rings carry on as if only 0.1 s had passed

### Requirement: Rising rings stay smooth
The rings SHALL move as smoothly as scrolling text. Each frame a line SHALL move by the time since the last frame times the speed, with no rounding error that builds up over time. Timekeeping SHALL use whole numbers, like text scrolling, so the motion stays as even after days of running as in the first minute.

#### Scenario: Even steps
- **WHEN** frames arrive 16 ms apart while one line rises
- **THEN** the line moves the same distance, about 0.22 rows, every frame, within 1/256 of a row

#### Scenario: After a long run
- **WHEN** the rings have been showing for 3 days without a break
- **THEN** each line still moves in even steps, with no stutter, at the same speed as when the rings started

#### Scenario: Spacing holds
- **WHEN** rings with 3 lines have been showing for a long time
- **THEN** the lines are still evenly spaced, 8 / 3 rows apart, with no drift between them

### Requirement: Rising rings color
The rings SHALL use the color given with the request, as `rrggbb` hex, parsed the same way as a sign's text color. With no valid color they SHALL use #ff8a2a.

#### Scenario: Chosen color
- **WHEN** rings are requested with color `00ff80`
- **THEN** a line that sits exactly on a row shows #00ff80, before brightness and the current limit are applied

#### Scenario: No color
- **WHEN** rings are requested with no color or with color `zzz`
- **THEN** the lines are #ff8a2a

### Requirement: Rising rings line count
The number of lines rising at once SHALL be set by the request, from 1 to 4. The lines SHALL be spaced evenly over the height of the display, one every 8 / count rows on the 8-row boards, so that there is always a dark gap between two lines. A missing or non-numeric count SHALL mean 1; a count outside 1 to 4 SHALL be clamped into that range.

#### Scenario: Two lines
- **WHEN** rings are requested with 2 lines
- **THEN** two lines rise together, 4 rows apart, with dark rows between them

#### Scenario: Four lines
- **WHEN** rings are requested with 4 lines
- **THEN** four lines rise together, 2 rows apart, and when they sit exactly on rows, every other row is dark

#### Scenario: Count out of range
- **WHEN** rings are requested with 9 lines
- **THEN** 4 lines rise

#### Scenario: No count
- **WHEN** rings are requested with no line count
- **THEN** 1 line rises

### Requirement: Rising rings settings and cost
The fire intensity setting SHALL NOT affect the rising rings. The rings SHALL slide in and out like every other lamp effect, still rising during the slide. Drawing a frame SHALL take well under the 16 ms frame interval on both boards.

#### Scenario: Fire intensity has no effect
- **WHEN** the fire intensity setting is changed while the rings are showing
- **THEN** the rings look and move the same

#### Scenario: Rises while sliding in
- **WHEN** the rings slide in from the ticker
- **THEN** the lines keep rising during the slide

### Requirement: Rising rings controls on the page
The Lamp section of the control page SHALL offer a rising rings row with its own color picker (starting at #ff8a2a), a line count choice of 1, 2, 3 or 4 (starting at 1) and a "Rising rings" button. The button SHALL request the rings effect with the picked color and line count.

#### Scenario: Show rings from the page
- **WHEN** the user picks #00ff80 and 3 lines and presses "Rising rings"
- **THEN** the lamp shows three rising lines in #00ff80

### Requirement: Bouncing rings look
The bouncing rings effect SHALL draw one or more lines, each one row high and lit across every column, in a single color on a dark background. Every pixel that is not part of a line SHALL be fully off. Where two lines overlap, their rows SHALL add up, and a row SHALL never be brighter than the line's full color.

#### Scenario: Full-width line
- **WHEN** bouncing rings with 1 line are showing and the line sits exactly on a row
- **THEN** every column of that row is lit in the chosen color and every other row is fully off

#### Scenario: Matrix board
- **WHEN** bouncing rings are showing on the 8x8 matrix
- **THEN** each line lights all 8 columns of its row

#### Scenario: Lines overlap
- **WHEN** two lines sit exactly on the same row
- **THEN** that row shows the chosen color at full strength, not brighter

### Requirement: Bouncing rings motion
Each line SHALL bounce between the bottom row and the top row and never leave the display. It SHALL slow to a stop at each end and be fastest halfway, following a sine curve. One full bounce, bottom to top and back, SHALL take 1 s. Between rows a line SHALL be shared between the two rows by how far it has moved, so the motion shows no steps. After drawing pauses, it SHALL carry on as if only 0.1 s had passed.

#### Scenario: Bottom to top
- **WHEN** one line is watched from the moment it sits on the bottom row
- **THEN** it reaches the top row about 0.5 seconds later, and is back on the bottom row about 1 second after it started

#### Scenario: Eases at the ends
- **WHEN** a line's speed is compared near the top or bottom row and halfway up
- **THEN** it moves slowest near the ends, stops for an instant as it turns, and moves fastest halfway up

#### Scenario: Never leaves the display
- **WHEN** a line reaches the top row
- **THEN** it turns and moves back down, and no part of it appears at the bottom row

#### Scenario: Halfway between rows
- **WHEN** a line is halfway between two rows
- **THEN** both rows glow at about half the line's full brightness

#### Scenario: Resume without a jump
- **WHEN** drawing pauses for longer than 0.1 s
- **THEN** the lines carry on as if only 0.1 s had passed

### Requirement: Bouncing rings stay smooth
A line's height SHALL depend only on where it is in its bounce, worked out from whole-number time, with no rounding error that builds up. The motion SHALL stay as even after days of running as in the first minute.

#### Scenario: No stutter
- **WHEN** frames arrive 16 ms apart while one line bounces
- **THEN** the distance it moves changes gradually from frame to frame, with no sudden jumps or pauses other than the turns at the ends

#### Scenario: After a long run
- **WHEN** the bouncing rings have been showing for 3 days without a break
- **THEN** each line still moves smoothly, and a full bounce still takes 1 s

#### Scenario: Spacing holds
- **WHEN** bouncing rings with 3 lines have been showing for a long time
- **THEN** the lines are still a third of a bounce apart, with no drift between them

### Requirement: Bouncing rings color
The bouncing rings SHALL use the color given with the request, as `rrggbb` hex, parsed the same way as a sign's text color. With no valid color they SHALL use #ff8a2a.

#### Scenario: Chosen color
- **WHEN** bouncing rings are requested with color `00ff80`
- **THEN** a line that sits exactly on a row shows #00ff80, before brightness and the current limit are applied

#### Scenario: No color
- **WHEN** bouncing rings are requested with no color or with color `zzz`
- **THEN** the lines are #ff8a2a

### Requirement: Bouncing rings line count
The number of lines bouncing at once SHALL be set by the request, from 1 to 4. The lines SHALL share the same 1 s bounce and be spread evenly through it, one every 1 / count of a bounce, so they pass through each other. A missing or non-numeric count SHALL mean 1; a count outside 1 to 4 SHALL be clamped into that range.

#### Scenario: Two lines
- **WHEN** bouncing rings are requested with 2 lines
- **THEN** when one line is on the bottom row the other is on the top row, and they pass each other halfway up

#### Scenario: Four lines
- **WHEN** bouncing rings are requested with 4 lines
- **THEN** four lines bounce, each a quarter of a bounce behind the one before, crossing each other as they go up and down

#### Scenario: Count out of range
- **WHEN** bouncing rings are requested with 9 lines
- **THEN** 4 lines bounce

#### Scenario: No count
- **WHEN** bouncing rings are requested with no line count
- **THEN** 1 line bounces

#### Scenario: Changing the count
- **WHEN** bouncing rings are showing and are requested again with a different line count or color
- **THEN** the new rings slide in as a new effect

### Requirement: Bouncing rings settings and cost
The fire intensity setting SHALL NOT affect the bouncing rings. They SHALL slide in and out like every other lamp effect, still bouncing during the slide. Drawing a frame SHALL take well under the 16 ms frame interval on both boards.

#### Scenario: Fire intensity has no effect
- **WHEN** the fire intensity setting is changed while the bouncing rings are showing
- **THEN** the rings look and move the same

#### Scenario: Bounces while sliding in
- **WHEN** the bouncing rings slide in from the ticker
- **THEN** the lines keep bouncing during the slide

### Requirement: Bouncing rings controls on the page
The rings row in the Lamp section of the control page SHALL also offer a "Bouncing rings" button. It SHALL request the bounce effect with the color and line count picked in that row, the same ones the "Rising rings" button uses.

#### Scenario: Show bouncing rings from the page
- **WHEN** the user picks #00ff80 and 3 lines in the rings row and presses "Bouncing rings"
- **THEN** the lamp shows three bouncing lines in #00ff80
