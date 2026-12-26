#!/usr/bin/env bash
set -euo pipefail

# BMW E84 CIC HIGH Transactional USB/SSH Installer (R2-05, R2-07, R2-08)
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT=""
SIM_MODE=0
CORE_BIN=""
NOR_SHIM=""
CONF_FILE=""
BOOT_SCRIPT="${SCRIPT_DIR}/watchdog_boot.sh"
EXPECTED_FP=""
ACTUAL_FP_FILE=""

while [[ $# -gt 0 ]]; do
  case "$1" in
    --sim-root)       ROOT="$2"; SIM_MODE=1; shift 2 ;;
    --core-bin)       CORE_BIN="$2"; shift 2 ;;
    --nor-shim)       NOR_SHIM="$2"; shift 2 ;;
    --config)         CONF_FILE="$2"; shift 2 ;;
    --boot-script)    BOOT_SCRIPT="$2"; shift 2 ;;
    --expected-fp)    EXPECTED_FP="$2"; shift 2 ;;
    --actual-fp-file) ACTUAL_FP_FILE="$2"; shift 2 ;;
    *)                echo "[FAIL] Unknown option: $1" >&2; exit 2 ;;
  esac
done

[[ -n "$CORE_BIN" && -f "$CORE_BIN" && ! -L "$CORE_BIN" ]] || { echo "[FAIL] --core-bin required (regular file)" >&2; exit 1; }
[[ -n "$NOR_SHIM" && -f "$NOR_SHIM" && ! -L "$NOR_SHIM" ]] || { echo "[FAIL] --nor-shim required (regular file)" >&2; exit 1; }
[[ -n "$CONF_FILE" && -f "$CONF_FILE" && ! -L "$CONF_FILE" ]] || { echo "[FAIL] --config required (regular file)" >&2; exit 1; }
[[ -n "$BOOT_SCRIPT" && -f "$BOOT_SCRIPT" && ! -L "$BOOT_SCRIPT" ]] || { echo "[FAIL] watchdog_boot.sh missing" >&2; exit 1; }

# 1. Audit core binary BEFORE touching target filesystem
if [[ "$SIM_MODE" -eq 1 ]]; then
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" --allow-host-sim "$CORE_BIN"
else
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" "$CORE_BIN"
fi

# 2. Verify 32-byte (64-hex) CIC firmware fingerprint if provided (required in production)
if [[ -n "$EXPECTED_FP" || -n "$ACTUAL_FP_FILE" || "$SIM_MODE" -eq 0 ]]; then
  if [[ -z "$EXPECTED_FP" || -z "$ACTUAL_FP_FILE" || ! -f "$ACTUAL_FP_FILE" ]]; then
    echo "[FAIL] Missing firmware fingerprint inputs for verification" >&2
    exit 1
  fi
  ACTUAL_FP="$(sha256sum "$ACTUAL_FP_FILE" | awk '{print $1}')"
  if [[ "${#EXPECTED_FP}" -ne 64 || "$ACTUAL_FP" != "$EXPECTED_FP" ]]; then
    echo "[FAIL] CIC firmware fingerprint mismatch! expected=$EXPECTED_FP actual=$ACTUAL_FP" >&2
    exit 1
  fi
fi

HDD_DIR="${ROOT}/mnt/hbdebug/e84_dash"
BKP_DIR="${ROOT}/mnt/hbdebug/e84_dash_backup"
NOR_DIR="${ROOT}/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
SHIM_NAME="$(basename "$NOR_SHIM")"

# 3. R2-07: Reject symlinks or multi-hardlink targets BEFORE modifying anything
check_safe_target_dir() {
  local d="$1"
  if [[ -L "$d" ]]; then
    echo "[FAIL] Target directory is a symlink: $d" >&2
    exit 1
  fi
  if [[ -e "$d" && ! -d "$d" ]]; then
    echo "[FAIL] Target path exists and is not a directory: $d" >&2
    exit 1
  fi
}

check_safe_target_file() {
  local f="$1"
  if [[ -L "$f" ]]; then
    echo "[FAIL] Target file is a symlink (refusing to overwrite): $f" >&2
    exit 1
  fi
  if [[ -e "$f" ]]; then
    if [[ ! -f "$f" ]]; then
      echo "[FAIL] Target path is not a regular file: $f" >&2
      exit 1
    fi
    local nlinks
    nlinks="$(stat -c '%h' "$f")"
    if [[ "$nlinks" -gt 1 ]]; then
      echo "[FAIL] Target file has hardlink count > 1 (nlinks=$nlinks): $f" >&2
      exit 1
    fi
  fi
}

