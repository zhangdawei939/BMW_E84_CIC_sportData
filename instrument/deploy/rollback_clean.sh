#!/usr/bin/env bash
set -euo pipefail

# BMW E84 CIC HIGH Manifest-Owned Idempotent Rollback (R2-06)
# NEVER deletes OEM NOR files or pre-existing HDD files on repeated or uninstalled rollbacks.
ROOT=""
while [[ $# -gt 0 ]]; do
  case "$1" in
    --sim-root) ROOT="$2"; shift 2 ;;
    *)          echo "[FAIL] Unknown option: $1" >&2; exit 2 ;;
  esac
done

HDD_DIR="${ROOT}/mnt/hbdebug/e84_dash"
BKP_DIR="${ROOT}/mnt/hbdebug/e84_dash_backup"
NOR_DIR="${ROOT}/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
MANIFEST="${BKP_DIR}/install.manifest"

# 1. Idempotency guard: if no install.manifest exists, do NOT touch OEM NOR or HDD!
if [[ ! -f "$MANIFEST" ]]; then
  echo "[PASS] No active E84 F1 Dash install manifest found; nothing to roll back (OEM files untouched)"
  exit 0
fi

HAD_PREEXISTING_NOR=0
HAD_PREEXISTING_HDD=0
NOR_SHIM_NAME="plugin.xml"

while IFS='=' read -r k v; do
  case "$k" in
    HAD_PREEXISTING_NOR) HAD_PREEXISTING_NOR="$v" ;;
    HAD_PREEXISTING_HDD) HAD_PREEXISTING_HDD="$v" ;;
    NOR_SHIM_NAME)       NOR_SHIM_NAME="$v" ;;
  esac
done < "$MANIFEST"

# 2. Remove ONLY manifest-owned files in HDD_DIR (preserve any pre-existing user/OEM files!)
rm -f \
  "$HDD_DIR/e84_f1_core" \
  "$HDD_DIR/dash.conf" \
  "$HDD_DIR/watchdog_boot.sh" \
  "$HDD_DIR/boot_try.lock" \
  "$HDD_DIR/disabled.flag" \
  "$HDD_DIR/layout.conf"

if [[ "$HAD_PREEXISTING_HDD" -eq 0 ]]; then
  rmdir "$HDD_DIR" 2>/dev/null || true
fi

# 3. Restore pre-existing OEM NOR directory or remove only our installed shim
if [[ "$HAD_PREEXISTING_NOR" -eq 1 ]]; then
  if [[ -d "$BKP_DIR/RDL_orig" ]]; then
    rm -rf "$NOR_DIR"
    mv "$BKP_DIR/RDL_orig" "$NOR_DIR"
    echo "[PASS] Rolled back E84 F1 Dash and restored pre-existing OEM NOR directory"
  else
    # Safety fallback: never delete OEM NOR_DIR if backup missing; remove only our shim file
    rm -f "$NOR_DIR/$NOR_SHIM_NAME"
    echo "[WARN] OEM NOR backup missing; removed only installed shim ($NOR_SHIM_NAME) and preserved OEM NOR directory"
  fi
else
  rm -f "$NOR_DIR/$NOR_SHIM_NAME"
  rmdir "$NOR_DIR" 2>/dev/null || true
  echo "[PASS] Rolled back E84 F1 Dash (removed installed shim)"
fi

rm -f "$MANIFEST"
rm -rf "$BKP_DIR"
