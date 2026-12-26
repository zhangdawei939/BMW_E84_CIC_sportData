#!/usr/bin/env bash
set -euo pipefail

# BMW E84 CIC HIGH Anti-Brick Boot Launcher (R2-08)
# Note: Lock-counter incrementing is handled EXCLUSIVELY by C f1_wd_begin()
# to avoid double-increment conflicts. This wrapper performs read-only
# fail-closed pre-flight checks and execs e84_f1_core.

ROOT=""
EXTRA_ARGS=()

while [[ $# -gt 0 ]]; do
  case "$1" in
    --sim-root) ROOT="$2"; shift 2 ;;
    *)          EXTRA_ARGS+=("$1"); shift ;;
  esac
done

HDD_DIR="${ROOT}/mnt/hbdebug/e84_dash"
NOR_DIR="${ROOT}/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
CORE_BIN="${HDD_DIR}/e84_f1_core"
CONF_FILE="${HDD_DIR}/dash.conf"
DISABLED_FLAG="${HDD_DIR}/disabled.flag"

# 1. Fail-closed immediately if Watchdog disabled.flag is active
if [[ -e "$DISABLED_FLAG" ]]; then
  echo "[WATCHDOG-BOOT] disabled.flag active - aborting launch cleanly." >&2
  exit 2
fi

# 2. Verify core binary exists, is a regular non-symlink file, and is executable
if [[ ! -f "$CORE_BIN" || -L "$CORE_BIN" || ! -x "$CORE_BIN" ]]; then
  echo "[WATCHDOG-BOOT] Missing, symlinked, or non-executable core binary: $CORE_BIN" >&2
  exit 127
fi

# 3. Hand off to C binary (C f1_wd_begin owns boot_try.lock lifecycle)
exec "$CORE_BIN" \
  --state-dir "$HDD_DIR" \
  --nor-dir "$NOR_DIR" \
  --config "$CONF_FILE" \
  "${EXTRA_ARGS[@]}"
