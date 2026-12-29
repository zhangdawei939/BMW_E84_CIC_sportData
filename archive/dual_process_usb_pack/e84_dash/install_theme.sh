#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

# Atomic single-theme plugin installer for decoupled BMW E84 CIC dashboard.
# NEVER touches e84_telemetry_d, e84_dash_ui, dash.conf, or OEM NOR flash!
#
# Usage:
#   deploy/install_theme.sh [--allow-host-sim] [--themes-dir <dir>] [--input-file <path>] <theme.so>

ALLOW_HOST_SIM=0
THEMES_DIR="/mnt/hbdebug/e84_dash_prd/themes"
INPUT_FILE="/mnt/hbdebug/e84_dash_prd/input"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SO_FILE=""

while [[ $# -gt 0 ]]; do
  case "$1" in
    --allow-host-sim) ALLOW_HOST_SIM=1; shift ;;
    --themes-dir)     THEMES_DIR="$2"; shift 2 ;;
    --input-file)     INPUT_FILE="$2"; shift 2 ;;
    -*)               echo "[FAIL] Unknown option: $1" >&2; exit 2 ;;
    *)                SO_FILE="$1"; shift ;;
  esac
done

if [[ -z "$SO_FILE" || ! -f "$SO_FILE" || -L "$SO_FILE" ]]; then
  echo "[FAIL] Plugin .so missing, symlink, or non-regular: ${SO_FILE:-<empty>}" >&2
  exit 1
fi

BASENAME="$(basename "$SO_FILE")"
case "$BASENAME" in
  *.so) ;;
  *) echo "[FAIL] Plugin filename must end with .so: $BASENAME" >&2; exit 1 ;;
esac

AUDIT_ARGS=()
if [[ "$ALLOW_HOST_SIM" -eq 1 ]]; then
  AUDIT_ARGS+=(--allow-host-sim)
else
  AUDIT_ARGS+=(--require-fpchg)
fi
bash "${SCRIPT_DIR}/audit_sh4_elf.sh" "${AUDIT_ARGS[@]}" "$SO_FILE"

if [[ -L "$THEMES_DIR" ]]; then
  echo "[FAIL] Target themes_dir is a symlink: $THEMES_DIR" >&2
  exit 1
fi
mkdir -p "$THEMES_DIR"

FINAL_DEST="${THEMES_DIR}/${BASENAME}"
if [[ -L "$FINAL_DEST" || ( -e "$FINAL_DEST" && ! -f "$FINAL_DEST" ) ]]; then
  echo "[FAIL] Existing target plugin is not a regular file: $FINAL_DEST" >&2
  exit 1
fi

TMP_DEST="$(mktemp "$THEMES_DIR/.${BASENAME}.XXXXXX")"
trap 'rm -f "$TMP_DEST"' EXIT
cp "$SO_FILE" "$TMP_DEST"
chmod 0755 "$TMP_DEST"
mv -f "$TMP_DEST" "$FINAL_DEST"

# Trigger hot-reload without restarting backend daemon or frontend UI
if [[ -n "$INPUT_FILE" ]]; then
  if ! ( set -o noclobber; echo RESCAN > "${INPUT_FILE}.tmp.$$" ) ||
     ! mv -f "${INPUT_FILE}.tmp.$$" "$INPUT_FILE"; then
    echo '[FAIL] Theme file installed, but RESCAN was not queued.' >&2
    exit 1
  fi
fi

echo "[PASS] Installed theme plugin atomically: $FINAL_DEST (backend & NOR untouched)"
