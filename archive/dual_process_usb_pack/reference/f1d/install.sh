#!/bin/ksh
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
