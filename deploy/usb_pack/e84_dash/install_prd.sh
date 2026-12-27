#!/bin/ksh
set -eu

if [ "$#" -ne 1 ]; then
  echo 'Usage: ksh install_prd.sh /path/to/verified/usb/e84_dash' >&2
  exit 2
fi
src=$1
media_tag=${E84_INSTALL_MEDIA_TAG:-}
verify="$src/e84_deploy_lock"
[ -f "$verify" ] && [ ! -L "$verify" ] && [ -x "$verify" ] || exit 1
hdd=/mnt/hbdebug/e84_dash_prd
plugins=/usr/Hmi/data/ro/Plugins
plugin="$plugins/E84"
efs_mount=/mnt/EFS_RO
min_free_kb=64
menu_files='E84SportData.so E84SportData.xml E84SportData.manifest'
efs_rw=0
menu_changed=0
claim_active=0
incoming_active=0
stage_active=0
claim=""
incoming=""
staged=""
stage=""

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

check_nor_space() {
  [ -d "$efs_mount" ] || return 0
  free_kb=""
  df_tmp="/tmp/e84_df.$$"
  if df -k "$efs_mount" > "$df_tmp" 2>/dev/null && [ -f "$df_tmp" ]; then
    { read -r _hdr; read -r _fs _blocks _used _avail _rest; } < "$df_tmp" 2>/dev/null || true
    free_kb=$_avail
  fi
  rm -f "$df_tmp" 2>/dev/null || true
  case "$free_kb" in
    ''|*[!0-9]*) return 0 ;;
  esac
  if [ "$free_kb" -lt "$min_free_kb" ]; then
    echo "[PRD] Insufficient free space on $efs_mount: ${free_kb}KB < ${min_free_kb}KB" >&2
    return 1
  fi
  return 0
}

cleanup() {
  rc=$?
  set +e
  if [ "$claim_active" -eq 1 ] && [ -n "$claim" ]; then
    rm -f "$claim/.prd-install" "$claim/disabled.flag"
    rmdir "$claim" 2>/dev/null || true
  fi
  if [ "$incoming_active" -eq 1 ] && [ -n "$incoming" ]; then
    rm -f "$staged"
    rmdir "$incoming" 2>/dev/null || true
  fi
  if [ "$stage_active" -eq 1 ] && [ -n "$stage" ]; then
    rm -f "$stage/.prd-install" "$stage/E84SportData.so" "$stage/E84SportData.xml" "$stage/E84SportData.manifest"
    rmdir "$stage" 2>/dev/null || true
  fi
  sync
  if [ "$efs_rw" -eq 1 ]; then
    if remount_efs_ro; then
      efs_rw=0
      echo '[PRD] NOR remounted read-only.'
    else
      echo '[PRD] Failed to remount /mnt/EFS_RO read-only; installation remains disabled.' >&2
      rc=1
    fi
  fi
  sync
  exit "$rc"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM

check_media() {
  if [ -n "$media_tag" ] && { [ ! -f "$media_tag" ] || [ -L "$media_tag" ]; }; then
    echo '[PRD] Installation media removed; package remains inactive.' >&2
    exit 1
  fi
}

check_media
register_menu=0
for file in $menu_files; do
  if [ -e "$src/$file" ] || [ -L "$src/$file" ]; then register_menu=1; fi
done
if [ "$register_menu" -eq 1 ]; then
  for file in $menu_files; do
    [ -f "$src/$file" ] && [ -s "$src/$file" ] && [ ! -L "$src/$file" ] || exit 1
  done
  if [ ! -d "$plugins" ] || [ -e "$plugin" ] || [ -L "$plugin" ]; then
    echo '[PRD] HMI plugin directory missing or E84 already exists. Run recovery before reinstalling.' >&2
    exit 1
  fi
fi

files='e84_telemetry_d e84_dash_ui dash.conf watchdog_boot_dual.sh rollback_clean.sh'
themes='01_bmw_id7 04_amg_super 06_gt3_noon 07_audi_runway 08_lfa_bezel 09_mclaren 10_gtr_mfd 13_amg_engine 16_bmw_live'
for theme in $themes; do
  files="$files themes/$theme.so"
done
for file in $files; do
  [ -f "$src/$file" ] && [ -s "$src/$file" ] && [ ! -L "$src/$file" ] || exit 1
done

if [ ! -e "$hdd" ] && [ ! -L "$hdd" ]; then
  # Publish the ownership marker together with the directory. A power loss
  # before rename leaves only metadata in a separate directory.
  claim="$hdd.claim.$$"
  mkdir "$claim"
  claim_active=1
  echo 'BMW-E84-USB-PRD' > "$claim/.prd-install"
  : > "$claim/disabled.flag"
  sync
  [ ! -e "$hdd" ] && [ ! -L "$hdd" ] || exit 1
  mv "$claim" "$hdd"
  claim_active=0
fi

marker="$hdd/.prd-install"
disabled="$hdd/disabled.flag"
if [ -L "$hdd" ] || [ ! -f "$marker" ] || [ -L "$marker" ] ||
   ! IFS= read -r owner < "$marker" || [ "$owner" != BMW-E84-USB-PRD ] ||
   [ ! -f "$disabled" ] || [ -L "$disabled" ] || [ -L "$hdd/themes" ]; then
  echo '[PRD] Destination is active or not owned by this installer.' >&2
  exit 1
fi
for file in $files; do
  if [ -e "$hdd/$file" ] || [ -L "$hdd/$file" ]; then
    echo '[PRD] Package files already exist. Run recovery before reinstalling.' >&2
    exit 1
  fi
done

incoming="$hdd/.e84-incoming"
if [ -L "$incoming" ]; then
  echo '[PRD] Incoming staging path is a symlink.' >&2
  exit 1
fi
[ -d "$incoming" ] || mkdir "$incoming"
staged="$incoming/file"
incoming_active=1
[ -d "$hdd/themes" ] || mkdir "$hdd/themes"
for file in $files; do
  check_media
  cp "$src/$file" "$staged"
  if ! "$verify" --verify "$src/$file" "$staged"; then
    echo "[PRD] Staging verification failed: $file" >&2
    exit 1
  fi
  case "$file" in
    e84_telemetry_d|e84_dash_ui|*.sh) chmod 0755 "$staged" ;;
    *) chmod 0644 "$staged" ;;
  esac
  [ ! -e "$hdd/$file" ] && [ ! -L "$hdd/$file" ] || exit 1
  mv "$staged" "$hdd/$file"
  if ! "$verify" --verify "$src/$file" "$hdd/$file"; then
    echo "[PRD] Installed copy verification failed: $file" >&2
    exit 1
  fi
