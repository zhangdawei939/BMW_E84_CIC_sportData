#!/bin/ksh
# Entry called by an independently supported launcher; the tag is not a trigger.
set -u
PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/usr/Hmi/otf
export PATH LD_LIBRARY_PATH

usb=/fs/usb0
tag="$usb/E84-FULL-PROBE-V3.TAG"
pkg="$usb/e84-passive-probe"
[ -f "$tag" ] || exit 0
exec "$pkg/e84_probe_run" -f -p "$pkg" -o "$usb/E84_FIELD_PROBE_OUT" -t "$tag"
