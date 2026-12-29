#!/bin/dash
# 沙箱验证：只测试我们新增的护栏逻辑（快照 / 还原 / 复核），路径全部重定向到 /tmp。
# 用法：dash /tmp/e84_wrap/test_guard.sh
set -u
WRAP=/tmp/e84_wrap
ROOT=/tmp/e84_test
FAIL=0

pass() { echo "  PASS $1"; }
fail() { echo "  FAIL $1"; FAIL=1; }
check() { if [ "$2" = 0 ]; then pass "$1"; else fail "$1"; fi; }

rm -rf "$ROOT"
mkdir -p "$ROOT/mnt/EFS_RO/Hmi/data/ro/Plugins" "$ROOT/mnt/hbdebug" "$ROOT/usb/CFW" "$ROOT/bin"

# 车端 cfwtool 桩：verify=字节比较，rmdir=删除空目录，sysreboot=只打印
cat > "$ROOT/bin/cfwtool" <<'EOF'
#!/bin/sh
case "$1" in
 verify) shift; cmp -s "$1" "$2" ;;
 rmdir) shift; rmdir "$1" 2>/dev/null ;;
 sysreboot) echo "STUB sysreboot" ;;
 *) exit 2 ;;
esac
EOF
chmod 755 "$ROOT/bin/cfwtool"
cp "$WRAP/e84_rollback.sh" "$ROOT/usb/CFW/e84_rollback.sh"
cp "$ROOT/bin/cfwtool" "$ROOT/usb/CFW/cfwtool"
printf 'payload-so\n' > "$ROOT/usb/CFW/CFW.so"
printf 'payload-xml\n' > "$ROOT/usb/CFW/CFW.xml"
printf 'payload-manifest\n' > "$ROOT/usb/CFW/CFW.manifest"
printf 'payload-runtime\n' > "$ROOT/usb/CFW/runtime.so"

# 抽出补丁里的护栏函数（去掉块尾的两行实际调用，测试里手动调）
awk '/^# ---- E84 回滚护栏（本地补丁/{f=1} f{print} /^# ---- E84 回滚护栏结束/{f=0}' \
  "$WRAP/patched.sh" | grep -v -e '^e84_report$' -e '^e84_snapshot || e84_abort' > "$ROOT/guard.sh"

# shellcheck disable=SC1090
. "$ROOT/guard.sh"

V="$ROOT/bin/cfwtool"
EFS="$ROOT/mnt/EFS_RO"
PLUG="$EFS/Hmi/data/ro/Plugins"
TARGET="$PLUG/CFW"
DIR="$ROOT/mnt/hbdebug/cicfw"
PAY="$ROOT/usb/CFW"
MAN="$ROOT/usb/CFW/CFW.manifest"
RB="$ROOT/mnt/hbdebug/cicfw_rollback"
SLOTS="R00 R01 R02 R03 R04 R05 R06 R07"
flush() { :; }
rw() { return 0; }
ro() { return 0; }
src() { case "$1" in manifest) echo "$MAN";; *) echo "$PAY/CFW.$1";; esac; }
e84_report() { :; }   # 报告只写日志，测试里跳过

echo "== T1 干净车机：快照 → 模拟安装 → 还原 =="
E84_SNAP=
e84_snapshot > "$ROOT/t1.log" 2>&1
check "snapshot 成功" $?
grep -q "HAD_TARGET 0" "$RB/1/meta.txt" 2>/dev/null; check "meta 记录 TARGET 原本不存在" $?
grep -q "HAD_DIR 0" "$RB/1/meta.txt" 2>/dev/null; check "meta 记录 DIR 原本不存在" $?
[ -f "$RB/1/rollback.sh" ] && [ -f "$RB/1/cfwtool" ]; check "回滚脚本与 cfwtool 已预置到 HDD" $?

