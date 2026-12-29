#!/usr/bin/env python3
"""Build the E84 rollback-guarded CFW installer from the official decoded script.

Applies four anchored edits to the decoded upstream copie_scr.sh and writes:
  patched.sh        - official script + rollback guard
  e84_rollback.sh   - standalone rollback (usable from a shell, no USB needed)
  patched.diff      - unified diff against the official decoded script
Every anchor must match exactly once, otherwise the build fails.
"""
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE / "decoded.sh"

GUARD = r'''
# ---- E84 回滚护栏（本地补丁，非上游）--------------------------------------
# 任何 flash/HDD 写入前先留可还原快照；写入或复核失败即还原并拒绝重启。
RB=/mnt/hbdebug/cicfw_rollback
E84_SNAP=
e84_abort() { echo "E84_ABORT_NO_WRITE $*"; flush; exit 84; }
# e84_mkdir: 逐级创建。CIC 的 mkdir -p 不可靠（会尝试创建 /fs 并报
# "Function not implemented"），所以不用 -p，也不吞 stderr。
e84_mkdir() {
 [ -d "$1" ] && return 0
 case "$1" in
  /) return 0;;
  */*) ;;
  *) return 1;;
 esac
 e84_mkdir "${1%/*}" || return 1
 mkdir "$1" || [ -d "$1" ]
}
e84_copy_verify() {
 cp "$1" "$2" || return 1
 "$V" verify "$2" "$1" || return 1
 return 0
}
e84_snap_dir() {
 [ -d "$1" ] || return 0
 e84_mkdir "$2" || return 1
 for F in "$1"/*; do
  [ -f "$F" ] || continue
  e84_copy_verify "$F" "$2/${F##*/}" || return 1
 done
 return 0
}
e84_report() {
 echo "== E84 PREFLIGHT =="
 date 2>/dev/null
 echo "-- uname --"; uname -a 2>&1
 echo "-- mount --"; mount 2>&1
 echo "-- df EFS --"; df -k "$EFS" 2>&1
 echo "-- df hbdebug --"; df -k /mnt/hbdebug 2>&1
 echo "-- ls PLUG --"; ls -l "$PLUG" 2>&1
 echo "-- ls TARGET --"; ls -l "$TARGET" 2>&1
 echo "-- ls DIR --"; ls -l "$DIR" 2>&1
 echo "-- ipf.conf --"; cat /etc/ipf.conf 2>&1
 echo "-- inetd.conf --"; cat /etc/inetd.conf 2>&1
 echo "-- passwd --"; cat /etc/passwd 2>&1
 echo "-- videowatchdog --"; cat /etc/videowatchdog-L6.cfg 2>&1
 echo "-- io-net --"; ls -l /dev/io-net 2>&1
 echo "-- ifconfig --"; ifconfig 2>&1
 echo "-- netstat --"; netstat -an 2>&1
 echo "-- pidin io-net --"; pidin -P io-net 2>&1
 echo "== E84 PREFLIGHT END =="
}
e84_snapshot() {
 e84_mkdir "$RB" || { echo E84_SNAP_RB_FAIL; ls -ld "$RB" 2>&1; df -k /mnt/hbdebug 2>&1; return 1; }
 N=1
 while [ -d "$RB/$N" ]; do N=$((N + 1)); done
 S="$RB/$N"
 e84_mkdir "$S/flash" || { echo "E84_SNAP_MKDIR_FAIL $S/flash"; ls -ld "$RB" 2>&1; return 1; }
 e84_mkdir "$S/hdd" || { echo "E84_SNAP_MKDIR_FAIL $S/hdd"; ls -ld "$S" 2>&1; return 1; }
 e84_copy_verify "$PAY/cfwtool" "$S/cfwtool" || { echo E84_SNAP_TOOL_FAIL; return 1; }
 chmod 755 "$S/cfwtool" 2>/dev/null
 [ -f "$PAY/e84_rollback.sh" ] || { echo E84_SNAP_NO_ROLLBACK_SCRIPT; return 1; }
 e84_copy_verify "$PAY/e84_rollback.sh" "$S/rollback.sh" || { echo E84_SNAP_RB_SCRIPT_FAIL; return 1; }
 chmod 755 "$S/rollback.sh" 2>/dev/null
 {
  echo "SNAP $S"
  date 2>/dev/null
  if [ -d "$TARGET" ]; then echo "HAD_TARGET 1"; else echo "HAD_TARGET 0"; fi
  if [ -d "$DIR" ]; then echo "HAD_DIR 1"; else echo "HAD_DIR 0"; fi
  for R in $SLOTS; do
   if [ -d "$PLUG/$R" ]; then echo "HAD_SLOT $R 1"; else echo "HAD_SLOT $R 0"; fi
  done
  echo "-- ls TARGET --"; ls -l "$TARGET" 2>&1
  echo "-- ls DIR --"; ls -l "$DIR" 2>&1
 } > "$S/meta.txt" 2>&1
 e84_snap_dir "$TARGET" "$S/flash/CFW" || { echo E84_SNAP_TARGET_FAIL; return 1; }
 for R in $SLOTS; do
  e84_snap_dir "$PLUG/$R" "$S/flash/$R" || { echo "E84_SNAP_SLOT_FAIL $R"; return 1; }
 done
 if [ -d "$DIR" ]; then
  cp -R "$DIR" "$S/hdd/cicfw" || { echo E84_SNAP_DIR_FAIL; return 1; }
  if [ -f "$DIR/runtime.so" ]; then
   "$V" verify "$S/hdd/cicfw/runtime.so" "$DIR/runtime.so" || { echo E84_SNAP_DIR_VERIFY_FAIL; return 1; }
  fi
 fi
 E84_SNAP=$S
 echo "E84_SNAPSHOT_OK $S"
 return 0
}
e84_restore_dir() {
 if [ -d "$1" ]; then
  e84_mkdir "$2" || { echo "E84_RESTORE_MKDIR_FAIL $2"; return 1; }
  rm -f "$2"/* 2>/dev/null
  for F in "$1"/*; do
   [ -f "$F" ] || continue
   cp "$F" "$2/${F##*/}" && "$V" verify "$2/${F##*/}" "$F" || echo "E84_RESTORE_FILE_FAIL $2/${F##*/}"
  done
  echo "E84_RESTORED $2"
 else
  if [ -d "$2" ]; then
   rm -f "$2"/* 2>/dev/null
   "$V" rmdir "$2" 2>/dev/null && echo "E84_REMOVED $2" || echo "E84_REMOVE_FAIL $2"
  fi
 fi
}
e84_restore() {
 echo "E84_RESTORE_BEGIN ${E84_SNAP:-none}"
 [ -n "$E84_SNAP" ] || { echo E84_RESTORE_NO_SNAPSHOT; return 1; }
 rw || { echo E84_RESTORE_RW_FAIL; return 1; }
 e84_restore_dir "$E84_SNAP/flash/CFW" "$TARGET"
 for R in $SLOTS; do
  e84_restore_dir "$E84_SNAP/flash/$R" "$PLUG/$R"
 done
 ro
 if [ -d "$E84_SNAP/hdd/cicfw" ]; then
  rm -rf "$DIR" 2>/dev/null
  cp -R "$E84_SNAP/hdd/cicfw" "$DIR" && echo "E84_RESTORED $DIR"
 else
  rm -rf "$DIR" 2>/dev/null && echo "E84_REMOVED $DIR"
 fi
 flush
 echo "E84_RESTORE_DONE"
 return 0
}
e84_verify_all() {
 VFAIL=0
 for S in so xml manifest; do
  "$V" verify "$TARGET/CFW.$S" "$(src $S)" || { echo "E84_VERIFY_FAIL CFW.$S"; VFAIL=1; }
 done
 for R in $SLOTS; do
  [ -d "$PLUG/$R" ] || continue
  [ -f "$PLUG/$R/$R.manifest" ] || { echo "E84_VERIFY_FAIL $R.manifest"; VFAIL=1; }
 done
 if [ -f "$DIR/runtime.so" ]; then
  "$V" verify "$DIR/runtime.so" "$PAY/runtime.so" || { echo E84_VERIFY_FAIL_RUNTIME; VFAIL=1; }
 fi
 return "$VFAIL"
}
e84_report
e84_snapshot || e84_abort "snapshot failed"
# ---- E84 回滚护栏结束 ------------------------------------------------------
'''

