# mode-transitions Specification

## Purpose

Defines how the lamp moves from one view to another: each view's enter and leave animation, the old and new views animating in parallel, how their pictures are merged, and what happens when switches come quickly.

## Requirements

### Requirement: Views leave and arrive in parallel
When the lamp switches from one view to another, the old view SHALL play its leave animation and the new view SHALL play its enter animation at the same time, starting in the same frame. The new view SHALL be live from its first frame: it moves, scrolls and counts as usual while it arrives.

#### Scenario: Fire to sign
- **WHEN** the campfire is showing and a scrolling sign is requested
- **THEN** the fire starts sliding down and the sign's text starts coming in at the seam in the same frame

#### Scenario: No hard cut
- **WHEN** any view is replaced by another
- **THEN** there are frames in which parts of both views are lit, between the last frame of the old view alone and the first frame of the new view alone

### Requirement: Merging the two pictures
While two views are on the ring, each SHALL be drawn on its own, and every pixel SHALL show the brighter of the two views' values for each of red, green and blue, before brightness and the current limit are applied.

#### Scenario: Overlapping pixels
- **WHEN** the leaving view has a pixel at #ff4000 and the arriving view has the same pixel at #3080ff
- **THEN** the pixel shows #ff80ff

#### Scenario: Dark pixels
- **WHEN** one view has a pixel off and the other has it lit
- **THEN** the pixel shows the lit view's color

### Requirement: Animation for each view
Each view SHALL use this animation: lamp effects slide vertically; still text (steady or pulse sign, timer countdown) slides vertically with its bottom-row line; scrolling text (ticker, scrolling sign, DONE) enters and leaves at the seam, and its bottom-row line fades; the pixel test fades.

#### Scenario: Timer over the lamp
- **WHEN** a timer starts while a lamp effect is showing
- **THEN** the effect slides down and the countdown and its bar slide up into place

#### Scenario: DONE after the timer
- **WHEN** the countdown reaches zero
- **THEN** the countdown slides down and `DONE` comes in at the seam

#### Scenario: Pixel test
- **WHEN** the pixel test is requested
- **THEN** it fades in while the old view leaves

### Requirement: Transition timing
A vertical slide SHALL take about 0.5 seconds, and a fade about 0.4 seconds. Scrolling text SHALL take as long as it needs at the configured text speed: leaving text is gone after at most 32 columns of movement.

#### Scenario: Slide length
- **WHEN** a lamp effect replaces another view
- **THEN** it is fully in place about half a second later

#### Scenario: Text leaving at speed 8
- **WHEN** scrolling text leaves at a text speed of 8 columns a second
- **THEN** its last column is gone from the ring within about 4 seconds

### Requirement: Reversing mid-transition
If a view that is still arriving is switched away, it SHALL leave from where it has got to, with no jump. If a view that is still leaving is chosen again, it SHALL come back from where it has got to. For a sliding or fading view, this SHALL apply to its position or brightness.

#### Scenario: Fire switched away while rising
- **WHEN** the fire is halfway up and a sign is requested
- **THEN** the fire slides back down from halfway, not from the top

#### Scenario: Fire chosen again while sinking
- **WHEN** the fire is sliding down and the same fire is requested again
- **THEN** it slides back up from where it was

### Requirement: At most two views at once
No more than two views SHALL be on the ring at once. When a third view is requested during a transition, the view that was already leaving SHALL be removed at once, the view that was arriving SHALL start leaving from where it has got to, and the requested view SHALL start arriving.

#### Scenario: Three quick switches
- **WHEN** the campfire is leaving, the ticker is arriving, and a sign is requested
- **THEN** the campfire is gone, the ticker leaves from its current position, and the sign arrives

### Requirement: Only the arriving view switches views
A view that is leaving SHALL NOT switch the lamp to another view. Only the arriving or shown view MAY do that, for example DONE returning to the remembered view after 60 seconds, or the timer showing DONE when it runs out.

#### Scenario: DONE leaving
- **WHEN** DONE is leaving because a sign was requested, and DONE's 60 seconds pass while it leaves
- **THEN** the sign keeps arriving and the remembered view is not brought back

### Requirement: Switching within a view
A switch to the same view with different contents SHALL also animate: the old contents leave and the new contents arrive in parallel, each with that view's animation. A request that changes nothing visible, such as the same lamp effect again or the ticker again, SHALL NOT start a transition. A timer restarted while it runs SHALL update its numbers in place.

#### Scenario: Fire to lava
- **WHEN** the campfire is showing and the lava lamp is requested
- **THEN** the fire slides down while the lava slides up

#### Scenario: New sign text
- **WHEN** a scrolling sign `BUSY` is showing and a scrolling sign `FREE` is requested
- **THEN** `BUSY` scrolls out at the seam and `FREE` follows it in

#### Scenario: Same effect again
- **WHEN** the campfire is showing and the campfire is requested again
- **THEN** the fire keeps burning without sliding

### Requirement: First view at power-on
After the dark start at power-on, the first view SHALL arrive with its enter animation, with nothing leaving.

#### Scenario: Campfire at power-on
- **WHEN** the lamp powers on with a saved Wi-Fi network
- **THEN** the campfire slides up from the bottom of a dark ring

#### Scenario: Ticker at power-on
- **WHEN** the lamp powers on with the setup network open
- **THEN** the ticker comes in at the seam onto a dark ring

### Requirement: Brightness during a transition
Night dimming during a transition SHALL follow the arriving view. The state line on the page SHALL describe the arriving view from the moment it is requested.

#### Scenario: Leaving the pixel test at night
- **WHEN** the pixel test is replaced by the ticker during the night window
- **THEN** the merged picture is dimmed to the night brightness from the start of the transition

#### Scenario: State line
- **WHEN** a sign is requested while the campfire is showing
- **THEN** the page's state line reads `Showing the sign ...` at once, while the fire is still sliding down

### Requirement: Frame rate during transitions
Drawing both views and merging them SHALL fit in the 16 ms frame interval, so the lamp holds about 60 frames a second during transitions, including lava to or from another effect.

#### Scenario: Lava leaving
- **WHEN** the lava lamp slides down while the ticker comes in
- **THEN** the lamp still sends a frame about every 16 ms
