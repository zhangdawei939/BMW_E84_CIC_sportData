#!/usr/bin/env bash
set -euo pipefail

ROOT_TMP="$(mktemp -d /tmp/e84_cic_deploy_test.XXXXXX)"
trap 'rm -rf "$ROOT_TMP"' EXIT

echo "=== Shell Deployment, Transactional Rollback, ELF Audit & Boot Chain Suite (R2-05..08, R2-19) ==="

# ---------------------------------------------------------------------------
# S01 / D04 / R2-19: audit_sh4_elf.sh negative tests
# ---------------------------------------------------------------------------
echo "not an elf" > "$ROOT_TMP/fake.txt"
if env -u BASH_ENV bash deploy/audit_sh4_elf.sh "$ROOT_TMP/fake.txt" 2>/dev/null; then
  echo "[FAIL] S01a: audit_sh4_elf.sh accepted plain text!" >&2; exit 1
fi

if env -u BASH_ENV bash deploy/audit_sh4_elf.sh build/cic_host_vm 2>/dev/null; then
  echo "[FAIL] S01b: audit_sh4_elf.sh accepted host x86_64 binary without --allow-host-sim!" >&2; exit 1
fi

# R2-19a: Truncated 64-byte ELF header MUST fail even with --allow-host-sim
dd if=build/cic_host_vm of="$ROOT_TMP/trunc64.elf" bs=64 count=1 status=none
if env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim "$ROOT_TMP/trunc64.elf" 2>/dev/null; then
  echo "[FAIL] S01c (R2-19): 64-byte truncated ELF passed --allow-host-sim!" >&2; exit 1
fi

# R2-19b: Relocatable object file (ET_REL .o) MUST fail even with --allow-host-sim
OBJ_SAMPLE="$(ls build/obj/*.o 2>/dev/null | head -n 1 || true)"
if [[ -n "$OBJ_SAMPLE" ]]; then
  if env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim "$OBJ_SAMPLE" 2>/dev/null; then
    echo "[FAIL] S01d (R2-19): ET_REL object file passed --allow-host-sim!" >&2; exit 1
  fi
fi

# R2-19c: FIFO (named pipe) inside NOR directory MUST fail
mkdir -p "$ROOT_TMP/nor_fifo"
mkfifo "$ROOT_TMP/nor_fifo/evil.pipe"
if env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim --nor-dir "$ROOT_TMP/nor_fifo" build/cic_host_vm 2>/dev/null; then
  echo "[FAIL] S01e (R2-19): FIFO inside NOR directory passed audit!" >&2; exit 1
fi

# Oversized NOR subdir (25 KB) MUST fail
mkdir -p "$ROOT_TMP/nor_big/sub"
dd if=/dev/zero of="$ROOT_TMP/nor_big/sub/blob.bin" bs=1024 count=25 status=none
if env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim --nor-dir "$ROOT_TMP/nor_big" build/cic_host_vm 2>/dev/null; then
  echo "[FAIL] S01f: Oversized NOR subdir passed audit!" >&2; exit 1
fi

# Valid host simulator binary passes --allow-host-sim
env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim build/cic_host_vm
echo "[PASS] S01 (D04/R2-19): Plain text, host ELF, 64B truncated ELF, ET_REL, FIFO, 25KB NOR all rejected"

# ---------------------------------------------------------------------------
# S02 / R2-06: Rollback on UNINSTALLED system MUST NOT delete OEM NOR or HDD
# ---------------------------------------------------------------------------
UNINST_ROOT="$ROOT_TMP/uninst_cic"
mkdir -p "$UNINST_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
mkdir -p "$UNINST_ROOT/mnt/hbdebug/e84_dash"
echo "OEM_FACTORY_FILE" > "$UNINST_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem_factory.dat"
echo "OEM_HDD_FILE"     > "$UNINST_ROOT/mnt/hbdebug/e84_dash/preexisting.log"

env -u BASH_ENV bash deploy/rollback_clean.sh --sim-root "$UNINST_ROOT"
grep -q "OEM_FACTORY_FILE" "$UNINST_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem_factory.dat"
grep -q "OEM_HDD_FILE"     "$UNINST_ROOT/mnt/hbdebug/e84_dash/preexisting.log"
echo "[PASS] S02 (R2-06): Uninstalled rollback preserved OEM NOR & pre-existing HDD files"

