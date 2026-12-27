#!/bin/ksh
# Stage 1 display smoke entry invoked by the CIC shell launcher.
# Strict CIC ksh: avoid mkdir -p, cat, grep, sed, awk, head, tail, tr, cmp, expr, rmdir.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/usr/Hmi/otf
export PATH LD_LIBRARY_PATH

usb=""
for attempt in 1 2 3; do
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    if [ -f "$d/E84-STAGE1-UI.TAG" ] && [ -f "$d/e84-stage1-ui/e84_stage1_ui" ]; then
      usb="$d"
      break
    fi
  done
  [ -n "$usb" ] && break
  [ "$attempt" -eq 3 ] || sleep 1 2>/dev/null
done
[ -n "$usb" ] || exit 0

tag="$usb/E84-STAGE1-UI.TAG"
src="$usb/e84-stage1-ui/e84_stage1_ui"

# Pick a fresh output directory without overwriting previous runs.
out=""
for candidate in \
  "$usb/E84_STAGE1_OUT" \
  "$usb/E84_STAGE1_OUT_1" "$usb/E84_STAGE1_OUT_2" "$usb/E84_STAGE1_OUT_3" \
  "$usb/E84_STAGE1_OUT_4" "$usb/E84_STAGE1_OUT_5" "$usb/E84_STAGE1_OUT_6" \
  "$usb/E84_STAGE1_OUT_7" "$usb/E84_STAGE1_OUT_8" "$usb/E84_STAGE1_OUT_9"; do
  if [ ! -e "$candidate" ]; then
    if mkdir "$candidate" 2>/dev/null; then
      out="$candidate"
      break
    fi
  fi
done
[ -n "$out" ] || exit 1

status="$out/STATUS.TXT"
log="$out/STAGE1_UI.LOG"
echo "STARTED usb=$usb" > "$status" || exit 1
echo "=== E84 STAGE 1 DISPLAY SMOKE LOG ===" > "$log" || exit 1
/bin/sync 2>/dev/null
sync 2>/dev/null

# Stage binary to /tmp (or /dev/shmem) top-level file so unplugging USB does not fault pages.
if [ -d /tmp ]; then
  staged=/tmp/e84_stage1_ui
else
  staged=/dev/shmem/e84_stage1_ui
fi
rm -f "$staged" 2>/dev/null
if ! cp "$src" "$staged"; then
  echo "ERROR copy_failed" >> "$status"
  echo "STAGE1_ENTRY copy_failed src=$src" >> "$log"
  /bin/sync 2>/dev/null
  sync 2>/dev/null
  exit 1
fi
chmod 755 "$staged" 2>/dev/null

"$staged" -d 10 -t "$tag" >> "$log" 2>&1
rc=$?
rm -f "$staged" 2>/dev/null

if [ "$rc" -eq 0 ]; then
  echo "DONE" >> "$status"
else
  echo "ERROR exit=$rc" >> "$status"
fi
/bin/sync 2>/dev/null
sync 2>/dev/null
exit "$rc"
