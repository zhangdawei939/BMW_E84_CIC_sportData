#!/bin/ksh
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
