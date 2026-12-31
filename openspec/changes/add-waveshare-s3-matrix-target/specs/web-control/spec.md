# Spec Delta

## ADDED Requirements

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