check_safe_target_dir "$HDD_DIR"
check_safe_target_dir "$BKP_DIR"
check_safe_target_dir "$NOR_DIR"
check_safe_target_file "$HDD_DIR/e84_f1_core"
check_safe_target_file "$HDD_DIR/dash.conf"
check_safe_target_file "$HDD_DIR/watchdog_boot.sh"
check_safe_target_file "$NOR_DIR/$SHIM_NAME"

# 4. R2-05: Pre-stage NOR directory in /tmp and audit quota BEFORE mutating target!
STAGE_DIR="$(mktemp -d /tmp/e84_nor_stage.XXXXXX)"
cleanup_stage() { rm -rf "$STAGE_DIR"; }
trap cleanup_stage EXIT

mkdir -p "$STAGE_DIR/RDL"
if [[ -d "$NOR_DIR" ]]; then
  cp -a "$NOR_DIR/." "$STAGE_DIR/RDL/"
fi
cp -p "$NOR_SHIM" "$STAGE_DIR/RDL/$SHIM_NAME"

if [[ "$SIM_MODE" -eq 1 ]]; then
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" --allow-host-sim --nor-dir "$STAGE_DIR/RDL" "$CORE_BIN"
else
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" --nor-dir "$STAGE_DIR/RDL" "$CORE_BIN"
fi

# 5. Record pre-existing state for manifest-owned rollback
HAD_PREEXISTING_NOR=0
HAD_PREEXISTING_HDD=0
[[ -d "$NOR_DIR" ]] && HAD_PREEXISTING_NOR=1
[[ -d "$HDD_DIR" ]] && HAD_PREEXISTING_HDD=1

MUTATED=0
rollback_on_error() {
  if [[ "$MUTATED" -eq 1 ]]; then
    echo "[WARN] Install failed mid-flight; rolling back partial changes..." >&2
    rm -f "$HDD_DIR/e84_f1_core" "$HDD_DIR/dash.conf" "$HDD_DIR/watchdog_boot.sh"
    if [[ "$HAD_PREEXISTING_HDD" -eq 0 ]]; then
      rmdir "$HDD_DIR" 2>/dev/null || true
    fi
    if [[ "$HAD_PREEXISTING_NOR" -eq 1 && -d "$BKP_DIR/RDL_orig" ]]; then
      rm -rf "$NOR_DIR"
      mv "$BKP_DIR/RDL_orig" "$NOR_DIR"
    elif [[ "$HAD_PREEXISTING_NOR" -eq 0 ]]; then
      rm -f "$NOR_DIR/$SHIM_NAME"
      rmdir "$NOR_DIR" 2>/dev/null || true
    fi
    rm -rf "$BKP_DIR"
  fi
  cleanup_stage
}
trap rollback_on_error ERR

# 6. Backup pre-existing OEM NOR directory once before modifying
mkdir -p "$HDD_DIR" "$BKP_DIR" "$(dirname "$NOR_DIR")"
MUTATED=1

if [[ "$HAD_PREEXISTING_NOR" -eq 1 && ! -d "$BKP_DIR/RDL_orig" ]]; then
  cp -a "$NOR_DIR" "$BKP_DIR/RDL_orig"
fi

# 7. Atomic install of core binary, config, watchdog_boot.sh, and NOR thin-shim
install_atomic() {
  local src="$1" dst="$2" mode="$3"
  local tmp="${dst}.tmp.$$"
  cp "$src" "$tmp"
  chmod "$mode" "$tmp"
  mv -f "$tmp" "$dst"
}

install_atomic "$CORE_BIN"    "$HDD_DIR/e84_f1_core"      0755
install_atomic "$CONF_FILE"   "$HDD_DIR/dash.conf"        0644
install_atomic "$BOOT_SCRIPT" "$HDD_DIR/watchdog_boot.sh" 0755
mkdir -p "$NOR_DIR"
install_atomic "$NOR_SHIM"    "$NOR_DIR/$SHIM_NAME"       0644

# 8. Post-install verification
if [[ "$SIM_MODE" -eq 1 ]]; then
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" --allow-host-sim --nor-dir "$NOR_DIR" "$HDD_DIR/e84_f1_core"
else
  env -u BASH_ENV bash "$SCRIPT_DIR/audit_sh4_elf.sh" --nor-dir "$NOR_DIR" "$HDD_DIR/e84_f1_core"
fi

# 9. Write install manifest (R2-06: rollback only touches manifest-owned state)
cat > "$BKP_DIR/install.manifest" <<EOF
MANIFEST_VERSION=2
HAD_PREEXISTING_NOR=${HAD_PREEXISTING_NOR}
HAD_PREEXISTING_HDD=${HAD_PREEXISTING_HDD}
NOR_SHIM_NAME=${SHIM_NAME}
EOF

MUTATED=0
trap cleanup_stage EXIT
echo "[PASS] Installed E84 CIC F1 Dash into ${ROOT:-/} (manifest + NOR backup at $BKP_DIR)"
