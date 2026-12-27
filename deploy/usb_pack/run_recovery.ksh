#!/bin/ksh
set -eu

PATH=/bin:/usr/bin:/opt/bin:/sbin:/usr/sbin:/proc/boot
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib
export PATH LD_LIBRARY_PATH

usb=/fs/usb0
[ -f "$usb/E84-RECOVERY.TAG" ] && [ ! -e "$usb/E84-INSTALL.TAG" ] || exit 0
exec "$usb/e84_deploy_lock" "$usb/rollback_clean.sh"
