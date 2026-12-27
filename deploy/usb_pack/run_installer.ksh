#!/bin/ksh
set -eu

PATH=/bin:/usr/bin:/opt/bin:/sbin:/usr/sbin:/proc/boot
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll
export PATH LD_LIBRARY_PATH

usb=/fs/usb0
pkg="$usb/e84_dash"
tag="$usb/E84-INSTALL.TAG"
[ -f "$tag" ] && [ ! -e "$usb/E84-RECOVERY.TAG" ] || exit 0

decision=0
"$pkg/e84_usb_menu" || decision=$?
case "$decision" in
  0) exit 0 ;;
  10) script=install_prd.sh ;;
  11) script=rollback_clean.sh ;;
  *) exit 1 ;;
esac
[ -f "$tag" ] || exit 0
if [ "$decision" -eq 10 ]; then
  E84_INSTALL_MEDIA_TAG="$tag"
  export E84_INSTALL_MEDIA_TAG
  exec "$pkg/e84_deploy_lock" "$pkg/$script" "$pkg"
fi
exec "$pkg/e84_deploy_lock" "$pkg/$script"
