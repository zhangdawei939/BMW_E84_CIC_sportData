#!/bin/bash
set -eu
phase=$1
overlay=$2
work=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$work/../../bmw-cic-emulator" && pwd)
"$repo/.venv/bin/python" "$work/build-campaign.py" "$phase" > "$work/$phase-image.log"
cp "$work/guest.ifs" "$work/$phase.ifs"
status=0
E84_PREPARED_IMAGE="$work/$phase.ifs" E84_NV_FILE="$overlay" E84_CAMPAIGN_PHASE="$phase" \
    timeout 52 "$repo/.venv/bin/python" "$work/run-guest.py" > "$work/$phase-host.log" 2>&1 || status=$?
cp "$work/scif1.log" "$work/$phase-guest.log"
cp "$work/qmp-log.jsonl" "$work/$phase-qmp.jsonl"
cp "$work/invocation.json" "$work/$phase-invocation.json"
rg -a 'E84-CAMPAIGN|E84-GUEST|E84-LAUNCH|Watchdog|TRIPPED|not found|Cannot|failed|PASS' "$work/$phase-guest.log" || true
if [ "$status" -ne 0 ]; then tail -20 "$work/$phase-host.log"; exit "$status"; fi
