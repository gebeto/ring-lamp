# lamp-effects Specification

## Purpose

Defines the lamp's ambient lighting: three fire simulations, rainbow, plasma, a lava lamp, warm white and a single color, plus how the fire intensity setting changes the fires.

## Requirements

### Requirement: Choosing an effect
The lamp SHALL switch to lamp mode with one of these effects: `fire` (campfire), `calm` (calm fire), `blaze` (wild blaze), `rainbow`, `plasma`, `lava` (lava lamp), `warm` or `solid`. An unknown or missing effect SHALL select `warm`.

#### Scenario: Unknown effect
- **WHEN** lamp mode is requested with effect `disco`
- **THEN** the ring glows warm white

#### Scenario: Lava lamp selected
- **WHEN** lamp mode is requested with effect `lava`
- **THEN** the ring shows the lava lamp effect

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
The control page SHALL offer buttons for Campfire, Calm fire, Wild blaze, Rainbow, Plasma, Lava lamp and Warm white. It SHALL also offer a color picker with a "Use this color" button for solid, a brightness slider (5–255) and a fire intensity slider (0–100). A slider SHALL send its value about 120 ms after the user stops moving it.

#### Scenario: Moving the brightness slider
- **WHEN** the user drags the brightness slider and lets go
- **THEN** the new brightness is saved once, shortly after the movement stops

#### Scenario: Lava lamp button
- **WHEN** the user presses the Lava lamp button
- **THEN** the lamp switches to the lava lamp effect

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
