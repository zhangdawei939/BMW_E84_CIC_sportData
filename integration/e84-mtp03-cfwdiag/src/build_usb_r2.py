#!/usr/bin/env python3
"""Stage Round 2 comprehensive read-only E84 mtp03 probe for ALL dashboard telemetry fields.

Covers: RPM, Speed, Throttle, Boost/MAP, Coolant, Oil Temp, IAT, Torque/Load, Voltage, Fuel,
Gearbox/EGS (0x18), DSC/Steer/G/Brake (0x29), KOMBI (0x60), CIC (0x63), and OBD supported-PID bitmasks.
Zero flash writes, zero HDD writes, zero reboot, strictly read-only 1A/21/22.
"""
import hashlib
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, "/tmp/sprint2research/sd/tools")
from encdec_sh import transform  # noqa: E402

USB_ROOT = pathlib.Path("/media/zdw/BMW_USB")
PROBE_BIN = pathlib.Path("/tmp/e84_mtp03_build/moip_probe")
WORK_DIR = pathlib.Path("/tmp/e84_mtp03_build")

SCRIPT_PLAIN = r"""#!/bin/ksh
# E84 X1 (N20 / MEVD17.2.4) Round 2 comprehensive read-only mtp03 probe (tester=F7 verified).
# ZERO flash writes. ZERO /mnt/hbdebug writes. ZERO /mnt/HBpersistence writes. ZERO reboot.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/proc/boot
export PATH
umask 022

mkd() {
  _d="$1"
  [ -d "$_d" ] && return 0
  case "$_d" in
    /*) _cur="" ;;
    *) _cur="." ;;
  esac
  _ifs="$IFS"
  IFS="/"
  for _part in $_d; do
    [ -z "$_part" ] && continue
    _cur="$_cur/$_part"
    if [ ! -d "$_cur" ]; then
      mkdir "$_cur" || { IFS="$_ifs"; return 1; }
    fi
  done
  IFS="$_ifs"
  return 0
}

USB=""
for d in /fs/usb0 /fs/usb1 /fs/usb2; do
  if [ -d "$d/E84_MTP03_PROBE_R2" ]; then
    USB="$d"
    break
  fi
done
if [ -z "$USB" ]; then
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    if [ -d "$d" ]; then
      USB="$d"
      break
    fi
  done
fi
[ -n "$USB" ] || exit 1

OUT="$USB/E84_MTP03_PROBE_R2"
DONE="$OUT/DONE"
[ -f "$DONE" ] && exit 0
mkd "$OUT" || exit 1

RES="$OUT/runner.log"
echo "=== E84 MTP03 R2 FULL DASH PROBE START ===" > "$RES"

if [ ! -f "$OUT/moip_probe" ]; then
  echo "NO_MOIP_PROBE_BIN" >> "$RES"
  echo "ERR_NO_BIN" > "$DONE"
  sync
  exit 1
fi

cp "$OUT/moip_probe" /tmp/moip_probe 2>>"$RES"
chmod 755 /tmp/moip_probe 2>>"$RES"

# 1) DME 0x12 (MEVD17.2.4): ident, OBD supported-PID masks, RPM, Speed, Throttle, Boost/MAP, Coolant, Oil, IAT, Torque/Load, Voltage, Fuel
echo "=== DME 0x12 FULL ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 1000 --log "$OUT/dme_1.log" \
  12 1A80 22F150 22F400 22F420 22F440 22F460 \
  224000 224300 225805 225822 224408 224402 224807 225819 22580C \
  22F404 22F405 22F40B 22F40C 22F40D 22F40E 22F40F 22F410 22F411 \
  22F42F 22F433 22F442 22F443 22F445 22F449 22F44A 22F45C 22F461 22F462 22F463 >> "$RES" 2>&1
echo "DME1_RC=$?" >> "$RES"

# 2) DME 0x12 second live sample (verify changing values)
sleep 1
echo "=== DME 0x12 SAMPLE2 ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 800 --log "$OUT/dme_2.log" \
  12 224000 225805 225822 224408 22F40C 22F40D 22F405 22F40F 22F411 22F40B >> "$RES" 2>&1
echo "DME2_RC=$?" >> "$RES"

# 3) KOMBI 0x60: voltage, fuel, speed candidates
echo "=== KOMBI 0x60 ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 800 --log "$OUT/kombi.log" \
  60 1A80 210A 210D 2121 22D10D 222000 222010 22F40D >> "$RES" 2>&1
echo "KOMBI_RC=$?" >> "$RES"

# 4) EGS 0x18: gearbox ident, gear & ATF oil temp candidates
echo "=== EGS 0x18 ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 800 --log "$OUT/egs.log" \
  18 1A80 22F150 2101 2102 2103 2104 2105 210A 2120 2121 221000 222000 223000 224000 >> "$RES" 2>&1
echo "EGS_RC=$?" >> "$RES"

# 5) DSC 0x29: steering angle, lateral/longitudinal G, brake pressure candidates
echo "=== DSC 0x29 ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 800 --log "$OUT/dsc.log" \
  29 1A80 22F150 2101 2102 2103 2104 2105 >> "$RES" 2>&1
echo "DSC_RC=$?" >> "$RES"

# 6) CIC 0x63: voltage fallback
echo "=== CIC 0x63 ===" >> "$RES"
/tmp/moip_probe --qnx-chan -t F7 --settle 800 --log "$OUT/cic.log" \
  63 22170C >> "$RES" 2>&1
echo "CIC_RC=$?" >> "$RES"

rm -f /tmp/moip_probe 2>/dev/null
echo "=== E84 MTP03 R2 FULL DASH PROBE END ===" >> "$RES"
echo "OK" > "$DONE"
/bin/sync 2>/dev/null
sync 2>/dev/null
exit 0
"""


def sha256(path: pathlib.Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> None:
    assert PROBE_BIN.is_file()
    assert USB_ROOT.is_dir()

    plain_bytes = SCRIPT_PLAIN.replace("\r\n", "\n").encode("ascii")
    plain_path = WORK_DIR / "copie_scr_r2_plain.ksh"
    plain_path.write_bytes(plain_bytes)

    subprocess.run(["sh", "-n", str(plain_path)], check=True)
    encoded_bytes = transform(plain_bytes)
    assert transform(encoded_bytes) == plain_bytes

    out_dir = USB_ROOT / "E84_MTP03_PROBE_R2"
    out_dir.mkdir(parents=True, exist_ok=True)
    done_file = out_dir / "DONE"
    if done_file.exists():
        done_file.unlink()
    shutil.copy2(PROBE_BIN, out_dir / "moip_probe")
    (out_dir / "copie_scr_plain.ksh").write_bytes(plain_bytes)

    copie = USB_ROOT / "copie_scr.sh"
    copie.write_bytes(encoded_bytes)
    assert transform(copie.read_bytes()) == plain_bytes

    print(f"OK: copie_scr.sh R2 {sha256(copie)} ({copie.stat().st_size} B)")
    print(f"OK: moip_probe      {sha256(out_dir / 'moip_probe')} ({(out_dir / 'moip_probe').stat().st_size} B)")


if __name__ == "__main__":
    main()
