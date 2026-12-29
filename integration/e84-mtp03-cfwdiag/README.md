# E84 CIC Sprint 2.2：原生 `mtp03` 实车验证与 `cfwdiagd_mtp03` U 盘快照

本目录归档当前 `BMW_USB` U 盘上的 Sprint 2.2 文件快照（以及对应源码与构建脚本）。

## 目录说明

- `usb/`：U 盘当前有效内容（已排除 219 MB 原厂 `CICDUMP/`、`System Volume Information/` 及更早 Sprint 1 / IOC 采集目录 `E84_IOC_CAPTURE*`、`E84_STAGE1_OUT/`、`ioc-capture/`）：
  - `CFW/`、`plugins/`、`E84_STEP0_STEP1/`、`E84ROLLBACK/`、`CFWINSTALL.TXT`、`LEEME.TXT`、`README.md`、`receipt.json`：CFW 0.12.0 + `e84f1` + `n57-monitor` 底座与回滚护栏（含 `CFW/logs_only` 与 `CFW/e84_rollback.sh`）。
  - `E84_MTP03_PROBE/`：第 1 轮原生 `mtp03` 只读探针与实车日志（确认 `mtp03-in/out` 存在、`tester=F7 rc=0`、104 项 MOST 注册表、`00/60/12/18` 四路 `1A80 OK`、`TCP 10200` 不存在、`CFWLOGS/`）。
  - `E84_MTP03_PROBE_R2/`：第 2 轮全量仪表字段只读探测与实车日志（N20 / MEVD17.2.4 `224000` 43B 实时数据、水温/油温/转速/进气温度、KOMBI 电压/油量、EGS `0x18` 与 DSC `0x29` 应答）。
  - `E84_MTP03_CFWDIAG/`：HDD-only `cfwdiagd_mtp03` 替换包与首轮失败日志（首轮因 QNX 缺 `wc/tr` 在校验处 fail-closed 退出，原版已备份至 `/mnt/hbdebug/cicfw/cfwdiagd.orig` 且未被覆盖；当前 `copie_scr.sh` 已修复为纯 `ksh` + `ls -l` 校验，待二次上车实测）。
  - `copie_scr.sh`：当前 U 盘根目录编码脚本（对应修复后的 `E84_MTP03_CFWDIAG/copie_scr_plain.ksh`）。
- `src/`：
  - `cfwdiagd_mtp03.c`：基于 `bmw-cic-sport-data` `moip_ro.c` + `plat_qnx_sh4.c` 的原生 `mtp03` 诊断服务替换实现（监听 `127.0.0.1:10210` `CQ/CR/CA`，严格只读 `sdata_diag_allowed()`）。
  - `build_usb.py`、`build_usb_r2.py`、`build_usb_cfwdiag.py`：U 盘装填脚本（包含历史构建路径，仅供参考与复现）。

## 关键实车验证结论

| 指标 | ECU / 命令 | 实测结果 | 延迟 |
| :--- | :--- | :--- | :--- |
| 转速 RPM | `12 224000` (off 13) | 717.5 -> 719.5 rpm | 55–66 ms |
| 水温 CLT | `12 224000` (off 22) | 72.00 -> 72.75 °C (`225805`: 72.75 -> 73.50 °C) | 31–66 ms |
| 油温 OIL | `12 225822` / `224408` | 59 °C / 59.7 -> 59.8 °C (`224402`: 59.25 °C) | 25–36 ms |
| 进气温度 IAT | `12 224000` (off 21) | 27.00 °C | 55–66 ms |
| 电压 VOLT | `60 2121` | 15.03 V (`15030 mV`) | 35 ms |
| 油量 FUEL | `60 210A` (off 8) | 34.11 L | 64 ms |

- DME `0x12` 全部标准 OBD `22 F4xx` 与 `22 F150` 均返回 `NRC 0x12`。
- KOMBI `0x60` 仅 KWP `21xx` 可用（`22D10D` / `222000` / `222010` / `22F40D` 均 `NRC 0x12`）。
- CIC `0x63 22170C` 超时（3002 ms）。
- EGS `0x18` 与 DSC `0x29` 均已连通（26–78 ms），语义偏移待差分标定。