# ---------------------------------------------------------------------------
# S03 / R2-05: Oversized NOR install MUST fail BEFORE mutating target root
# ---------------------------------------------------------------------------
OVERSIZE_ROOT="$ROOT_TMP/oversize_cic"
mkdir -p "$OVERSIZE_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
echo "OEM_INTACT_V1" > "$OVERSIZE_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem.dat"
dd if=/dev/zero of="$ROOT_TMP/big_shim.xml" bs=1024 count=26 status=none
echo "dummy_cic_hmi_binary" > "$ROOT_TMP/cic_hmi.bin"
GOOD_FP="$(sha256sum "$ROOT_TMP/cic_hmi.bin" | awk '{print $1}')"

if env -u BASH_ENV bash deploy/install_usb_ssh.sh \
    --sim-root "$OVERSIZE_ROOT" \
    --core-bin build/cic_host_vm \
    --nor-shim "$ROOT_TMP/big_shim.xml" \
    --config config/dash.conf \
    --expected-fp "$GOOD_FP" \
    --actual-fp-file "$ROOT_TMP/cic_hmi.bin" 2>/dev/null; then
  echo "[FAIL] S03 (R2-05): Oversized 26KB NOR shim was accepted!" >&2; exit 1
fi
test ! -e "$OVERSIZE_ROOT/mnt/hbdebug/e84_dash/e84_f1_core"
test ! -e "$OVERSIZE_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/big_shim.xml"
grep -q "OEM_INTACT_V1" "$OVERSIZE_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem.dat"
echo "[PASS] S03 (R2-05): Oversized NOR install rejected atomically with ZERO target mutation"

# ---------------------------------------------------------------------------
# S04 / R2-07: Target symlink MUST be rejected without overwriting sentinel
# ---------------------------------------------------------------------------
SYM_ROOT="$ROOT_TMP/sym_cic"
mkdir -p "$SYM_ROOT/mnt/hbdebug/e84_dash" "$SYM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
echo "SENTINEL_UNTOUCHED" > "$ROOT_TMP/sentinel.txt"
ln -s "$ROOT_TMP/sentinel.txt" "$SYM_ROOT/mnt/hbdebug/e84_dash/e84_f1_core"

if env -u BASH_ENV bash deploy/install_usb_ssh.sh \
    --sim-root "$SYM_ROOT" \
    --core-bin build/cic_host_vm \
    --nor-shim cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml \
    --config config/dash.conf \
    --expected-fp "$GOOD_FP" \
    --actual-fp-file "$ROOT_TMP/cic_hmi.bin" 2>/dev/null; then
  echo "[FAIL] S04 (R2-07): Installer accepted symlinked target e84_f1_core!" >&2; exit 1
fi
grep -q "SENTINEL_UNTOUCHED" "$ROOT_TMP/sentinel.txt"
echo "[PASS] S04 (R2-07): Symlinked target rejected; sentinel file untouched"

# ---------------------------------------------------------------------------
# S05 / B01 / R2-06 / R2-08: Full install + boot via watchdog_boot.sh + REPEATED rollback
# ---------------------------------------------------------------------------
SIM_ROOT="$ROOT_TMP/sim_cic"
mkdir -p "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
mkdir -p "$SIM_ROOT/mnt/hbdebug/e84_dash"
echo "OEM_RDL_ORIGINAL_V1" > "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem_orig.dat"
echo "PREEXISTING_USER_LOG" > "$SIM_ROOT/mnt/hbdebug/e84_dash/user_keep.log"
BAD_FP="0000000000000000000000000000000000000000000000000000000000000000"

# Bad fingerprint MUST fail closed
if env -u BASH_ENV bash deploy/install_usb_ssh.sh \
    --sim-root "$SIM_ROOT" \
    --core-bin build/cic_host_vm \
    --nor-shim cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml \
    --config config/dash.conf \
    --expected-fp "$BAD_FP" \
    --actual-fp-file "$ROOT_TMP/cic_hmi.bin" 2>/dev/null; then
  echo "[FAIL] S05a: Installer accepted mismatched fingerprint!" >&2; exit 1
fi