mkdir -p "$TARGET" "$PLUG/R00" "$DIR"
cp "$PAY/CFW.so" "$TARGET/CFW.so"
cp "$PAY/CFW.xml" "$TARGET/CFW.xml"
cp "$PAY/CFW.manifest" "$TARGET/CFW.manifest"
printf 'slot\n' > "$PLUG/R00/R00.manifest"
cp "$PAY/runtime.so" "$DIR/runtime.so"
E84_SNAP="$RB/1"
e84_restore > "$ROOT/t1r.log" 2>&1
check "restore 返回 0" $?
[ ! -d "$TARGET" ]; check "TARGET 已删除" $?
[ ! -d "$PLUG/R00" ]; check "R00 已删除" $?
[ ! -d "$DIR" ]; check "DIR 已删除" $?

echo "== T2 已有旧状态：快照 → 破坏 → 还原应逐字节一致 =="
mkdir -p "$TARGET" "$PLUG/R03" "$DIR/apps/x"
printf 'old-so\n' > "$TARGET/CFW.so"
printf 'old-xml\n' > "$TARGET/CFW.xml"
printf 'old-manifest\n' > "$TARGET/CFW.manifest"
printf 'old-slot\n' > "$PLUG/R03/R03.manifest"
printf 'old-runtime\n' > "$DIR/runtime.so"
printf '1.0\n' > "$DIR/apps/x/active"
cp -R "$TARGET" "$ROOT/ref_target"
cp -R "$PLUG/R03" "$ROOT/ref_slot"
cp -R "$DIR" "$ROOT/ref_dir"

E84_SNAP=
e84_snapshot > "$ROOT/t2.log" 2>&1
check "snapshot 成功" $?
SNAP2="$E84_SNAP"

printf 'NEW-SO\n' > "$TARGET/CFW.so"
rm -f "$TARGET/CFW.manifest"
mkdir -p "$PLUG/R07"; printf 'new-slot\n' > "$PLUG/R07/R07.manifest"
rm -rf "$DIR"; mkdir -p "$DIR"; printf 'new-runtime\n' > "$DIR/runtime.so"

E84_SNAP="$SNAP2"
e84_restore > "$ROOT/t2r.log" 2>&1
check "restore 返回 0" $?
diff -r "$ROOT/ref_target" "$TARGET" > /dev/null 2>&1; check "flash CFW 目录逐字节还原" $?
diff -r "$ROOT/ref_slot" "$PLUG/R03" > /dev/null 2>&1; check "R03 逐字节还原" $?
[ ! -d "$PLUG/R07" ]; check "新增的 R07 已删除" $?
diff -r "$ROOT/ref_dir" "$DIR" > /dev/null 2>&1; check "HDD cicfw 目录逐字节还原" $?

echo "== T3 快照失败必须中止（不写入）=="
mv "$ROOT/usb/CFW/e84_rollback.sh" "$ROOT/usb/CFW/e84_rollback.sh.bak"
e84_snapshot > "$ROOT/t3.log" 2>&1
[ $? -ne 0 ]; check "缺少回滚脚本时 snapshot 返回非 0" $?
grep -q "E84_SNAP_NO_ROLLBACK_SCRIPT" "$ROOT/t3.log"; check "失败原因写入日志" $?
mv "$ROOT/usb/CFW/e84_rollback.sh.bak" "$ROOT/usb/CFW/e84_rollback.sh"

echo "== T4 复核能发现损坏 =="
mkdir -p "$TARGET"
cp "$PAY/CFW.so" "$TARGET/CFW.so"
cp "$PAY/CFW.xml" "$TARGET/CFW.xml"
cp "$PAY/CFW.manifest" "$TARGET/CFW.manifest"
mkdir -p "$DIR"; cp "$PAY/runtime.so" "$DIR/runtime.so"
e84_verify_all > "$ROOT/t4.log" 2>&1
check "完整状态复核通过" $?
printf 'CORRUPT\n' > "$TARGET/CFW.so"
e84_verify_all > "$ROOT/t4b.log" 2>&1
[ $? -ne 0 ]; check "CFW.so 被改后复核失败" $?
grep -q "E84_VERIFY_FAIL CFW.so" "$ROOT/t4b.log"; check "失败项写入日志" $?

