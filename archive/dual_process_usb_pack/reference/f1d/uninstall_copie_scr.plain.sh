#!/bin/ksh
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
