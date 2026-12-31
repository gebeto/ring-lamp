# Design

## Context

The lamp already has the GET endpoints this needs. `/api/sign?text=&color=&fx=` shows a sticky sign (it stays until another view replaces it), and `/api/lamp?effect=fire` shows the campfire. A sign of 12 columns or less stands still with `steady` or `pulse`, so `DONE` stands still and `ACTION` scrolls. Claude Code runs hook commands, from `settings.json` or from an installed plugin's `hooks/hooks.json`, on events and passes a JSON payload on stdin. The script ignores that payload. Motivation is in proposal.md.

## Goals / Non-Goals

**Goals:**
- One script, three states, no firmware change.
- No noticeable cost per hook call, even for `PostToolUse`, which fires on every tool call.

**Non-Goals:**
- Tracking each session separately when several are open.
- Restoring whatever was showing before an alert. The script always goes back to `fire`.

## Decisions

### Hook to state mapping

| Hook event | Matcher | State |
|---|---|---|
| `Notification` | `permission_prompt` | `action` |
| `PreToolUse` | `AskUserQuestion` | `action` |
| `Stop` | (none) | `done` |
| `UserPromptSubmit` | (none) | `fire` |
| `PostToolUse` | (none) | `fire` |
| `SessionEnd` | (none) | `fire` |

- `Notification` is limited to `permission_prompt`, so `idle_prompt` (about 60 seconds after `Stop`) can't replace `DONE` with `ACTION`. `elicitation_dialog` is left out for now because it's rare and can be added later.
- `PostToolUse` handles "the user approved, Claude is working again". Without it, `ACTION` would stay up for the whole rest of the turn. Approving doesn't fire `UserPromptSubmit`.
- `SubagentStop` is not hooked. Only the main turn ending means "done".
- A `PostToolUse` for `AskUserQuestion` fires after the user answers, which switches the lamp to `fire`. That's correct.

### One script with a state argument: `ringlamp.sh <action|done|fire>`
It lives in the plugin folder (`claude-plugin/ringlamp.sh`). Six hook entries call it with one argument each. The alternative, six inline curl commands in the hooks file, was rejected because deduplication and the timeout would have to be repeated in each one.

### Deduplication with a state file
The last state sent is written to `${TMPDIR:-/tmp}/ringlamp-claude.state`. If the new state matches, the script exits before calling curl. This makes `PostToolUse` cost almost nothing and avoids restarting the fire effect. The file is shared by all sessions on the machine, and since the lamp is one device, that's what we want.
- Risk: the state file can get out of sync with the lamp if someone changes the lamp from the web page (the file says `fire` while the lamp shows a sign). The next different state corrects it. This is accepted.
- The file is written before the request is sent, so if the lamp is offline, the same state won't be retried. This is accepted. The next change of state retries.

### Non-blocking request
`curl -s -m 2 "<url>" >/dev/null 2>&1 &`, then the script exits 0. The curl runs in the background and the script returns right away, so a slow mDNS lookup or a lamp that's off never holds Claude Code up. Exit code 0 always, so Claude Code never shows a hook error.

### Configuration through environment variables, with defaults in the script
`RINGLAMP_HOST` (default `ringlamp.local`). The texts and colors are constants at the top of the script (`ACTION`/`ff0000`/`pulse`, `DONE`/`00c828`/`steady`). They aren't variables yet, to keep it small.

### Shipped as a plugin from this repo
The hooks ship as a Claude Code plugin named `ringlamp`, and the repo is its marketplace:

```
.claude-plugin/marketplace.json      marketplace "ring-lamp", one plugin, source ./claude-plugin
claude-plugin/
  .claude-plugin/plugin.json         name, version, description
  hooks/hooks.json                   the six hooks
  ringlamp.sh                        the script
```

- Hook commands call `sh "${CLAUDE_PLUGIN_ROOT}/ringlamp.sh" <state>`, so they work wherever the plugin is installed. Calling it through `sh` means the exec bit doesn't matter after copying.
- A plugin is installed user-wide, so it works in every project, and it can be turned off from `/plugin`.
- The plugin sits in a subfolder rather than at the repo root, because installing copies the plugin folder into Claude's cache, and the firmware, docs and build output shouldn't be copied with it.
- Rejected: a hooks block hand-copied into `~/.claude/settings.json`, which needs an absolute path that breaks when the repo moves. Also rejected: a project `.claude/settings.json`, which only works inside this repo.
- `RINGLAMP_HOST` can be set for all hooks through the `env` key in the user's `~/.claude/settings.json`.

## Risks / Trade-offs

- [A plugin installed from a local path is a copy] → Changes to the script take effect only after the plugin is updated from `/plugin`. The README says so.
- [`ringlamp.local` doesn't resolve on some networks] → Set `RINGLAMP_HOST` to the lamp's IP address through `env` in `~/.claude/settings.json`.
- [Several sessions overwrite each other's signals] → Accepted. The last event wins.
- [`ACTION` scrolls instead of standing still because it's wider than 12 columns] → Accepted. The pulse and the red underline still make it obvious.

## Migration Plan

Enabling: `/plugin marketplace add <path-or-github-repo>`, then `/plugin install ringlamp@ring-lamp`. Disabling: turn the plugin off or uninstall it in `/plugin`. Nothing on the lamp needs to be undone. At worst it is left showing a sign until it's changed from the web page.
