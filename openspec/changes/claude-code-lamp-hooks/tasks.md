# Tasks

## 1. Script

- [x] 1.1 Create executable `ringlamp.sh` at the repo root. It takes `action`, `done` or `fire` and maps them to `/api/sign?text=ACTION&color=ff0000&fx=pulse`, `/api/sign?text=DONE&color=00c828&fx=steady` and `/api/lamp?effect=fire`. The host is `RINGLAMP_HOST`, `ringlamp.local` by default. An unknown argument exits 0 and sends nothing. Verify with `sh -n ringlamp.sh` and `shellcheck ringlamp.sh` if it's installed.
- [x] 1.2 Add deduplication through `${TMPDIR:-/tmp}/ringlamp-claude.state`: exit early when the state hasn't changed, otherwise write it, then send. Verify that running `./ringlamp.sh fire` twice in a row with the lamp on sends only one request (watch the lamp, or check `now` in `curl ringlamp.local/api/state`).
- [x] 1.3 Make the request non-blocking: background `curl -s -m 2`, all output discarded, always exit 0. Verify that `time RINGLAMP_HOST=10.255.255.1 ./ringlamp.sh done` returns in well under a second with exit code 0.
- [x] 1.4 Check against the real lamp: `./ringlamp.sh action` shows a pulsing red ACTION, `./ringlamp.sh done` shows a steady green DONE, and `./ringlamp.sh fire` shows the campfire.

## 2. Plugin

- [x] 2.1 Move `ringlamp.sh` with `git mv` to `claude-plugin/ringlamp.sh`, keeping it executable. Verify that `sh claude-plugin/ringlamp.sh fire` still exits 0.
- [x] 2.2 Add `claude-plugin/.claude-plugin/plugin.json` (name `ringlamp`, version `1.0.0`, description) and `claude-plugin/hooks/hooks.json` with the six hooks from design.md, each calling `sh "${CLAUDE_PLUGIN_ROOT}/ringlamp.sh" <state>`. Verify that both files parse as JSON and that hooks.json has the six events with the right matchers and states.
- [x] 2.3 Add `.claude-plugin/marketplace.json` at the repo root (marketplace `ring-lamp`, one plugin `ringlamp` with source `./claude-plugin`). Verify that it parses as JSON and, if the CLI offers it, that `claude plugin validate .` passes.
- [x] 2.4 Rewrite the README "Claude Code status light" section for the plugin: the three states, the two install commands (local path or GitHub), `RINGLAMP_HOST` through `env` in `~/.claude/settings.json`, and a note that a local install is a copy that needs updating. Replace the `ringlamp.sh` line under "Project structure" with `.claude-plugin/` and `claude-plugin/`. Verify that no README text still refers to the old root path or the hand-written hooks block.

## 3. End-to-end check

- [ ] 3.1 Install the plugin (`/plugin marketplace add <repo path>`, `/plugin install ringlamp@ring-lamp`) and confirm `/hooks` lists the six plugin hooks.
- [ ] 3.2 In a new Claude Code session, check each spec scenario. Submitting a prompt shows fire. A permission prompt shows ACTION, and approving it brings back fire. AskUserQuestion shows ACTION, and answering it brings back fire. The end of a turn shows DONE, and DONE is still up after a minute of idle. Exiting the session shows fire.
