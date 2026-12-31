# claude-code-status Specification

## Purpose

Shows Claude Code's state on the lamp (it needs your action, it has finished, or it is back to idle) so you can see it from across the room without watching the terminal.

## Requirements

### Requirement: Needs-action signal
When Claude Code asks you to approve a permission, or asks you a question with its question tool, the lamp SHALL show the text `ACTION` in red (`ff0000`) with the pulse effect.

#### Scenario: Permission prompt
- **WHEN** Claude Code shows a permission prompt
- **THEN** the lamp shows a red, pulsing `ACTION` sign

#### Scenario: Question to the user
- **WHEN** Claude Code is about to ask the user a question with its question tool
- **THEN** the lamp shows a red, pulsing `ACTION` sign

### Requirement: Idle reminder does not raise the signal
The idle reminder that Claude Code sends while it waits at the prompt SHALL NOT change what the lamp shows.

#### Scenario: DONE survives the idle reminder
- **GIVEN** the lamp shows `DONE`
- **WHEN** Claude Code sends its idle reminder about a minute later
- **THEN** the lamp still shows `DONE`

### Requirement: Done signal
When Claude Code finishes its turn, the lamp SHALL show the text `DONE` in green (`00c828`) with the steady effect.

#### Scenario: Turn finished
- **WHEN** Claude Code finishes responding
- **THEN** the lamp shows a steady green `DONE` sign

### Requirement: Signals stay until the user acts
The `ACTION` and `DONE` signs SHALL stay on the lamp with no time limit, until the user acts in Claude Code or another signal replaces them.

#### Scenario: Nobody at the desk
- **GIVEN** the lamp shows `DONE`
- **WHEN** an hour passes with no activity in Claude Code
- **THEN** the lamp still shows `DONE`

### Requirement: Return to the campfire
The lamp SHALL switch to the campfire lamp effect when the user submits a prompt, when a tool finishes running (for example after the user approves it), and when the Claude Code session ends.

#### Scenario: User answers
- **GIVEN** the lamp shows `DONE`
- **WHEN** the user submits a new prompt
- **THEN** the lamp shows the campfire

#### Scenario: Permission approved
- **GIVEN** the lamp shows `ACTION` for a permission prompt
- **WHEN** the user approves it and the tool finishes running
- **THEN** the lamp shows the campfire

#### Scenario: Session closed
- **GIVEN** the lamp shows `DONE`
- **WHEN** the user closes Claude Code
- **THEN** the lamp shows the campfire

### Requirement: No repeated requests
The lamp SHALL be sent a request only when the state to show differs from the last state sent. Repeated events for the same state SHALL NOT send requests, so the campfire is not restarted.

#### Scenario: Many tool calls in one turn
- **GIVEN** the lamp already shows the campfire
- **WHEN** Claude Code runs ten tools in a row
- **THEN** no request is sent to the lamp

### Requirement: Never blocks Claude Code
Signaling the lamp SHALL NOT delay Claude Code by more than a moment and SHALL NOT report errors to it. If the lamp is unreachable, the signal SHALL be dropped silently.

#### Scenario: Lamp offline
- **GIVEN** the lamp is switched off
- **WHEN** Claude Code finishes its turn
- **THEN** Claude Code carries on with no delay and no error, and the lamp shows nothing

### Requirement: Configurable lamp address
The lamp's address SHALL default to `ringlamp.local` and SHALL be overridable with the `RINGLAMP_HOST` environment variable.

#### Scenario: Custom address
- **GIVEN** `RINGLAMP_HOST` is `192.168.1.50`
- **WHEN** a signal is sent
- **THEN** the request goes to `http://192.168.1.50`
