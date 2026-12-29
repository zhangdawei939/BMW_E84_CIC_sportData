#!/bin/ksh
# Explicit entry for a supported QNX launcher or isolated validation environment.
set -u
PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll:/usr/Hmi/otf
export PATH LD_LIBRARY_PATH

case "$0" in
    */*) pkg=${0%/*} ;;
    *) pkg=. ;;
esac
exec "$pkg/e84_probe_run" -p "$pkg" "$@"
