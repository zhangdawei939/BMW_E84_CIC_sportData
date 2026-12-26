#!/usr/bin/env bash
set -euo pipefail

echo "================================================================="
echo "  BMW E84 CIC F1 — SMOKE TEST (6-Gate Fast Release Sanity)"
echo "================================================================="
T0=$(date +%s%3N)

# Gate 1: ELF Audit (fail-closed negative + host-sim positive)
TMP_DIR="$(mktemp -d /tmp/e84_smoke_sh.XXXXXX)"
trap 'rm -rf "$TMP_DIR"' EXIT
echo "plain text" > "$TMP_DIR/not_elf.txt"
! env -u BASH_ENV bash deploy/audit_sh4_elf.sh "$TMP_DIR/not_elf.txt" >/dev/null 2>&1
! env -u BASH_ENV bash deploy/audit_sh4_elf.sh build/cic_host_vm >/dev/null 2>&1
env -u BASH_ENV bash deploy/audit_sh4_elf.sh --allow-host-sim build/cic_host_vm >/dev/null
echo "[SMOKE PASS] Gate 1: ELF audit fail-closed negative & host-sim positive"

# Gates 2-5: C Runtime Smoke Pipeline
./build/test_smoke

# Gate 6: Watchdog Fail-Closed VM Boot + Clean Install/Rollback
mkdir -p "$TMP_DIR/wd_tripped"
echo "TRIPPED" > "$TMP_DIR/wd_tripped/disabled.flag"
set +e
./build/cic_host_vm --state-dir "$TMP_DIR/wd_tripped" >/dev/null 2>&1
RC=$?
set -e
[[ "$RC" -eq 2 ]] || { echo "[SMOKE FAIL] cic_host_vm did not fail-closed (rc=$RC)" >&2; exit 1; }
test -f "$TMP_DIR/wd_tripped/disabled.flag"

SIM_ROOT="$TMP_DIR/sim"
mkdir -p "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
echo "OEM_ORIG" > "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem.dat"
echo "fp_img" > "$TMP_DIR/hmi.bin"
FP="$(sha256sum "$TMP_DIR/hmi.bin" | awk '{print $1}')"
env -u BASH_ENV bash deploy/install_usb_ssh.sh \
  --sim-root "$SIM_ROOT" \
  --core-bin build/cic_host_vm \
  --nor-shim cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/plugin.xml \
  --config config/dash.conf \
  --expected-fp "$FP" \
  --actual-fp-file "$TMP_DIR/hmi.bin" >/dev/null
env -u BASH_ENV bash deploy/rollback_clean.sh --sim-root "$SIM_ROOT" >/dev/null
grep -q "OEM_ORIG" "$SIM_ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL/oem.dat"
echo "[SMOKE PASS] Gate 6: Fail-closed VM boot & Install/Rollback OEM NOR restore"

T1=$(date +%s%3N)
echo "================================================================="
echo "  SMOKE TEST RESULT: 6/6 GATES PASSED in $((T1 - T0)) ms"
echo "================================================================="