A1_OLD = '. "$PAY/slots.sh" || exit 81\n'
A1_NEW = A1_OLD + GUARD

A2_OLD = ' if [ "$OK" != 1 ]; then echo "PLUGIN_WRITE_FAILED (ver CFWBACKUP)"; ls -l "$TARGET"; flush; exit 86; fi\n'
A2_NEW = ' if [ "$OK" != 1 ]; then echo "PLUGIN_WRITE_FAILED"; ls -l "$TARGET"; e84_restore; flush; exit 86; fi\n'

A3_OLD = 'sync_slots || { echo SLOT_SYNC_FAILED; exit 88; }\n'
A3_NEW = 'sync_slots || { echo SLOT_SYNC_FAILED; e84_restore; flush; exit 88; }\n'

A4_OLD = '''if [ "$CHANGED" = 1 ]; then
 echo "INSTALLED_REBOOTING"
 prog "100 HECHO - REINICIANDO CIC / DONE - RESTARTING CIC"
 splash_end
 flush
 "$V" sysreboot
else
 echo "UP_TO_DATE_NO_REBOOT"
 prog "100 YA ESTABA ACTUALIZADO / ALREADY UP TO DATE"
fi
'''
A4_NEW = '''if [ "$CHANGED" = 1 ]; then
 if e84_verify_all; then
  echo "E84_VERIFY_OK"
  echo "E84_ARMED ${E84_SNAP:-none}"
  echo "INSTALLED_REBOOTING"
  prog "100 HECHO - REINICIANDO CIC / DONE - RESTARTING CIC"
  splash_end
  flush
  "$V" sysreboot
 else
  echo "E84_VERIFY_FAILED"
  e84_restore
  prog "ERR ROLLBACK - VER / SEE CFWINSTALL.TXT"
  splash_end
  flush
  exit 86
 fi
else
 echo "UP_TO_DATE_NO_REBOOT"
 echo "E84_ARMED ${E84_SNAP:-none}"
 prog "100 YA ESTABA ACTUALIZADO / ALREADY UP TO DATE"
fi
'''

