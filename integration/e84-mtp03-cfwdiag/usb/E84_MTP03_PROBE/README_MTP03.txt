# E84 X1 (N20 / MEVD17.2.4) 只读 mtp03 通道实车探针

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
