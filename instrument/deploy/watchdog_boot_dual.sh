#!/usr/bin/env bash
set -euo pipefail

# BMW E84 CIC HIGH Dual-Process Launcher (Option B decoupled backend/frontend).
# Starts e84_telemetry_d (sole SHM writer) first, waits for /dev/shmem/e84_telemetry_v1,
# then launches e84_dash_ui (strictly PROT_READ consumer + hot-pluggable themes/*.so).
# Frontend restarts/crashes/theme updates NEVER stop or touch e84_telemetry_d!

ROOT=""
SIM_DEMO=1
EXTRA_UI_ARGS=()

while [[ $# -gt 0 ]]; do
  case "$1" in
    --sim-root) ROOT="$2"; shift 2 ;;
    --sim-demo) SIM_DEMO=1; shift ;;
    --real-bus) SIM_DEMO=0; shift ;;
    *)          EXTRA_UI_ARGS+=("$1"); shift ;;
  esac
done

HDD_DIR="${ROOT}/mnt/hbdebug/e84_dash"
SHM_DIR="${ROOT}/dev/shmem"
DAEMON_BIN="${HDD_DIR}/e84_telemetry_d"
UI_BIN="${HDD_DIR}/e84_dash_ui"
CONF_FILE="${HDD_DIR}/dash.conf"
THEMES_DIR="${HDD_DIR}/themes"
USER_CONF="${HDD_DIR}/dash_user.conf"
DIAG_OUT="${HDD_DIR}/diag.txt"
DISABLED_FLAG="${HDD_DIR}/disabled.flag"
SHM_PATH="${SHM_DIR}/e84_telemetry_v1"
CTRL_PATH="${SHM_DIR}/e84_telemetry_ctrl_v1"
PID_FILE="${SHM_DIR}/e84_telemetry_d.pid"

if [[ -e "$DISABLED_FLAG" ]]; then
  echo "[WATCHDOG-DUAL] disabled.flag active - aborting launch cleanly." >&2
  exit 2
fi

for bin in "$DAEMON_BIN" "$UI_BIN"; do
  if [[ ! -f "$bin" || -L "$bin" || ! -x "$bin" ]]; then
    echo "[WATCHDOG-DUAL] Missing, symlinked, or non-executable binary: $bin" >&2
    exit 127
  fi
done

mkdir -p "$SHM_DIR" "$THEMES_DIR"

# Start backend daemon if not already alive
DAEMON_ALIVE=0
if [[ -f "$PID_FILE" ]]; then
  OLD_PID="$(cat "$PID_FILE" 2>/dev/null || true)"
  if [[ -n "$OLD_PID" ]] && kill -0 "$OLD_PID" 2>/dev/null; then
    DAEMON_ALIVE=1
  fi
fi

if [[ "$DAEMON_ALIVE" -eq 0 ]]; then
  DAEMON_ARGS=(
    --shm-path "$SHM_PATH"
    --ctrl-path "$CTRL_PATH"
    --config "$CONF_FILE"
    --pid-file "$PID_FILE"
  )
  if [[ "$SIM_DEMO" -eq 1 ]]; then
    DAEMON_ARGS+=(--sim-demo)
  fi
  "$DAEMON_BIN" "${DAEMON_ARGS[@]}" &
  for _ in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    [[ -f "$SHM_PATH" ]] && break
    sleep 0.1
  done
fi

exec "$UI_BIN" \
  --shm-path "$SHM_PATH" \
  --ctrl-path "$CTRL_PATH" \
  --config "$CONF_FILE" \
  --themes-dir "$THEMES_DIR" \
  --user-conf "$USER_CONF" \
  --diag-out "$DIAG_OUT" \
  "${EXTRA_UI_ARGS[@]}"
