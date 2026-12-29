#!/bin/ksh
set -eu

hdd=/mnt/hbdebug/e84_dash_prd
plugins=/usr/Hmi/data/ro/Plugins
efs_mount=/mnt/EFS_RO
efs_rw=0

remount_efs_rw() {
  mount -uw "$efs_mount" 2>/dev/null && return 0
  mount -u -o rw "$efs_mount" 2>/dev/null && return 0
  mount -uw -o noatime "$efs_mount" 2>/dev/null && return 0
  mount -u -w /dev/fs0p3 "$efs_mount" 2>/dev/null && return 0
  return 1
}

remount_efs_ro() {
  mount -ur "$efs_mount" 2>/dev/null && return 0
  mount -u -o ro "$efs_mount" 2>/dev/null && return 0
  mount -ur -o noatime "$efs_mount" 2>/dev/null && return 0
  mount -u -r /dev/fs0p3 "$efs_mount" 2>/dev/null && return 0
  return 1
}

cleanup() {
  rc=$?
  set +e
  sync
  if [ "$efs_rw" -eq 1 ]; then
    if remount_efs_ro; then
      efs_rw=0
      echo '[PRD] NOR remounted read-only.'
    else
      echo '[PRD] Failed to remount /mnt/EFS_RO read-only.' >&2
      rc=1
    fi
  fi
  sync
  exit "$rc"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
marker="$hdd/.prd-install"
hdd_found=0
if [ -e "$hdd" ] || [ -L "$hdd" ]; then
  hdd_found=1
  if [ -L "$hdd" ] || [ ! -f "$marker" ] || [ -L "$marker" ] ||
     ! IFS= read -r owner < "$marker" || [ "$owner" != BMW-E84-USB-PRD ]; then
    echo '[PRD] Directory is not owned by the USB PRD installer; rollback stopped.' >&2
    exit 1
  fi

  # Both binaries check this flag before startup and while running.
  disabled="$hdd/disabled.flag"
  if [ -L "$disabled" ]; then
    echo '[PRD] Disable marker is a symlink; rollback stopped.' >&2
    exit 1
  fi
  if [ ! -f "$disabled" ]; then
    (set -C; : > "$disabled")
  fi
  sync
fi

plugin_removed=0
for plugin in "$plugins/E84" "$plugins/.e84-sport-data"; do
  marker="$plugin/.prd-install"
  if [ ! -L "$plugin" ] && [ -f "$marker" ] && [ ! -L "$marker" ] &&
     IFS= read -r owner < "$marker" && [ "$owner" = BMW-E84-SPORT-DATA ]; then
    # Remove the registration first so the next boot cannot load it.
    # On read-only NOR (/mnt/EFS_RO), remount rw only if removal fails.
    if ! rm -f "$plugin/E84SportData.manifest" "$plugin/E84SportData.xml" 2>/dev/null; then
      if [ -d "$efs_mount" ] && [ "$efs_rw" -eq 0 ] && remount_efs_rw; then
        efs_rw=1
        rm -f "$plugin/E84SportData.manifest" "$plugin/E84SportData.xml"
      else
        echo '[PRD] Failed to remove Sport Data registration files.' >&2
        exit 1
      fi
    fi
    sync
    if ! rm -f "$plugin/E84SportData.so" 2>/dev/null; then
      if [ -d "$efs_mount" ] && [ "$efs_rw" -eq 0 ] && remount_efs_rw; then
        efs_rw=1
        if ! rm -f "$plugin/E84SportData.so"; then
          echo '[PRD] Sport Data registration removed; restart HmiMain and repeat recovery.' >&2
          exit 1
        fi
      else
        echo '[PRD] Sport Data registration removed; restart HmiMain and repeat recovery.' >&2
        exit 1
      fi
    fi
    rm -f "$marker"
    rmdir "$plugin" 2>/dev/null || true
    sync
    plugin_removed=1
  fi
done
if [ "$hdd_found" -eq 0 ]; then
  if [ "$plugin_removed" -eq 1 ]; then
    echo '[PRD] Sport Data registration removed. HDD state was unavailable; rerun recovery if it comes back.'
  else
    echo '[PRD] No USB PRD installation found.'
  fi
  exit 0
fi

for attempt in 1 2 3 4 5; do
  if [ ! -e /dev/name/local/e84-dash-ui ] && [ ! -e /dev/name/local/e84-writer-e84_telemetry_v2 ] &&
     [ ! -e /dev/name/local/e84-writer-e84_hmi_cache_v2 ]; then
    if [ -L "$hdd/themes" ]; then
      echo '[PRD] Theme directory is a symlink; rollback stopped.' >&2
      exit 1
    fi
    for theme in 01_bmw_id7 04_amg_super 06_gt3_noon 07_audi_runway 08_lfa_bezel 09_mclaren 10_gtr_mfd 13_amg_engine 16_bmw_live; do
      rm -f "$hdd/themes/$theme.so"
    done
    rmdir "$hdd/themes" 2>/dev/null || true
    rm -f "$hdd/e84_telemetry_d" "$hdd/e84_dash_ui" "$hdd/dash.conf" "$hdd/watchdog_boot_dual.sh" \
      "$hdd/rollback_clean.sh" "$hdd/input" "$hdd/input.proc"
    incoming="$hdd/.e84-incoming"
    if [ -d "$incoming" ] && [ ! -L "$incoming" ]; then
      rm -f "$incoming/file"
      rmdir "$incoming" 2>/dev/null || true
    fi
    # Retain ownership and the stop marker for idempotent recovery and reinstall.
    sync
    echo "[PRD] USB PRD package removed; user files retained in $hdd."
    exit 0
  fi
  sleep 1
done
echo '[PRD] A dashboard process still holds its lock; installation remains disabled. Retry after it stops.' >&2
exit 1