# Good fingerprint installs e84_f1_core + dash.conf + watchdog_boot.sh + plugin.xml + manifest
env -u BASH_ENV bash deploy/install_usb_ssh.sh \
    --sim-root "$SIM_ROOT" \
    --core-bin build/cic_host_vm \
    --nor-shim cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml \
    --config config/dash.conf \
    --expected-fp "$GOOD_FP" \
    --actual-fp-file "$ROOT_TMP/cic_hmi.bin"

test -x "$SIM_ROOT/mnt/hbdebug/e84_dash/e84_f1_core"
test -x "$SIM_ROOT/mnt/hbdebug/e84_dash/watchdog_boot.sh"
test -f "$SIM_ROOT/mnt/hbdebug/e84_dash/dash.conf"
test -f "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml"
test -f "$SIM_ROOT/mnt/hbdebug/e84_dash_backup/install.manifest"
test -f "$SIM_ROOT/mnt/hbdebug/e84_dash_backup/RDL_orig/oem_orig.dat"

# R2-08: Cold boot through installed watchdog_boot.sh succeeds cleanly (2 frames)
env -u BASH_ENV bash "$SIM_ROOT/mnt/hbdebug/e84_dash/watchdog_boot.sh" --sim-root "$SIM_ROOT" --frames 2 >/dev/null
echo "[PASS] S05b (R2-08): Cold boot through installed watchdog_boot.sh -> e84_f1_core succeeded"

# 1st rollback removes only our files and restores OEM NOR + preserves pre-existing HDD file
env -u BASH_ENV bash deploy/rollback_clean.sh --sim-root "$SIM_ROOT"
test ! -e "$SIM_ROOT/mnt/hbdebug/e84_dash/e84_f1_core"
test ! -e "$SIM_ROOT/mnt/hbdebug/e84_dash/watchdog_boot.sh"
test ! -e "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml"
grep -q "OEM_RDL_ORIGINAL_V1"  "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem_orig.dat"
grep -q "PREEXISTING_USER_LOG" "$SIM_ROOT/mnt/hbdebug/e84_dash/user_keep.log"

# R2-06 CRITICAL: 2nd (and 3rd) REPEATED rollback MUST NOT delete OEM NOR or HDD files!
env -u BASH_ENV bash deploy/rollback_clean.sh --sim-root "$SIM_ROOT"
env -u BASH_ENV bash deploy/rollback_clean.sh --sim-root "$SIM_ROOT"
grep -q "OEM_RDL_ORIGINAL_V1"  "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem_orig.dat"
grep -q "PREEXISTING_USER_LOG" "$SIM_ROOT/mnt/hbdebug/e84_dash/user_keep.log"
echo "[PASS] S05c (R2-06): 1st, 2nd & 3rd repeated rollbacks preserved OEM NOR & pre-existing HDD files"

# ---------------------------------------------------------------------------
# S06 / D02 / R2-08: watchdog_boot.sh & cic_host_vm fail-closed on disabled.flag & missing bin
# ---------------------------------------------------------------------------
WD_STATE="$ROOT_TMP/wd_tripped"
mkdir -p "$WD_STATE"
echo "TRIPPED" > "$WD_STATE/disabled.flag"
set +e
./build/cic_host_vm --state-dir "$WD_STATE" >/dev/null 2>&1
RC=$?
set -e
if [[ "$RC" -ne 2 ]]; then
  echo "[FAIL] S06a: cic_host_vm did not fail-closed on disabled.flag (rc=$RC, expected 2)" >&2; exit 1
fi
test -f "$WD_STATE/disabled.flag"

# Missing binary via watchdog_boot.sh MUST exit non-zero (127)
MISS_ROOT="$ROOT_TMP/miss_bin"
mkdir -p "$MISS_ROOT/mnt/hbdebug/e84_dash"
set +e
env -u BASH_ENV bash deploy/watchdog_boot.sh --sim-root "$MISS_ROOT" >/dev/null 2>&1
RC_MISS=$?
set -e
if [[ "$RC_MISS" -eq 0 ]]; then
  echo "[FAIL] S06b (R2-08): watchdog_boot.sh exited 0 when e84_f1_core was missing!" >&2; exit 1
fi
echo "[PASS] S06 (D02/R2-08): disabled.flag (rc=2) and missing binary (rc=$RC_MISS) both fail-closed"

echo "ALL SHELL DEPLOYMENT, TRANSACTIONAL ROLLBACK & AUDIT TESTS PASSED!"
