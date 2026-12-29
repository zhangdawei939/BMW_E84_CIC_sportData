#!/bin/ksh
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
