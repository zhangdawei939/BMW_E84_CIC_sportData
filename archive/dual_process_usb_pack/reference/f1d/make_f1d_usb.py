#!/usr/bin/env python3
"""Generate FAT32 glovebox USB installer & clean uninstaller packages for BMW E84 CIC F1 Dashboard (F1D).

Architecture:
  1. Two-stage USB launch:
     - Root `copie_scr.sh` (encoded with stock CIC 0x001BE3AC PRNG XOR)
     - Plaintext `F1D/install.sh` (or `F1D_UNINSTALL/uninstall.sh`)
  2. Strict CIC QNX 6.3.2 ksh portability:
     - NO `mkdir -p`, `cat`, `grep`, `sed`, `awk`, `head`, `tail`, `tr`, `cmp`, `expr`, `rmdir`
     - Single-level recursive `usbdir()` for FAT32 `/fs/usb0`
     - `/tmp` treated as shmem (top-level single files, full overwrites only)
  3. Transactional & anti-brick safety:
     - Checks `/mnt/EFS_RO` free space >= 64 KB before NOR writes
     - `trap cleanup EXIT` guarantees `sync` + `mount -ur /mnt/EFS_RO` on every exit path
     - Atomic `inst()`: verify -> cp .new -> verify -> chmod -> mv -f -> final verify
     - Backs up any existing `Plugins/F1D` to USB `F1DBACKUP/` before overwriting
     - Never touches `Plugins/CPL`, `Plugins/AAP`, `Plugins/SDP`, or `HmiMain`
     - Conditional `sysmgr_reboot()` ONLY when `CHANGED=1` and `RC=0` (prevents boot loops)
"""
import argparse
import shutil
import sys
import zipfile
from pathlib import Path

KIT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(KIT_DIR))
from encdec_sh import transform  # noqa: E402

DEFAULT_XML = """<?xml version="1.0" encoding="UTF-8"?>
<plugin id="F1D" name="F1 Telemetry" connector="0" />
"""

DEFAULT_MANIFEST = """Plugin-Name: F1DPlugin
Plugin-Lib: F1DPlugin.so
Plugin-XML: F1DPlugin.xml
"""

INSTALL_COPIE_PLAIN = r"""#!/bin/ksh
# BMW E84 CIC F1 Dashboard - Two-Stage USB Launcher (F1D_INSTALL_V1)
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
export PATH
umask 022

USB=""
for attempt in 1 2 3; do
  candidate=""
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    [ -f "$d/copie_scr.sh" ] || continue
    if [ -z "$candidate" ]; then candidate="$d"; else candidate="multiple"; fi
    [ -f "$d/F1D/install.sh" ] || continue
    tag=""
    { read -r first; read -r tag; } < "$d/F1D/install.sh" 2>/dev/null
    [ "$tag" = "# F1D_INSTALL_V1" ] || continue
    if [ -n "$USB" ]; then
      for dup in "$USB" "$d"; do
        echo "F1D_INSTALL FAIL_MULTIPLE_USB" >> "$dup/F1D_TRACE.TXT"
      done
      /bin/sync 2>/dev/null
      sync 2>/dev/null
      exit 1
    fi
    USB="$d"
  done
  [ -n "$USB" ] && break
  [ "$attempt" -eq 3 ] || sleep 1 2>/dev/null
done

if [ -z "$USB" ]; then
  if [ -n "$candidate" ] && [ "$candidate" != "multiple" ]; then
    echo "F1D_INSTALL FAIL_LAYOUT" >> "$candidate/F1D_TRACE.TXT"
    /bin/sync 2>/dev/null
    sync 2>/dev/null
  fi
  exit 1
fi

TRACE="$USB/F1D_TRACE.TXT"
LOG="$USB/F1D_INSTALL.log"
echo "F1D_INSTALL START attempt=$attempt usb=$USB" >> "$TRACE" || exit 80
if ! echo "F1D_RUNNING" > "$USB/DONE" || ! echo "=== F1D INSTALL LOG ===" > "$LOG"; then
  echo "FAIL_USB_WRITE" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  exit 80
fi
/bin/sync 2>/dev/null
sync 2>/dev/null

rm -f /tmp/f1d_need_reboot 2>/dev/null
/bin/ksh "$USB/F1D/install.sh" "$USB" >> "$LOG" 2>&1
RC=$?

result=""
[ -f "$USB/DONE" ] && read -r result < "$USB/DONE" 2>/dev/null
if [ "$RC" -ne 0 ] || [ "$result" != "OK" ]; then
  case "$result" in
    FAIL_*) ;;
    *)
      if [ "$RC" -ne 0 ]; then
        result="FAIL_SCRIPT_$RC"
      else
        result="FAIL_NO_DONE"
      fi
      echo "$result" > "$USB/DONE"
      ;;
  esac
  echo "F1D_INSTALL $result" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  [ "$RC" -ne 0 ] && exit "$RC"
  exit 1
fi

/bin/sync 2>/dev/null
sync 2>/dev/null
if [ -f /tmp/f1d_need_reboot ]; then
  rm -f /tmp/f1d_need_reboot 2>/dev/null
  echo "F1D_INSTALL OK_REBOOTING" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  if [ -x /tmp/f1d_helper ]; then
    /tmp/f1d_helper sysreboot 3 >> "$LOG" 2>&1
  fi
else
  echo "F1D_INSTALL OK_UP_TO_DATE_NO_REBOOT" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
fi
exit 0
"""

