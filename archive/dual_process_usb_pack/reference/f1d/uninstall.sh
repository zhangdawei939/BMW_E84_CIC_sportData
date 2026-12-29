#!/bin/ksh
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
