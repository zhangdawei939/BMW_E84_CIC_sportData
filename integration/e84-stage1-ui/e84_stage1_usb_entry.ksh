#!/bin/ksh
# E84 Stage 1 UI unattended USB launcher (E84-STAGE1-UI).
# The CIC USB update mechanism decodes copie_scr.sh, stores it on internal
# flash and runs it. This entry only forwards to the marked stick's stage1 UI.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/mnt/EFS_RO/opt/bin:/proc/boot
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/usr/Hmi/otf
export PATH LD_LIBRARY_PATH

usb=""
for attempt in 1 2 3; do
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    if [ -f "$d/E84-STAGE1-UI.TAG" ] && [ -f "$d/e84-stage1-ui/e84_stage1_entry.ksh" ]; then
      usb="$d"
      break
    fi
  done
  [ -n "$usb" ] && break
  [ "$attempt" -eq 3 ] || sleep 1 2>/dev/null
done
[ -n "$usb" ] || exit 0

/bin/ksh "$usb/e84-stage1-ui/e84_stage1_entry.ksh"
exit $?