INSTALL_SH = r"""#!/bin/ksh
# F1D_INSTALL_V1
# BMW E84 X1 (CIC HIGH) F1 Telemetry Dashboard - Transactional USB Installer
# Strict CIC ksh: no mkdir -p, cat, grep, sed, awk, head, tail, tr, cmp, expr, rmdir.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
export PATH
umask 022

USB="$1"
SRC="$USB/F1D"
PLUG="/mnt/EFS_RO/Hmi/data/ro/Plugins"
NOR_DIR="$PLUG/F1D"
HDD_DIR="/mnt/hbdebug/e84_dash"
BK_DIR="$USB/F1DBACKUP"
HELPER="/tmp/f1d_helper"
MIN_FREE_KB=64
EFS_RW=0
CHANGED=0

flush() {
  /bin/sync 2>/dev/null
  sync 2>/dev/null
}

remount_rw() {
  mount -uw /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -o rw /mnt/EFS_RO 2>/dev/null && return 0
  mount -uw -o noatime /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -w /dev/fs0p3 /mnt/EFS_RO 2>/dev/null && return 0
  return 1
}

remount_ro() {
  mount -ur /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -o ro /mnt/EFS_RO 2>/dev/null && return 0
  mount -ur -o noatime /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -r /dev/fs0p3 /mnt/EFS_RO 2>/dev/null && return 0
  return 1
}

cleanup() {
  flush
  if [ "$EFS_RW" -eq 1 ]; then
    sleep 1 2>/dev/null || true
    if remount_ro; then
      EFS_RW=0
      echo "NOR_REMOUNT_RO_OK"
    else
      echo "WARN: NOR_REMOUNT_RO_FAILED"
    fi
  fi
  flush
}
trap cleanup EXIT

fail() {
  CODE="$1"
  echo "ERROR: $CODE"
  echo "$CODE" > "$USB/DONE"
  flush
  exit 1
}

# Recursive single-level mkdir (CIC mkdir -p fails across /fs and /mnt)
mkpath() {
  [ -d "$1" ] && return 0
  parent="${1%/*}"
  if [ -n "$parent" ] && [ "$parent" != "$1" ]; then
    mkpath "$parent" || return 1
  fi
  mkdir "$1" 2>/dev/null || [ -d "$1" ]
}

# Stage & self-test f1d_helper in /tmp
[ -f "$SRC/f1d_helper" ] || fail "FAIL_NO_HELPER"
cp "$SRC/f1d_helper" "$HELPER" || fail "FAIL_HELPER_CP"
chmod 755 "$HELPER" || fail "FAIL_HELPER_CHMOD"
"$HELPER" ping || fail "FAIL_HELPER_PING"
"$HELPER" verify "$HELPER" "$SRC/f1d_helper" || fail "FAIL_HELPER_VERIFY"
echo "HELPER_READY"

# Log detected HMI firmware build (read-only)
if [ -f /usr/Hmi/bin/HmiMain ]; then
  echo "HMI_BUILD_PROBE:"
  "$HELPER" hmi-build /usr/Hmi/bin/HmiMain || echo "HMI_BUILD_UNKNOWN"
fi

# Verify required payload files exist on USB
for req in nor/F1DPlugin.so nor/F1DPlugin.xml nor/F1DPlugin.manifest hdd/libf1d_core.so hdd/dash.conf; do
  [ -f "$SRC/$req" ] || fail "FAIL_MISSING_PAYLOAD"
done

# Check NOR free space (df -k /mnt/EFS_RO) when fresh install
if [ ! -d "$NOR_DIR" ]; then
  free_kb=""
  df -k /mnt/EFS_RO > /tmp/f1d_df 2>/dev/null
  if [ -f /tmp/f1d_df ]; then
    { read -r hdr; read -r fs blocks used avail pct mnt; } < /tmp/f1d_df 2>/dev/null
    free_kb="$avail"
    rm -f /tmp/f1d_df 2>/dev/null
  fi
  echo "NOR_FREE_KB=${free_kb:-unknown}"
  case "$free_kb" in
    ''|*[!0-9]*) ;;
    *)
      if [ "$free_kb" -lt "$MIN_FREE_KB" ]; then
        fail "FAIL_NOR_SPACE"
      fi
      ;;
  esac
fi

# Atomic verified file installer: inst SRC DST MODE
inst() {
  src_f="$1"
  dst_f="$2"
  mode_f="$3"
  if [ -f "$dst_f" ] && "$HELPER" verify "$dst_f" "$src_f"; then
    echo "SAME $dst_f"
    return 0
  fi
  cp "$src_f" "$dst_f.new" || fail "FAIL_CP"
  if ! "$HELPER" verify "$dst_f.new" "$src_f"; then
    rm -f "$dst_f.new" 2>/dev/null
    fail "FAIL_VERIFY_NEW"
  fi
  chmod "$mode_f" "$dst_f.new" || {
    rm -f "$dst_f.new" 2>/dev/null
    fail "FAIL_CHMOD"
  }
  mv -f "$dst_f.new" "$dst_f" || {
    rm -f "$dst_f.new" 2>/dev/null
    fail "FAIL_MV"
  }
  if ! "$HELPER" verify "$dst_f" "$src_f"; then
    fail "FAIL_VERIFY_FINAL"
  fi
  echo "INSTALLED $dst_f"
  CHANGED=1
  return 0
}

# 1. Install HDD core engine & config first (zero NOR risk)
mkpath "$HDD_DIR" || fail "FAIL_HDD_DIR"
inst "$SRC/hdd/libf1d_core.so" "$HDD_DIR/libf1d_core.so" 755
if [ ! -f "$HDD_DIR/dash.conf" ]; then
  inst "$SRC/hdd/dash.conf" "$HDD_DIR/dash.conf" 644
else
  echo "KEEP_EXISTING $HDD_DIR/dash.conf"
fi
if [ -f "$SRC/hdd/hmi_profile.ini" ]; then
  inst "$SRC/hdd/hmi_profile.ini" "$HDD_DIR/hmi_profile.ini" 644
fi
# Clear any stale boot-fuse lock on explicit fresh install/upgrade
rm -f "$HDD_DIR/boot_try.lock" 2>/dev/null

# 2. Back up any existing NOR Plugins/F1D to USB before touching NOR
if [ -d "$NOR_DIR" ]; then
  if mkpath "$BK_DIR"; then
    for oldf in F1DPlugin.so F1DPlugin.xml F1DPlugin.manifest; do
      if [ -f "$NOR_DIR/$oldf" ]; then
        cp "$NOR_DIR/$oldf" "$BK_DIR/$oldf" 2>/dev/null && echo "BACKUP $oldf"
      fi
    done
  fi
fi

# 3. Check if NOR needs changes before remounting RW
NOR_NEED=0
for nf in F1DPlugin.so F1DPlugin.xml F1DPlugin.manifest; do
  if [ ! -f "$NOR_DIR/$nf" ] || ! "$HELPER" verify "$NOR_DIR/$nf" "$SRC/nor/$nf"; then
    NOR_NEED=1
  fi
done

if [ "$NOR_NEED" -eq 1 ]; then
  remount_rw || fail "FAIL_NOR_RW"
  EFS_RW=1
  mkpath "$NOR_DIR" || fail "FAIL_NOR_DIR"
  inst "$SRC/nor/F1DPlugin.so" "$NOR_DIR/F1DPlugin.so" 755
  inst "$SRC/nor/F1DPlugin.xml" "$NOR_DIR/F1DPlugin.xml" 644
  inst "$SRC/nor/F1DPlugin.manifest" "$NOR_DIR/F1DPlugin.manifest" 644
  flush
  if remount_ro; then
    EFS_RW=0
    echo "NOR_REMOUNT_RO_OK"
  fi
else
  echo "NOR_ALREADY_UP_TO_DATE"
fi

if [ "$CHANGED" -eq 1 ]; then
  echo "1" > /tmp/f1d_need_reboot
fi

echo "OK" > "$USB/DONE"
echo "F1D_INSTALL_DONE changed=$CHANGED"
flush
exit 0
"""