done
rmdir "$incoming" 2>/dev/null || true
incoming_active=0
sync
[ -s "$src/dash.conf" ] || exit 1
if [ "$register_menu" -eq 1 ]; then
  # Stage on the plugin filesystem so neither HmiMain nor recovery sees a partial directory.
  # On read-only NOR (/mnt/EFS_RO), check free space and remount rw only if staging fails.
  stage="$plugins/.e84-sport-data"
  if [ -L "$stage" ]; then
    echo '[PRD] Plugin staging path is a symlink.' >&2
    exit 1
  fi
  if ! mkdir "$stage" 2>/dev/null; then
    if [ -e "$stage" ]; then
      echo '[PRD] Plugin staging directory already exists. Run recovery before reinstalling.' >&2
      exit 1
    fi
    [ -d "$efs_mount" ] || { echo '[PRD] Plugin directory is not writable.' >&2; exit 1; }
    check_nor_space || exit 1
    remount_efs_rw || { echo '[PRD] Failed to remount /mnt/EFS_RO read-write.' >&2; exit 1; }
    efs_rw=1
    mkdir "$stage"
  fi
  stage_active=1
  echo 'BMW-E84-SPORT-DATA' > "$stage/.prd-install"
  for file in $menu_files; do
    cp "$src/$file" "$stage/$file"
    if ! "$verify" --verify "$src/$file" "$stage/$file"; then
      echo "[PRD] Sport Data staging verification failed: $file" >&2
      exit 1
    fi
  done
  chmod 0644 "$stage/E84SportData.xml" "$stage/E84SportData.manifest"
  chmod 0555 "$stage/E84SportData.so"
  sync
  check_media
  [ -s "$src/E84SportData.manifest" ] && [ ! -e "$plugin" ] && [ ! -L "$plugin" ] || exit 1
  mv "$stage" "$plugin"
  stage_active=0
  sync
  menu_changed=1
  if [ "$efs_rw" -eq 1 ]; then
    if remount_efs_ro; then
      efs_rw=0
      echo '[PRD] NOR remounted read-only.'
    else
      echo '[PRD] Failed to remount /mnt/EFS_RO read-only; installation remains disabled.' >&2
      exit 1
    fi
  fi
  echo '[PRD] Sport Data registered for the next HMI start.'
fi
check_media
rm -f "$disabled"
sync
echo "[PRD] MENU_CHANGED=$menu_changed"
echo "[PRD] Installed at $hdd"
