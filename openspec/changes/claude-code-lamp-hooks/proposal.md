# Proposal

## Why

While Claude Code works in a terminal, it is easy to miss that it is waiting for approval or has finished. The lamp sits on the desk and is visible from anywhere in the room, so it can show Claude's state without you watching the terminal.

## What Changes

- Add a Claude Code plugin, `ringlamp`, in `claude-plugin/`, and make the repo a plugin marketplace through `.claude-plugin/marketplace.json`, so anyone can install it with `/plugin`.
- The plugin carries `ringlamp.sh`, a small script that Claude Code hooks call with one state: `action`, `done` or `fire`. It sends the matching request to the lamp's existing HTTP API.
  - `action`: a red, pulsing sign (`ACTION`), shown when Claude needs input from you.
  - `done`: a green, steady sign (`DONE`), shown when Claude finishes its turn.
  - `fire`: back to the campfire lamp effect.
- Both signs stay up. Only your next action in Claude Code switches the lamp back to the campfire: sending a prompt, a tool running after you approve it, or closing the session.
- The script remembers the last state it sent and sends nothing if the state is the same, so frequent hook events don't flood the lamp or restart the fire effect.
- The script never blocks Claude Code. Requests run in the background with a short timeout, and if the lamp is offline it fails silently.
- The plugin's hooks file wires the events to the script: `Notification` (`permission_prompt` only), `PreToolUse` (`AskUserQuestion`), `Stop`, `UserPromptSubmit`, `PostToolUse` and `SessionEnd`.
- The lamp's firmware and HTTP API don't change.

## Capabilities

### New Capabilities
- `claude-code-status`: shows Claude Code's state (needs your action, done, back to idle) on the lamp through Claude Code hooks and the lamp's existing HTTP API.

### Modified Capabilities
<!-- None: the firmware and its HTTP API are unchanged. -->

## Impact

- New files: `.claude-plugin/marketplace.json`, and in `claude-plugin/`: `.claude-plugin/plugin.json`, `hooks/hooks.json` and `ringlamp.sh` (POSIX shell, uses `curl`).
- README: a new section explaining how to install the plugin.
- No hand-edited Claude Code config. The user installs the plugin with `/plugin marketplace add` and `/plugin install`, from a local clone or from GitHub.
- Lamp: gets plain GET requests to `/api/sign` and `/api/lamp?effect=fire`. No firmware change.
- Out of scope: per-session tracking when several Claude Code sessions are open (the last event wins), and restoring the view that was showing before an alert (the lamp always goes back to the campfire).