UNINSTALL_COPIE_PLAIN = r"""#!/bin/ksh
# BMW E84 CIC F1 Dashboard - Two-Stage USB Uninstaller Launcher (F1D_UNINSTALL_V1)
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
export PATH
umask 022

USB=""
for attempt in 1 2 3; do
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    [ -f "$d/copie_scr.sh" ] || continue
    [ -f "$d/F1D_UNINSTALL/uninstall.sh" ] || continue
    tag=""
    { read -r first; read -r tag; } < "$d/F1D_UNINSTALL/uninstall.sh" 2>/dev/null
    [ "$tag" = "# F1D_UNINSTALL_V1" ] || continue
    USB="$d"
    break
  done
  [ -n "$USB" ] && break
  [ "$attempt" -eq 3 ] || sleep 1 2>/dev/null
done
[ -n "$USB" ] || exit 1

TRACE="$USB/F1D_UNINSTALL_TRACE.TXT"
LOG="$USB/F1D_UNINSTALL.log"
echo "F1D_UNINSTALL START attempt=$attempt usb=$USB" >> "$TRACE" || exit 80
echo "=== F1D UNINSTALL LOG ===" > "$LOG" || exit 80
echo "F1D_UNINSTALL_RUNNING" > "$USB/DONE" || exit 80
/bin/sync 2>/dev/null
sync 2>/dev/null

rm -f /tmp/f1d_need_reboot 2>/dev/null
/bin/ksh "$USB/F1D_UNINSTALL/uninstall.sh" "$USB" >> "$LOG" 2>&1
RC=$?

result=""
[ -f "$USB/DONE" ] && read -r result < "$USB/DONE" 2>/dev/null
if [ "$RC" -ne 0 ] || [ "$result" != "OK" ]; then
  echo "F1D_UNINSTALL FAIL rc=$RC result=$result" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  [ "$RC" -ne 0 ] && exit "$RC"
  exit 1
fi

/bin/sync 2>/dev/null
sync 2>/dev/null
if [ -f /tmp/f1d_need_reboot ]; then
  rm -f /tmp/f1d_need_reboot 2>/dev/null
  echo "F1D_UNINSTALL OK_REBOOTING" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  if [ -x /tmp/f1d_helper ]; then
    /tmp/f1d_helper sysreboot 3 >> "$LOG" 2>&1
  fi
else
  echo "F1D_UNINSTALL ALREADY_CLEAN_NO_REBOOT" >> "$TRACE"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
fi
exit 0
"""