echo "== T5 独立 rollback.sh（路径替换后）=="
sed -e "s#^EFS=/mnt/EFS_RO#EFS=$ROOT/mnt/EFS_RO#" \
    -e "s#^DIR=/mnt/hbdebug/cicfw#DIR=$ROOT/mnt/hbdebug/cicfw#" \
    -e "s#^rw() {.*#rw() { return 0; }#" \
    -e "s#^ro() {.*#ro() { return 0; }#" \
    "$WRAP/e84_rollback.sh" > "$ROOT/rollback_test.sh"
rm -rf "$TARGET" "$PLUG/R03" "$DIR"
mkdir -p "$TARGET" "$PLUG/R05"
printf 'installed-so\n' > "$TARGET/CFW.so"
printf 'installed-xml\n' > "$TARGET/CFW.xml"
printf 'installed-manifest\n' > "$TARGET/CFW.manifest"
printf 'installed-slot\n' > "$PLUG/R05/R05.manifest"
mkdir -p "$DIR"; printf 'installed-runtime\n' > "$DIR/runtime.so"
touch "$SNAP2/noreboot"
dash "$ROOT/rollback_test.sh" "$SNAP2" > "$ROOT/t5.log" 2>&1
check "rollback.sh 返回 0" $?
diff -r "$ROOT/ref_target" "$TARGET" > /dev/null 2>&1; check "rollback.sh 还原 flash CFW 目录" $?
diff -r "$ROOT/ref_slot" "$PLUG/R03" > /dev/null 2>&1; check "rollback.sh 还原 R03" $?
[ ! -d "$PLUG/R05" ]; check "rollback.sh 删除 R05" $?
diff -r "$ROOT/ref_dir" "$DIR" > /dev/null 2>&1; check "rollback.sh 还原 HDD 目录" $?
grep -q "E84_NO_REBOOT" "$ROOT/t5.log"; check "noreboot 标记生效" $?

echo "== T6 车机 mkdir -p 不可用时仍能建目录 =="
if grep -v "^#" "$ROOT/guard.sh" | grep -q "mkdir -p"; then fail "护栏内不应再出现 mkdir -p"; else pass "护栏内不再使用 mkdir -p"; fi
mkdir -p "$ROOT/fakebin"
cat > "$ROOT/fakebin/mkdir" <<'EOF'
#!/bin/sh
for A in "$@"; do
 case "$A" in -*) echo "fake mkdir: option $A not supported" >&2; exit 1;; esac
done
exec /bin/mkdir "$@"
EOF
chmod 755 "$ROOT/fakebin/mkdir"
cat > "$ROOT/t6.sh" <<'EOF'
. "$ROOT/guard.sh"
V="$ROOT/bin/cfwtool"
EFS="$ROOT/mnt/EFS_RO"
PLUG="$EFS/Hmi/data/ro/Plugins"
TARGET="$PLUG/CFW"
DIR="$ROOT/mnt/hbdebug/cicfw"
PAY="$ROOT/usb/CFW"
RB="$ROOT/mnt/hbdebug/rb6"
SLOTS="R00 R01"
flush() { :; }
rw() { return 0; }
ro() { return 0; }
src() { case "$1" in manifest) echo "$PAY/CFW.manifest";; *) echo "$PAY/CFW.$1";; esac; }
E84_SNAP=
e84_snapshot || exit 1
echo "T6_SNAP=$E84_SNAP"
EOF
ROOT="$ROOT" PATH="$ROOT/fakebin:$PATH" dash "$ROOT/t6.sh" > "$ROOT/t6.log" 2>&1
check "mkdir -p 不可用时快照仍成功" $?
[ -d "$ROOT/mnt/hbdebug/rb6/1/flash" ] && [ -d "$ROOT/mnt/hbdebug/rb6/1/hdd" ]; check "两级目录已创建" $?
[ -f "$ROOT/mnt/hbdebug/rb6/1/rollback.sh" ]; check "回滚脚本已预置" $?

echo
if [ "$FAIL" = 0 ]; then echo "ALL GUARD TESTS PASSED"; else echo "SOME GUARD TESTS FAILED"; fi
exit "$FAIL"
