#!/bin/ksh

set -C

case "$0" in
    */*) capture_dir=${0%/*} ;;
    *) capture_dir=. ;;
esac

capture_log=${1:-e84-ioc-capture.log}
case "$capture_log" in
    *[!a-zA-Z0-9_.-]*|.*|-*)
        echo "Use a simple filename such as e84-ioc-capture-2.log." >&2
        exit 2
        ;;
esac
if [ "$#" -gt 1 ]; then
    echo "Usage: ksh e84_ioc_capture.ksh [log-filename]" >&2
    exit 2
fi

log_path="$capture_dir/$capture_log"
if [ -e "$log_path" ] || [ -L "$log_path" ]; then
    echo "Capture log already exists. Choose a new filename." >&2
    exit 1
fi

echo "Logging to $log_path. Follow the prompts for the next 32 seconds." >&2
exec "$capture_dir/e84_ioc_capture" > "$log_path"