UNINSTALL_SH = r"""#!/bin/ksh
# F1D_UNINSTALL_V1
# BMW E84 X1 (CIC HIGH) F1 Telemetry Dashboard - Clean Rollback / Uninstaller
# Removes ONLY Plugins/F1D and /mnt/hbdebug/e84_dash. Never touches CPL/AAP/SDP/HmiMain.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
export PATH
umask 022

USB="$1"
SRC="$USB/F1D_UNINSTALL"
NOR_DIR="/mnt/EFS_RO/Hmi/data/ro/Plugins/F1D"
HDD_DIR="/mnt/hbdebug/e84_dash"
REC_DIR="$USB/F1D_RECOVERY"
HELPER="/tmp/f1d_helper"
EFS_RW=0
REMOVED=0

flush() {
  /bin/sync 2>/dev/null
  sync 2>/dev/null
}

remount_rw() {
  mount -uw /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -o rw /mnt/EFS_RO 2>/dev/null && return 0
  mount -uw -o noatime /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -w /dev/fs0p3 /mnt/EFS_RO 2>/dev/null && return 0
  return 1
}

remount_ro() {
  mount -ur /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -o ro /mnt/EFS_RO 2>/dev/null && return 0
  mount -ur -o noatime /mnt/EFS_RO 2>/dev/null && return 0
  mount -u -r /dev/fs0p3 /mnt/EFS_RO 2>/dev/null && return 0
  return 1
}

cleanup() {
  flush
  if [ "$EFS_RW" -eq 1 ]; then
    sleep 1 2>/dev/null || true
    if remount_ro; then
      EFS_RW=0
      echo "NOR_REMOUNT_RO_OK"
    else
      echo "WARN: NOR_REMOUNT_RO_FAILED"
    fi
  fi
  flush
}
trap cleanup EXIT

fail() {
  echo "ERROR: $1"
  echo "$1" > "$USB/DONE"
  flush
  exit 1
}

mkpath() {
  [ -d "$1" ] && return 0
  parent="${1%/*}"
  if [ -n "$parent" ] && [ "$parent" != "$1" ]; then
    mkpath "$parent" || return 1
  fi
  mkdir "$1" 2>/dev/null || [ -d "$1" ]
}

# Check if anything from F1D exists before modifying anything
ANY=0
[ -d "$NOR_DIR" ] && ANY=1
[ -d "$HDD_DIR" ] && ANY=1
for alt in /mnt/hbuser/*/ro/Plugins/F1D; do
  [ -d "$alt" ] && ANY=1
done

if [ "$ANY" -eq 0 ]; then
  echo "NOTHING_TO_REMOVE"
  echo "OK" > "$USB/DONE"
  flush
  exit 0
fi

# Stage f1d_helper to /tmp BEFORE removing any directories
if [ -f "$SRC/f1d_helper" ]; then
  cp "$SRC/f1d_helper" "$HELPER" && chmod 755 "$HELPER" && "$HELPER" verify "$HELPER" "$SRC/f1d_helper"
fi

# Back up logs and dash.conf to USB before deleting HDD_DIR
if [ -d "$HDD_DIR" ]; then
  if mkpath "$REC_DIR"; then
    for f in "$HDD_DIR"/dash.conf "$HDD_DIR"/*.log "$HDD_DIR"/boot_try.lock; do
      [ -f "$f" ] || continue
      bn="${f##*/}"
      cp "$f" "$REC_DIR/$bn" 2>/dev/null && echo "SAVED_RECOVERY $bn"
    done
  fi
fi

# 1. Remove NOR Plugins/F1D
if [ -d "$NOR_DIR" ]; then
  remount_rw || fail "FAIL_NOR_RW"
  EFS_RW=1
  rm -rf "$NOR_DIR" || fail "FAIL_RM_NOR"
  REMOVED=1
  echo "REMOVED $NOR_DIR"
  flush
  if remount_ro; then
    EFS_RW=0
    echo "NOR_REMOUNT_RO_OK"
  fi
fi

# 2. Remove any /mnt/hbuser/*/ro/Plugins/F1D mirrors
for alt in /mnt/hbuser/*/ro/Plugins/F1D; do
  [ -d "$alt" ] || continue
  rm -rf "$alt" 2>/dev/null && {
    REMOVED=1
    echo "REMOVED $alt"
  }
done

# 3. Remove HDD core directory and volatile /dev/shmem files
if [ -d "$HDD_DIR" ]; then
  rm -rf "$HDD_DIR" || fail "FAIL_RM_HDD"
  REMOVED=1
  echo "REMOVED $HDD_DIR"
fi
rm -f /dev/shmem/e84_dash* /dev/shmem/f1d_* 2>/dev/null

if [ "$REMOVED" -eq 1 ]; then
  echo "1" > /tmp/f1d_need_reboot
fi

echo "OK" > "$USB/DONE"
echo "F1D_UNINSTALL_DONE removed=$REMOVED"
flush
exit 0
"""


