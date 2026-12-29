# `cfwdiagd_mtp03` 原生 QNX 诊断桥与实车回执

本目录包含 E84 Build 72 原生 `mtp03` 只读诊断守护进程源码、U 盘装填脚本与实车验证回执。

## 文件说明

| 路径 | 说明 |
| --- | --- |
| `src/cfwdiagd_mtp03.c` | 原生 `/dev/name/local/mtp03-{in,out}` 只读诊断守护进程（监听 `127.0.0.1:10210` `CQ/CR/CA`，由 `sdata_diag_allowed()` 约束仅允许 `1A/21/22`） |
| `src/build_usb_cfwdiag.py` | 将编译后的 `cfwdiagd_mtp03` 与纯 `ksh` 脚本打包为 `copie_scr.sh` 的脚本 |
| `receipts/DONE` | 实车部署结果标记（`OK`） |
| `receipts/install.log` | 实车 HDD 部署日志（`BACKUP_EXISTS=.../cfwdiagd.orig`、`SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`、`MV_RC=0`、`INSTALLED_OK`） |
| `receipts/e84_matrix_v2.log` | 实车信号采集日志（`1,660` 行） |
| `receipts/e84_matrix_v3.csv` | 实车路试信号 CSV（`671` 条数据行，`0–76.9 km/h`，`677–3866 rpm`，覆盖 G1–G8） |

## 外部构建依赖

- `src/cfwdiagd_mtp03.c` 引用外部头文件 `sdata/moip_ro.h` 与 `sdata/plat.h`（本仓库不含对应 `sdata/` 源码）。
- `src/build_usb_cfwdiag.py` 引用外部 `encdec_sh.py` 与预编译 `cfwdiagd_mtp03` 产物。
- 实车部署包位于 [../../deploy/usb_pack/](../../deploy/usb_pack/)，完整信号表见 [../../docs/E84_SIGNAL_MAPPING.md](../../docs/E84_SIGNAL_MAPPING.md)。
