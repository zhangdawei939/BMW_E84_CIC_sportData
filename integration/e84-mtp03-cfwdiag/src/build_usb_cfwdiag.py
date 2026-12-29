#!/usr/bin/env python3
"""Stage HDD-only cfwdiagd_mtp03 drop-in installer onto BMW_USB.

Zero NOR Flash writes. Zero HmiMain changes. Zero reboot.
Backs up /mnt/hbdebug/cicfw/cfwdiagd -> cfwdiagd.orig before replacing.
Drop empty E84_MTP03_CFWDIAG/rollback on USB to revert cleanly.
"""
import hashlib
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, "/tmp/sprint2research/sd/tools")
from encdec_sh import transform  # noqa: E402

USB_ROOT = pathlib.Path("/media/zdw/BMW_USB")
BIN_PATH = pathlib.Path("/tmp/e84_mtp03_build/cfwdiagd_mtp03")
WORK_DIR = pathlib.Path("/tmp/e84_mtp03_build")

SCRIPT_PLAIN = r"""#!/bin/ksh
# E84 CIC HDD-only cfwdiagd -> native mtp03 drop-in swapper.
# ZERO NOR Flash writes. ZERO HmiMain changes. ZERO reboot.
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
  if [ -d "$d/E84_MTP03_CFWDIAG" ]; then
    USB="$d"
    break
  fi
done
[ -n "$USB" ] || exit 1

OUT="$USB/E84_MTP03_CFWDIAG"
DONE="$OUT/DONE"
LOG="$OUT/install.log"
TARGET="/mnt/hbdebug/cicfw/cfwdiagd"
BAK="/mnt/hbdebug/cicfw/cfwdiagd.orig"
TMP="/mnt/hbdebug/cicfw/cfwdiagd.new"
SRC="$OUT/cfwdiagd_mtp03"

# Always allow rollback even if DONE exists
if [ -f "$OUT/rollback" ]; then
  echo "=== E84 CFWDIAGD ROLLBACK ===" > "$LOG"
  if [ -f "$BAK" ]; then
    cp "$BAK" "$TMP" 2>>"$LOG" && chmod 755 "$TMP" 2>>"$LOG" && mv "$TMP" "$TARGET" 2>>"$LOG"
    slay -f cfwdiagd >> "$LOG" 2>&1
    echo "ROLLED_BACK" >> "$LOG"
    echo "ROLLED_BACK" > "$DONE"
  else
    echo "NO_BACKUP_FOUND" >> "$LOG"
    echo "NO_BACKUP" > "$DONE"
  fi
  ls -la /mnt/hbdebug/cicfw/cfwdiagd* >> "$LOG" 2>&1
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  exit 0
fi

[ -f "$DONE" ] && exit 0

{
  echo "=== E84 CFWDIAGD_MTP03 INSTALL (HDD ONLY) ==="
  ls -la /mnt/hbdebug/cicfw/cfwdiagd* 2>&1
} > "$LOG"

if [ ! -f "$TARGET" ]; then
  echo "ERR_NO_CFW_DIR" >> "$LOG"
  echo "ERR_NO_CFW_DIR" > "$DONE"
  sync
  exit 1
fi

if [ ! -f "$SRC" ]; then
  echo "ERR_NO_SRC" >> "$LOG"
  echo "ERR_NO_SRC" > "$DONE"
  sync
  exit 1
fi

# Backup original once
if [ ! -f "$BAK" ]; then
  cp "$TARGET" "$BAK" 2>>"$LOG"
  chmod 755 "$BAK" 2>>"$LOG"
  if [ ! -f "$BAK" ]; then
    echo "ERR_BACKUP_FAIL" >> "$LOG"
    echo "ERR_BACKUP_FAIL" > "$DONE"
    sync
    exit 1
  fi
  echo "BACKUP_CREATED=$BAK" >> "$LOG"
else
  echo "BACKUP_EXISTS=$BAK" >> "$LOG"
fi

# Copy to temp, verify size matches source, atomically move into place
rm -f "$TMP" 2>/dev/null
cp "$SRC" "$TMP" 2>>"$LOG"
chmod 755 "$TMP" 2>>"$LOG"

# File size via ls -l (no wc/tr dependency on QNX 6.3.2 minimal image)
fsize() {
  _l=`ls -l "$1" 2>/dev/null` || return 1
  set -- $_l
  echo "$5"
}

SZ_SRC=`fsize "$SRC"`
SZ_TMP=`fsize "$TMP"`
echo "SZ_SRC=$SZ_SRC SZ_TMP=$SZ_TMP EXPECTED=27888" >> "$LOG"

if [ -z "$SZ_SRC" ] || [ "$SZ_SRC" != "27888" ] || [ "$SZ_TMP" != "$SZ_SRC" ]; then
  rm -f "$TMP" 2>/dev/null
  echo "ERR_SIZE_MISMATCH" >> "$LOG"
  echo "ERR_SIZE_MISMATCH" > "$DONE"
  sync
  exit 1
fi

# Stop old cfwdiagd so replacement is clean (CFW client auto-spawns new binary on next query)
slay -f cfwdiagd >> "$LOG" 2>&1
if [ "$?" -ne 0 ]; then
  pidin 2>/dev/null | grep cfwdiagd | while read _pid _rest; do
    kill "$_pid" >> "$LOG" 2>&1
  done
fi
sleep 1
mv "$TMP" "$TARGET" 2>>"$LOG"
MV_RC=$?
echo "MV_RC=$MV_RC" >> "$LOG"
if [ "$MV_RC" -ne 0 ]; then
  echo "ERR_MV_FAIL" >> "$LOG"
  echo "ERR_MV_FAIL" > "$DONE"
  sync
  exit 1
fi

# Verify final installed file state and log running cfw processes.
ls -la /mnt/hbdebug/cicfw/cfwdiagd* >> "$LOG" 2>&1
pidin 2>/dev/null | grep cfw >> "$LOG" 2>&1
echo "INSTALLED_OK" >> "$LOG"
echo "OK" > "$DONE"
/bin/sync 2>/dev/null
sync 2>/dev/null
exit 0
"""


def sha256(path: pathlib.Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> None:
    assert BIN_PATH.is_file()
    assert USB_ROOT.is_dir()

    plain_bytes = SCRIPT_PLAIN.replace("\r\n", "\n").encode("ascii")
    plain_path = WORK_DIR / "copie_scr_cfwdiag_plain.ksh"
    plain_path.write_bytes(plain_bytes)

    subprocess.run(["sh", "-n", str(plain_path)], check=True)
    encoded_bytes = transform(plain_bytes)
    assert transform(encoded_bytes) == plain_bytes

    out_dir = USB_ROOT / "E84_MTP03_CFWDIAG"
    out_dir.mkdir(parents=True, exist_ok=True)
    for stale in ("DONE", "rollback"):
        p = out_dir / stale
        if p.exists():
            p.unlink()
    shutil.copy2(BIN_PATH, out_dir / "cfwdiagd_mtp03")
    (out_dir / "copie_scr_plain.ksh").write_bytes(plain_bytes)

    copie = USB_ROOT / "copie_scr.sh"
    copie.write_bytes(encoded_bytes)
    assert transform(copie.read_bytes()) == plain_bytes

    print(f"OK: copie_scr.sh    {sha256(copie)} ({copie.stat().st_size} B)")
    print(f"OK: cfwdiagd_mtp03  {sha256(out_dir / 'cfwdiagd_mtp03')} ({(out_dir / 'cfwdiagd_mtp03').stat().st_size} B)")


if __name__ == "__main__":
    main()
