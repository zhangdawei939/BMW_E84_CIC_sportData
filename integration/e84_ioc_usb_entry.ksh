#!/bin/ksh

PATH=/bin:/usr/bin:/sbin:/usr/sbin:/proc/boot
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib
export PATH LD_LIBRARY_PATH

usb=/fs/usb0
payload="$usb/ioc-capture/e84_ioc_capture"
out="$usb/E84_IOC_CAPTURE_V2"

# The CIC runs this entry from its own script path. Only use the marked stick.
[ -f "$usb/E84-IOC-AUTO-V2.TAG" ] || exit 0
mkdir "$out" || exit 1

status="$out/STATUS.TXT"
echo STARTED > "$status" || exit 1
if [ ! -f "$payload" ]; then
    echo "ERROR: collector missing at $payload" >> "$status"
    sync
    exit 1
fi

"$payload" --unattended > "$out/CAPTURE.LOG" 2>&1
result=$?
if [ "$result" -eq 0 ]; then
    echo DONE >> "$status"
else
    echo "ERROR: collector exit=$result; see CAPTURE.LOG" >> "$status"
fi
sync
exit "$result"
