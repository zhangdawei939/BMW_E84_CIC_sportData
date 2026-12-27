#!/bin/ksh
set -eu

probe=--check-ready
if [ "$#" -ge 1 ] && [ "$#" -le 2 ] && [ "$1" = --sport-data ]; then
  probe=--check-vehicle-ready
  shift
  if [ "$#" -eq 1 ]; then
    case "$1" in ''|*[!0-9]*) exit 2 ;; esac
    set -- --hmi-pid "$1"
  fi
elif [ "$#" -ne 0 ]; then
  echo '[PRD] Usage: watchdog_boot_dual.sh [--sport-data [HMI_PID]]' >&2
  exit 2
fi

hdd=/mnt/hbdebug/e84_dash_prd
shm=/dev/shmem/e84_telemetry_v2
ctrl=/dev/shmem/e84_telemetry_ctrl_v2
daemon="$hdd/e84_telemetry_d"
ui="$hdd/e84_dash_ui"

if [ -e "$hdd/disabled.flag" ] || [ ! -f "$hdd/.prd-install" ]; then
  echo '[PRD] Installation disabled or incomplete.' >&2
  exit 2
fi
for bin in "$daemon" "$ui"; do
  if [ ! -f "$bin" ] || [ -L "$bin" ] || [ ! -x "$bin" ]; then
    echo "[PRD] Missing regular executable: $bin" >&2
    exit 127
  fi
done
if [ -e /dev/name/local/e84-dash-ui ]; then
  echo '[PRD] Dashboard already running.' >&2
  exit 1
fi

if [ "$#" -gt 0 ] && ! "$daemon" --check-hmi-cache >/dev/null; then
  "$daemon" "$@" --config "$hdd/dash.conf" --disabled-flag "$hdd/disabled.flag" &
fi

if ! "$daemon" "$probe" --shm-path "$shm" --ctrl-path "$ctrl" >/dev/null; then
  if [ "$probe" = --check-vehicle-ready ]; then
    echo '[PRD] Sport Data: live telemetry unavailable; OEM HMI stays in control.' >&2
    exit 1
  fi
  "$daemon" --shm-path "$shm" --ctrl-path "$ctrl" --config "$hdd/dash.conf" \
    --pid-file /dev/shmem/e84_telemetry_d_v2.pid --disabled-flag "$hdd/disabled.flag" &
  ready=0
  for attempt in 1 2 3 4 5; do
    if "$daemon" "$probe" --shm-path "$shm" --ctrl-path "$ctrl" >/dev/null; then
      ready=1
      break
    fi
    sleep 1
  done
  if [ "$ready" -ne 1 ]; then
    echo '[PRD] No matching backend became ready; leaving OEM HMI in control.' >&2
    exit 1
  fi
fi

exec "$ui" --shm-path "$shm" --ctrl-path "$ctrl" --config "$hdd/dash.conf" \
  --themes-dir "$hdd/themes" --user-conf "$hdd/dash_user.conf" --diag-out "$hdd/diag.txt" \
  --input-file "$hdd/input" --ioc-input /dev/ipc/ioc/ch4 --disabled-flag "$hdd/disabled.flag"