ROLLBACK = r'''#!/bin/ksh
# E84 CFW 回滚脚本（本地补丁配套，非上游）。
# 用法（不需要 U 盘）：
#   sh /mnt/hbdebug/cicfw_rollback/<N>/rollback.sh [快照目录]
# 还原快照里的 flash 插件目录、BMW 菜单项 R00..R15 和 /mnt/hbdebug/cicfw，
# 然后重启 CIC。存在 <快照目录>/noreboot 时不重启。
PATH=/bin:/usr/bin:/sbin:/usr/sbin:/opt/bin:/mnt/EFS_RO/opt/bin:/mnt/EFS_RO/bin:/proc/boot
export PATH
case "$0" in */*) SNAP=${0%/*};; *) SNAP=.;; esac
[ -n "$1" ] && SNAP=$1
EFS=/mnt/EFS_RO
PLUG=$EFS/Hmi/data/ro/Plugins
TARGET=$PLUG/CFW
DIR=/mnt/hbdebug/cicfw
SLOTS="R00 R01 R02 R03 R04 R05 R06 R07 R08 R09 R10 R11 R12 R13 R14 R15"
V=$SNAP/cfwtool
flush() { /bin/sync 2>/dev/null; sync 2>/dev/null; }
rw() { mount -uw "$EFS" || mount -u -w /dev/fs0p3 "$EFS"; }
ro() { flush; mount -ur "$EFS" || mount -u -r /dev/fs0p3 "$EFS"; }
e84_mkdir() {
 [ -d "$1" ] && return 0
 case "$1" in
  /) return 0;;
  */*) ;;
  *) return 1;;
 esac
 e84_mkdir "${1%/*}" || return 1
 mkdir "$1" || [ -d "$1" ]
}
[ -f "$V" ] || { echo "E84_ROLLBACK_NO_TOOL $V"; exit 1; }
chmod 755 "$V" 2>/dev/null
[ -d "$SNAP/flash" ] || { echo "E84_ROLLBACK_NO_SNAPSHOT $SNAP"; exit 1; }
echo "E84_ROLLBACK_BEGIN $SNAP"
cat "$SNAP/meta.txt" 2>&1
restore_dir() {
 if [ -d "$1" ]; then
  e84_mkdir "$2" || { echo "E84_RESTORE_MKDIR_FAIL $2"; return 1; }
  rm -f "$2"/* 2>/dev/null
  for F in "$1"/*; do
   [ -f "$F" ] || continue
   cp "$F" "$2/${F##*/}" && "$V" verify "$2/${F##*/}" "$F" || echo "E84_RESTORE_FILE_FAIL $2/${F##*/}"
  done
  echo "E84_RESTORED $2"
 else
  if [ -d "$2" ]; then
   rm -f "$2"/* 2>/dev/null
   "$V" rmdir "$2" 2>/dev/null && echo "E84_REMOVED $2" || echo "E84_REMOVE_FAIL $2"
  fi
 fi
}
rw || { echo E84_ROLLBACK_RW_FAIL; exit 1; }
restore_dir "$SNAP/flash/CFW" "$TARGET"
for R in $SLOTS; do
 restore_dir "$SNAP/flash/$R" "$PLUG/$R"
done
ro
if [ -d "$SNAP/hdd/cicfw" ]; then
 rm -rf "$DIR" 2>/dev/null
 cp -R "$SNAP/hdd/cicfw" "$DIR" && echo "E84_RESTORED $DIR"
else
 rm -rf "$DIR" 2>/dev/null && echo "E84_REMOVED $DIR"
fi
flush
echo "E84_ROLLBACK_DONE"
if [ -f "$SNAP/noreboot" ]; then
 echo "E84_NO_REBOOT (marker)"
 exit 0
fi
"$V" sysreboot
'''


def apply(text: str, old: str, new: str, label: str) -> str:
    count = text.count(old)
    if count != 1:
        raise SystemExit(f"anchor {label} matched {count} times, expected 1")
    return text.replace(old, new)


def main() -> None:
    text = SRC.read_text(encoding="utf-8")
    patched = text
    patched = apply(patched, A1_OLD, A1_NEW, "A1 guard insert")
    patched = apply(patched, A2_OLD, A2_NEW, "A2 plugin write failure")
    patched = apply(patched, A3_OLD, A3_NEW, "A3 slot sync failure")
    patched = apply(patched, A4_OLD, A4_NEW, "A4 reboot gate")
    (HERE / "patched.sh").write_text(patched, encoding="utf-8")
    (HERE / "e84_rollback.sh").write_text(ROLLBACK, encoding="utf-8")
    print("patched.sh lines:", patched.count("\n"))
    print("official lines:", text.count("\n"))
    print("rollback.sh lines:", ROLLBACK.count("\n"))


if __name__ == "__main__":
    main()
