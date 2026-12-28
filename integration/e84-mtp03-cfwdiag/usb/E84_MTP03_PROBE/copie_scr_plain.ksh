#!/bin/ksh
# E84 X1 (N20 / MEVD17.2.4 / B1203 Build 72) read-only mtp03 + CFW logs probe.
# ZERO flash writes. ZERO /mnt/hbdebug writes. ZERO /mnt/HBpersistence writes. ZERO reboot.
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/bin:/mnt/EFS_RO/usr/bin:/mnt/EFS_RO/sbin:/mnt/EFS_RO/usr/sbin:/proc/boot
export PATH
umask 022

# Step-by-step mkdir (this CIC's mkdir -p does not create intermediate dirs reliably).
mkd() {
  _d="$1"
  [ -d "$_d" ] && return 0
  case "$_d" in
    /*) _cur="" ;;
    *) _cur="." ;;
  esac
  _rest="$_d"
  _ifs="$IFS"
  IFS="/"
  for _part in $_rest; do
    [ -z "$_part" ] && continue
    _cur="$_cur/$_part"
    if [ ! -d "$_cur" ]; then
      mkdir "$_cur" || { IFS="$_ifs"; return 1; }
    fi
  done
  IFS="$_ifs"
  return 0
}

USB=""
for d in /fs/usb0 /fs/usb1 /fs/usb2; do
  if [ -d "$d/E84_MTP03_PROBE" ]; then
    USB="$d"
    break
  fi
done
if [ -z "$USB" ]; then
  for d in /fs/usb0 /fs/usb1 /fs/usb2; do
    if [ -d "$d" ]; then
      USB="$d"
      break
    fi
  done
fi
[ -n "$USB" ] || exit 1

OUT="$USB/E84_MTP03_PROBE"
DONE="$OUT/DONE"
[ -f "$DONE" ] && exit 0

mkd "$OUT" || exit 1
LOG="$OUT/sysinfo.log"

{
  echo "=== E84 READ-ONLY MTP03 + CFW LOGS PROBE ==="
  date 2>&1
  uname -a 2>&1
  echo "=== /etc/L6Version.txt ==="
  cat /etc/L6Version.txt 2>&1
  echo "=== /mnt/hbdata/.version ==="
  cat /mnt/hbdata/.version 2>&1
  echo "=== /dev/name/local ==="
  ls -la /dev/name/local 2>&1
  echo "=== netstat -f inet ==="
  netstat -f inet 2>&1
  echo "=== /mnt/hbdebug/cicfw ==="
  ls -la /mnt/hbdebug/cicfw 2>&1
  echo "=== /mnt/hbdebug/cicfw/logs ==="
  ls -la /mnt/hbdebug/cicfw/logs 2>&1
  echo "=== /mnt/hbdebug/cicfw/logs/e84f1 ==="
  ls -la /mnt/hbdebug/cicfw/logs/e84f1 2>&1
  echo "=== /mnt/hbdebug/cicfw/logs/n57-monitor ==="
  ls -la /mnt/hbdebug/cicfw/logs/n57-monitor 2>&1
} > "$LOG" 2>&1

pidin > "$OUT/pidin.log" 2>&1
/bin/sync 2>/dev/null
sync 2>/dev/null

# 1) Export CFW runtime logs (read-only copy from HDD -> USB)
CFW_DST="$OUT/CFWLOGS"
mkd "$CFW_DST"
for f in pkg.status routes.ini autostart.fail; do
  if [ -f "/mnt/hbdebug/cicfw/$f" ]; then
    cp "/mnt/hbdebug/cicfw/$f" "$CFW_DST/$f" 2>>"$LOG"
  fi
done
if [ -d /mnt/hbdebug/cicfw/logs ]; then
  for item in /mnt/hbdebug/cicfw/logs/*; do
    [ -e "$item" ] || continue
    base=`echo "$item" | sed 's|.*/||'`
    if [ -d "$item" ]; then
      mkd "$CFW_DST/$base"
      for sub in "$item"/*; do
        [ -f "$sub" ] || continue
        sbase=`echo "$sub" | sed 's|.*/||'`
        cp "$sub" "$CFW_DST/$base/$sbase" 2>>"$LOG"
      done
    elif [ -f "$item" ]; then
      cp "$item" "$CFW_DST/$base" 2>>"$LOG"
    fi
  done
fi
if [ -d /mnt/hbdebug/cicfw/entries ]; then
  mkd "$CFW_DST/entries"
  for item in /mnt/hbdebug/cicfw/entries/*; do
    [ -f "$item" ] || continue
    base=`echo "$item" | sed 's|.*/||'`
    cp "$item" "$CFW_DST/entries/$base" 2>>"$LOG"
  done
fi

/bin/sync 2>/dev/null
sync 2>/dev/null

# 2) Run strictly read-only native mtp03 probe (from RAM /tmp, cleaned up on exit)
RESULT="$OUT/probe_runner.log"
{
  echo "=== PROBE RUNNER START ==="
  date 2>&1
} > "$RESULT" 2>&1

if [ ! -f "$OUT/moip_probe" ]; then
  echo "NO_MOIP_PROBE_BIN" >> "$RESULT"
else
  cp "$OUT/moip_probe" /tmp/moip_probe 2>>"$RESULT"
  chmod 755 /tmp/moip_probe 2>>"$RESULT"

  if [ -e /dev/name/local/mtp03-out ]; then
    echo "MTP03_OUT_EXISTS=1" >> "$RESULT"
  else
    echo "MTP03_OUT_EXISTS=0" >> "$RESULT"
  fi
  if [ -e /dev/name/local/mtp03-in ]; then
    echo "MTP03_IN_EXISTS=1" >> "$RESULT"
  else
    echo "MTP03_IN_EXISTS=0" >> "$RESULT"
  fi

  # Always attempt native mtp03 (name_open returns -1 cleanly if absent)
  /tmp/moip_probe --qnx-chan --settle 2000 --log "$OUT/mtp03_ident.log" --scan-e92 >> "$RESULT" 2>&1
  IDENT_RC=$?
  echo "IDENT_RC=$IDENT_RC" >> "$RESULT"

  # Pick working tester from mtp03_ident.log (fallback F7/FA/F4)
  TESTER=""
  if [ -f "$OUT/mtp03_ident.log" ]; then
    while read LINE; do
      case "$LINE" in
        MOIP_OPEN*" rc=0 "*)
          T=`echo "$LINE" | sed -n 's/.*tester=\([0-9A-Fa-f][0-9A-Fa-f]\) .*/\1/p'`
          if [ -n "$T" ]; then
            TESTER="$T"
            break
          fi
          ;;
      esac
    done < "$OUT/mtp03_ident.log"
  fi
  if [ -n "$TESTER" ]; then
    echo "USING_TESTER=$TESTER" >> "$RESULT"

    # 2b) Targeted read-only N20 (MEVD17.2.4) + KOMBI + CIC live reads
    echo "=== DME 0x12 (MEVD17.2.4) ===" >> "$OUT/mtp03_n20.log"
    /tmp/moip_probe --qnx-chan -t "$TESTER" --settle 1500 --log "$OUT/mtp03_dme_1.log" \
      12 1A80 22F150 224000 225805 225822 224408 224402 224807 225819 22580C 224300 22F405 22F45C 22F40C 22F442 >> "$RESULT" 2>&1
    echo "DME1_RC=$?" >> "$RESULT"
    [ -f "$OUT/mtp03_dme_1.log" ] && cat "$OUT/mtp03_dme_1.log" >> "$OUT/mtp03_n20.log"

    sleep 1
    echo "=== DME 0x12 (2nd live sample) ===" >> "$OUT/mtp03_n20.log"
    /tmp/moip_probe --qnx-chan -t "$TESTER" --settle 1000 --log "$OUT/mtp03_dme_2.log" \
      12 224000 225805 225822 224408 22F40C 22F405 >> "$RESULT" 2>&1
    echo "DME2_RC=$?" >> "$RESULT"
    [ -f "$OUT/mtp03_dme_2.log" ] && cat "$OUT/mtp03_dme_2.log" >> "$OUT/mtp03_n20.log"

    echo "=== KOMBI 0x60 ===" >> "$OUT/mtp03_n20.log"
    /tmp/moip_probe --qnx-chan -t "$TESTER" --settle 1000 --log "$OUT/mtp03_kombi.log" \
      60 1A80 2121 210A 22D10D 222010 >> "$RESULT" 2>&1
    echo "KOMBI_RC=$?" >> "$RESULT"
    [ -f "$OUT/mtp03_kombi.log" ] && cat "$OUT/mtp03_kombi.log" >> "$OUT/mtp03_n20.log"

    echo "=== CIC 0x63 ===" >> "$OUT/mtp03_n20.log"
    /tmp/moip_probe --qnx-chan -t "$TESTER" --settle 1000 --log "$OUT/mtp03_cic.log" \
      63 22170C >> "$RESULT" 2>&1
    echo "CIC_RC=$?" >> "$RESULT"
    [ -f "$OUT/mtp03_cic.log" ] && cat "$OUT/mtp03_cic.log" >> "$OUT/mtp03_n20.log"
  else
    echo "USING_TESTER=NONE (mtp03_ident did not return rc=0)" >> "$RESULT"
  fi

  # 2c) Also check TCP 127.0.0.1:10200 (only if listening)
  if netstat -f inet 2>/dev/null | grep '\.10200 ' >/dev/null 2>&1; then
    echo "TCP_10200_LISTENING=1" >> "$RESULT"
    /tmp/moip_probe -p 10200 --settle 1500 --log "$OUT/tcp10200_ident.log" --scan-e92 >> "$RESULT" 2>&1
    echo "TCP10200_RC=$?" >> "$RESULT"
  else
    echo "TCP_10200_LISTENING=0" >> "$RESULT"
  fi

  rm -f /tmp/moip_probe 2>/dev/null
fi

{
  echo "=== PROBE RUNNER END ==="
  date 2>&1
} >> "$RESULT" 2>&1

echo "OK" > "$DONE"
/bin/sync 2>/dev/null
sync 2>/dev/null
exit 0
