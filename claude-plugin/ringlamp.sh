#!/bin/sh
# Claude Code status light for RingLamp.
# Called from Claude Code hooks with one state:
#   action  red pulsing ACTION  (Claude needs you)
#   done    green steady DONE   (Claude finished its turn)
#   fire    the campfire        (you acted, or the session ended)
# The lamp address is RINGLAMP_HOST (default ringlamp.local).
# Never blocks Claude Code and never fails: always exits 0.

HOST="${RINGLAMP_HOST:-ringlamp.local}"
STATE_FILE="${TMPDIR:-/tmp}/ringlamp-claude.state"

ACTION_PATH="/api/sign?text=ACTION&color=ff0000&fx=pulse"
DONE_PATH="/api/sign?text=DONE&color=00c828&fx=steady"
FIRE_PATH="/api/lamp?effect=fire"

state="$1"
case "$state" in
  action) path="$ACTION_PATH" ;;
  done) path="$DONE_PATH" ;;
  fire) path="$FIRE_PATH" ;;
  *) exit 0 ;;
esac

# Send only when the state changes, so frequent hooks don't flood the lamp
# or restart the fire effect.
last=$(cat "$STATE_FILE" 2>/dev/null)
[ "$last" = "$state" ] && exit 0
printf '%s\n' "$state" >"$STATE_FILE" 2>/dev/null

# Fire and forget: the hook returns at once, even if the lamp is off.
curl -s -m 2 -o /dev/null "http://$HOST$path" </dev/null >/dev/null 2>&1 &

exit 0