def write_text_lf(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(text.replace("\r\n", "\n").encode("utf-8"))


def zip_dir(src_dir: Path, zip_path: Path) -> None:
    zip_path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED) as zf:
        for p in sorted(src_dir.rglob("*")):
            if p.is_file():
                zf.write(p, p.relative_to(src_dir).as_posix())


def build_packages(args: argparse.Namespace) -> None:
    out_root: Path = args.out_dir
    inst_dir = out_root / "usb_install"
    uninst_dir = out_root / "usb_uninstall"
    for d in (inst_dir, uninst_dir):
        if d.exists():
            shutil.rmtree(d)
        d.mkdir(parents=True, exist_ok=True)

    helper_path: Path = args.helper
    if not helper_path.is_file():
        raise SystemExit(f"Missing SH-4 f1d_helper at {helper_path}. Run build_f1d_helper.py first.")

    # --- Build Install USB ---
    (inst_dir / "copie_scr.sh").write_bytes(transform(INSTALL_COPIE_PLAIN.replace("\r\n", "\n").encode("utf-8")))
    write_text_lf(inst_dir / "F1D" / "install.sh", INSTALL_SH)
    shutil.copy2(helper_path, inst_dir / "F1D" / "f1d_helper")

    nor_dir = inst_dir / "F1D" / "nor"
    hdd_dir = inst_dir / "F1D" / "hdd"
    nor_dir.mkdir(parents=True, exist_ok=True)
    hdd_dir.mkdir(parents=True, exist_ok=True)

    if args.staging_demo:
        (nor_dir / "F1DPlugin.so").write_bytes(b"F1D_STAGING_SHIM_PLACEHOLDER_REPLACE_WITH_SH4_SO\n")
        (hdd_dir / "libf1d_core.so").write_bytes(b"F1D_STAGING_CORE_PLACEHOLDER_REPLACE_WITH_SH4_SO\n")
    else:
        if not args.shim or not args.shim.is_file():
            raise SystemExit("Provide --shim <F1DPlugin.so> (or pass --staging-demo for dry-run packaging).")
        if not args.core or not args.core.is_file():
            raise SystemExit("Provide --core <libf1d_core.so> (or pass --staging-demo for dry-run packaging).")
        shutil.copy2(args.shim, nor_dir / "F1DPlugin.so")
        shutil.copy2(args.core, hdd_dir / "libf1d_core.so")

    if args.xml and args.xml.is_file():
        shutil.copy2(args.xml, nor_dir / "F1DPlugin.xml")
    else:
        write_text_lf(nor_dir / "F1DPlugin.xml", DEFAULT_XML)

    if args.manifest and args.manifest.is_file():
        shutil.copy2(args.manifest, nor_dir / "F1DPlugin.manifest")
    else:
        write_text_lf(nor_dir / "F1DPlugin.manifest", DEFAULT_MANIFEST)

    if args.conf and args.conf.is_file():
        shutil.copy2(args.conf, hdd_dir / "dash.conf")
    else:
        write_text_lf(hdd_dir / "dash.conf", "# E84 CIC F1 Dashboard default config\ntorque_max_nm=350\n")

    if args.hmi_profile and args.hmi_profile.is_file():
        shutil.copy2(args.hmi_profile, hdd_dir / "hmi_profile.ini")

    # --- Build Uninstall / Rollback USB ---
    (uninst_dir / "copie_scr.sh").write_bytes(transform(UNINSTALL_COPIE_PLAIN.replace("\r\n", "\n").encode("utf-8")))
    write_text_lf(uninst_dir / "F1D_UNINSTALL" / "uninstall.sh", UNINSTALL_SH)
    shutil.copy2(helper_path, uninst_dir / "F1D_UNINSTALL" / "f1d_helper")

    # Save plaintext copies for inspection / CI lint
    plain_dir = out_root / "plaintext_scripts"
    write_text_lf(plain_dir / "install_copie_scr.plain.sh", INSTALL_COPIE_PLAIN)
    write_text_lf(plain_dir / "install.sh", INSTALL_SH)
    write_text_lf(plain_dir / "uninstall_copie_scr.plain.sh", UNINSTALL_COPIE_PLAIN)
    write_text_lf(plain_dir / "uninstall.sh", UNINSTALL_SH)

    inst_zip = out_root / "e84_f1d_usb_install.zip"
    uninst_zip = out_root / "e84_f1d_usb_uninstall.zip"
    zip_dir(inst_dir, inst_zip)
    zip_dir(uninst_dir, uninst_zip)
    print(f"Created install USB zip:   {inst_zip} ({inst_zip.stat().st_size} B)")
    print(f"Created uninstall USB zip: {uninst_zip} ({uninst_zip.stat().st_size} B)")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out-dir", type=Path, default=KIT_DIR / "out" / "usb_packages")
    ap.add_argument("--helper", type=Path, default=KIT_DIR / "out" / "helper" / "f1d_helper_sh4")
    ap.add_argument("--shim", type=Path, default=None, help="Compiled QNX SH-4 F1DPlugin.so (<= 24 KB)")
    ap.add_argument("--core", type=Path, default=None, help="Compiled QNX SH-4 libf1d_core.so")
    ap.add_argument("--xml", type=Path, default=None)
    ap.add_argument("--manifest", type=Path, default=None)
    ap.add_argument("--conf", type=Path, default=KIT_DIR.parent.parent / "config" / "dash.conf")
    ap.add_argument("--hmi-profile", type=Path, default=None)
    ap.add_argument("--staging-demo", action="store_true", help="Package with placeholder shim/core for testing")
    args = ap.parse_args()
    build_packages(args)


if __name__ == "__main__":
    main()
