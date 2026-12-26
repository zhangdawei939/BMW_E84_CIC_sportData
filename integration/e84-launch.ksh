#!/bin/ksh
set -eu
root=/mnt/logistics/e84-campaign
state="$root/mnt/hbdebug/e84_dash"
nor="$root/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL"
core="$state/e84_f1_core"
if [ -e "$state/disabled.flag" ]; then
    echo 'E84-LAUNCH disabled.flag active'
    exit 2
fi
if [ ! -f "$core" ] || [ -L "$core" ] || [ ! -x "$core" ]; then
    echo 'E84-LAUNCH missing regular executable' >&2
    exit 127
fi
cd /dev/shmem
exec "$core" --state-dir "$state" --nor-dir "$nor" --config "$state/dash.conf" "$@"
