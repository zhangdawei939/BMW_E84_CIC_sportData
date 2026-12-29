#!/usr/bin/env python3
"""Build read-only E84 mtp03 + CFW logs probe onto /media/zdw/BMW_USB.

Zero flash writes, zero HDD writes, zero HmiMain changes, zero reboot.
Backs up existing /media/zdw/BMW_USB/copie_scr.sh before replacing.
"""
import hashlib
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, "/tmp/sprint2research/sd/tools")
from encdec_sh import transform  # noqa: E402

BACKUP_DIR = pathlib.Path("/home/zdw/Backups/e84-cfw-run2")
USB_ROOT = pathlib.Path("/media/zdw/BMW_USB")
PROBE_BIN = pathlib.Path("/tmp/e84_mtp03_build/moip_probe")
WORK_DIR = pathlib.Path("/tmp/e84_mtp03_build")

SCRIPT_PLAIN = r"""#!/bin/ksh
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
"""

README_TEXT = """# E84 X1 (N20 / MEVD17.2.4) 只读 mtp03 通道实车探针

本次测试 **零写 Flash、零改 HmiMain、零改 /mnt/hbdebug、零重启 CIC**。
仅在内存 `/tmp` 临时运行 `bmw-cic-sport-data` 编译的严格只读 `moip_probe`（仅允许 `1A / 21 / 22` 读取服务），
并顺带只读导出车机上已有的 `CFWLOGS/`。

## 上车操作

1. **着车怠速**，等 CIC 完全启动；先点开一次 `Vehicle information > BMW CIC Live Monitor`（留一条点火运转下的 CFW 报错日志）。
2. 保持着车、CIC 开机，把 U 盘插入**副驾手套箱 USB 口**，等待约 **30–60 秒**（U 盘指示灯停闪即可，**不会重启**）。
3. 拔盘插回电脑，查看 `E84_MTP03_PROBE/`：
   - `DONE`：出现即代表完成
   - `sysinfo.log`：`/dev/name/local`（确认 `mtp03-out` / `mtp03-in`）、`netstat`、`pidin`
   - `mtp03_ident.log`：原生 `mtp03` 握手、完整 MOST 注册表与 `00/60/12/18` 的 `1A80` 身份
   - `mtp03_n20.log`：DME `0x12`（两次 `224000` 实时采样 + 油温/水温/转速候选 DID）、KOMBI `0x60`（电压/油量）、CIC `0x63`（电压）
   - `CFWLOGS/`：现有 CFW / Live Monitor / e84f1 运行日志

## 恢复原 CFW 安装器

原 U 盘根目录的 `copie_scr.sh` 已备份在：
`/home/zdw/Backups/e84-cfw-run2/copie_scr.cfw-patched.sh`
（U 盘上的 `CFW/`、`E84ROLLBACK/`、`plugins/` 均未改动。）
"""


def sha256(path: pathlib.Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main() -> None:
    assert PROBE_BIN.is_file(), f"Missing {PROBE_BIN}"
    assert USB_ROOT.is_dir(), f"USB not mounted at {USB_ROOT}"

    plain_bytes = SCRIPT_PLAIN.replace("\r\n", "\n").encode("ascii")
    assert b"\r" not in plain_bytes
    plain_path = WORK_DIR / "copie_scr_plain.ksh"
    plain_path.write_bytes(plain_bytes)

    # Syntax check with POSIX sh
    subprocess.run(["sh", "-n", str(plain_path)], check=True)
    print("OK: sh -n syntax check passed")

    encoded_bytes = transform(plain_bytes)
    assert transform(encoded_bytes) == plain_bytes, "round-trip failed"
    print(f"OK: encoded round-trip verified ({len(encoded_bytes)} bytes)")

    # Backup existing USB copie_scr.sh
    BACKUP_DIR.mkdir(parents=True, exist_ok=True)
    cur_copie = USB_ROOT / "copie_scr.sh"
    bak_copie = BACKUP_DIR / "copie_scr.cfw-patched.sh"
    if cur_copie.is_file() and not bak_copie.exists():
        shutil.copy2(cur_copie, bak_copie)
        print(f"OK: backed up {cur_copie} -> {bak_copie} ({sha256(bak_copie)})")
    elif bak_copie.exists():
        print(f"OK: backup already exists: {bak_copie} ({sha256(bak_copie)})")

    # Stage E84_MTP03_PROBE/
    out_dir = USB_ROOT / "E84_MTP03_PROBE"
    out_dir.mkdir(parents=True, exist_ok=True)
    # Remove any stale DONE marker from prior run
    done_file = out_dir / "DONE"
    if done_file.exists():
        done_file.unlink()
    shutil.copy2(PROBE_BIN, out_dir / "moip_probe")
    (out_dir / "copie_scr_plain.ksh").write_bytes(plain_bytes)
    (out_dir / "README_MTP03.txt").write_text(README_TEXT, encoding="utf-8")

    # Write encoded copie_scr.sh to USB root
    cur_copie.write_bytes(encoded_bytes)
    # Verify decoded read-back from FAT32 disk
    readback = transform(cur_copie.read_bytes())
    assert readback == plain_bytes, "USB read-back decode mismatch!"

    print(f"USB copie_scr.sh     : {sha256(cur_copie)} ({cur_copie.stat().st_size} B)")
    print(f"USB moip_probe       : {sha256(out_dir / 'moip_probe')} ({(out_dir / 'moip_probe').stat().st_size} B)")
    print("OK: staged E84_MTP03_PROBE successfully")


if __name__ == "__main__":
    main()
