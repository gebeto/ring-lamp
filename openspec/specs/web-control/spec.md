# web-control Specification

## Purpose

Defines the lamp's local HTTP interface: the control page it serves, the API endpoints the page and other clients use to change views and settings, and the state JSON they return.

## Requirements

### Requirement: Control page
The lamp SHALL serve its control page at `/` on port 80, as UTF-8 HTML. The page SHALL work on a phone, follow the system light or dark theme, and need no external resources.

#### Scenario: Open the page
- **WHEN** a browser opens `/`
- **THEN** the control page loads from the lamp alone

### Requirement: No authentication
The HTTP interface SHALL NOT require authentication. Any client that can reach the lamp SHALL be able to use every endpoint.

#### Scenario: Unauthenticated change
- **WHEN** any device on the same network calls `/api/set?bright=50`
- **THEN** the brightness changes

### Requirement: View endpoints
The lamp SHALL accept these requests that change the view, with parameters in the query string:
- `/api/ticker`: show the ticker.
- `/api/sign?text=&color=&fx=`: show a sign.
- `/api/timer?min=`: start a timer (0–99, where 0 stops it).
- `/api/lamp?effect=&color=&lines=`: show a lamp effect. `lines` is used only by the `rings` and `bounce` effects.
- `/api/test`: show the pixel test pattern.

Each SHALL reply with the state JSON.

#### Scenario: Show ticker
- **WHEN** a client requests `/api/ticker`
- **THEN** the ticker is shown, and the reply is the state JSON

#### Scenario: Show rising rings
- **WHEN** a client requests `/api/lamp?effect=rings&color=00ff80&lines=2`
- **THEN** two green lines rise up the lamp, and the reply is the state JSON

#### Scenario: Show bouncing rings
- **WHEN** a client requests `/api/lamp?effect=bounce&color=00ff80&lines=2`
- **THEN** two green lines bounce up and down the lamp, and the reply is the state JSON

### Requirement: Settings endpoint
`/api/set` SHALL accept any mix of these parameters: `text`, `city`, `units` (`c` or `f`), `bright`, `nb`, `nf`, `nt`, `ma`, `speed`, `fire`, `corner`, `turn`, `zig` and `rows` (`1` means on). It SHALL clamp each value to its range, save only the parameters that are present, and reply with the state JSON. An empty value for `bright`, `nb`, `nf`, `nt`, `ma`, `speed` or `fire` SHALL be ignored. An empty `corner` or `turn` SHALL be read as 0.

#### Scenario: Empty layout value
- **WHEN** a client requests `/api/set?turn=`
- **THEN** turn is set to 0

#### Scenario: Partial update
- **WHEN** a client requests `/api/set?speed=12`
- **THEN** only the speed changes, and the reply shows `"speed":12`

#### Scenario: Out of range
- **WHEN** a client requests `/api/set?speed=50`
- **THEN** the speed is set to 20

### Requirement: Input length limits
The device SHALL cut the ticker message to 240 characters, a sign's text to 120 characters and the town to 120 characters. The page's own fields SHALL limit the ticker message to 120 characters, a custom sign to 60 and the town to 60.

#### Scenario: Long message through the API
- **WHEN** a client sends a 200-character ticker message directly to `/api/set`
- **THEN** all 200 characters are saved

### Requirement: State JSON
`/api/state`, and every endpoint that changes the view or settings, SHALL return JSON with these fields: `now` (a description of the current view), `online`, `text`, `city`, `units`, `speed`, `nf`, `nt`, `nb`, `ma`, `bright`, `fire`, `corner`, `turn`, `zig` and `rows`. It SHALL be sent with `Cache-Control: no-store`. `/api/state?tz=<minutes>` SHALL also report the browser's time zone, as defined in weather-time.

#### Scenario: Poll state
- **WHEN** a client requests `/api/state`
- **THEN** it receives the state JSON, which is not cached

### Requirement: Page polling and feedback
The page SHALL poll `/api/state` every 5 seconds and show `now` as its status line. It SHALL fill its form fields from the first state it receives only. If a request fails, the status line SHALL read `No answer from the lamp. Check that it is on.`

#### Scenario: Lamp unplugged
- **WHEN** the lamp stops answering
- **THEN** the status line shows the no-answer message as soon as a poll fails

#### Scenario: Fields not overwritten
- **WHEN** the user is typing in a field and a poll arrives
- **THEN** the field keeps what the user typed

### Requirement: Board limits in the state JSON
The state JSON SHALL also include `cols` (the display width in columns), and `maMin` and `maMax` (the current-limit range in mA).

#### Scenario: Board limits in the state
- **WHEN** a client requests `/api/state` from the matrix board
- **THEN** the JSON includes `"cols":8`, `"maMin":100` and `"maMax":500`

#### Scenario: Ring limits in the state
- **WHEN** a client requests `/api/state` from the ring
- **THEN** the JSON includes `"cols":32`, `"maMin":500` and `"maMax":3000`

### Requirement: Page input limits follow the board
The control page SHALL set the allowed range of its turn input to 0 through `cols`-1, and of its current-limit input to `maMin` through `maMax`, from the first state it receives. It SHALL NOT hard-code either range.

#### Scenario: Turn input on the matrix
- **WHEN** the control page is opened on the matrix board
- **THEN** the turn input allows 0 to 7

#### Scenario: Current-limit input on the matrix
- **WHEN** the control page is opened on the matrix board
- **THEN** the current-limit input allows 100 to 500 mA
