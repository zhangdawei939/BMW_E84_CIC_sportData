#!/usr/bin/env bash
set -euo pipefail

# BMW E84 CIC HIGH Dual-Process Launcher (Option B decoupled backend/frontend).
# Starts e84_telemetry_d (sole SHM writer) first, waits for a fresh matching snapshot,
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
SHM_PATH="${SHM_DIR}/e84_telemetry_v2"
CTRL_PATH="${SHM_DIR}/e84_telemetry_ctrl_v2"
PID_FILE="${SHM_DIR}/e84_telemetry_d_v2.pid"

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
READY_ARGS=(--shm-path "$SHM_PATH" --ctrl-path "$CTRL_PATH")
if [[ "$SIM_DEMO" -eq 1 ]]; then
  READY_ARGS+=(--sim-demo)
fi

if ! "$DAEMON_BIN" "${READY_ARGS[@]}" --check-ready >/dev/null; then
  "$DAEMON_BIN" "${READY_ARGS[@]}" \
    --config "$CONF_FILE" --pid-file "$PID_FILE" --disabled-flag "$DISABLED_FLAG" &
  READY=0
  for _ in {1..20}; do
    if "$DAEMON_BIN" "${READY_ARGS[@]}" --check-ready >/dev/null; then
      READY=1
      break
    fi
    sleep 0.1
  done
  if [[ "$READY" -eq 0 ]]; then
    echo '[WATCHDOG-DUAL] No matching backend became ready.' >&2
    exit 1
  fi
fi

exec "$UI_BIN" \
  --shm-path "$SHM_PATH" \
  --ctrl-path "$CTRL_PATH" \
  --config "$CONF_FILE" \
  --themes-dir "$THEMES_DIR" \
  --user-conf "$USER_CONF" \
  --diag-out "$DIAG_OUT" \
  --input-file "$HDD_DIR/input" \
  --disabled-flag "$DISABLED_FLAG" \
  "${EXTRA_UI_ARGS[@]}"
