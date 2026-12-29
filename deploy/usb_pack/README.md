# E84 CIC · Step 0 + Step 1 实车冒烟 U 盘（历史说明）

> **注意（2026-12-29 基线更新）**：当前目录根目录 `copie_scr.sh`（`3,500 B`）**已替换为纯 HDD `cfwdiagd_mtp03` 交换脚本**（零 NOR 写入，不会安装 CFW 0.12.0 底座）。请优先参考 [USB_DEPLOY_MANUAL.md](USB_DEPLOY_MANUAL.md) 与仓库根目录 `README.md`。以下为最初刷装 CFW 0.12.0 底座时的历史记录，仅供回滚与排查对照。

## 当前状态（历史）：已装填（会写 flash、会重启），带回滚护栏

根目录 `copie_scr.sh` 是**打过补丁的官方 0.12.0 安装器**，官方原版备份在 `E84ROLLBACK/copie_scr.official.bin`。补丁只做四件事：

1. 任何写入前，先把 flash 的 `Plugins/CFW`、`Plugins/R00..R15` 和 HDD 的 `/mnt/hbdebug/cicfw` 快照到 `/mnt/hbdebug/cicfw_rollback/<N>/`，并把 `rollback.sh` 与 `cfwtool` 一并放进去；快照失败 → **什么都不写**，直接退出。
2. flash 写入失败（上游此时会留下「新 .so + 旧 manifest」混合态）→ 从快照还原后退出，**不重启**。
3. 菜单槽位同步失败 → 同样还原后退出。
4. 全部写完后逐文件复核；不通过 → 还原并**拒绝重启**；通过才重启。

补丁全文 `E84ROLLBACK/patched.diff`，生成脚本 `E84ROLLBACK/make_patch.py`，沙箱测试 `E84ROLLBACK/test_guard.sh`（28 项断言全部通过；仅验证护栏逻辑，路径重定向到 `/tmp`，**不等于实车验证**）。

> 首次实车插入（2026-12-27）：护栏在快照阶段中止（`E84_SNAP_MKDIR_FAIL` → `E84_ABORT_NO_WRITE`），**未写入任何内容**，车机保持原状。原因：这台 CIC 的 `mkdir -p` 不会补中间目录（上游自己就是把每一级当独立操作数传），已改为逐级 `mkdir` 并保留 stderr。

- 恢复惰性（只导日志、不写 flash）：`touch CFW/logs_only`
- 换回官方安装器：`cp E84ROLLBACK/copie_scr.official.bin copie_scr.sh`
- 回到已验收的 Sprint 1 状态：从 `/home/zdw/Backups/BMW_USB-before-cfw.ZT7iD4` 恢复根目录的 `copie_scr.sh`、`e84-stage1-ui/`、`E84-STAGE1-UI.TAG`
- 整盘回退到本次改动之前：同上备份目录（217M，358 文件）

本 U 盘根目录已按 `E84_STEP0_STEP1/STEP0_STEP1_GUIDE.md` 准备好。  
**前置条件**：先用 BimmerCode / NCS Expert 将 `HU_CIC -> 3000 HMI -> REMOTE_HMI` 改为 `aktiv` 并保存，等 CIC 重启完成。

## 本 U 盘内容

| 路径 | 说明 |
| --- | --- |
| `copie_scr.sh` | **打过补丁的**官方 0.12.0 安装器（编码），官方原版在 `E84ROLLBACK/` |
| `CFW/` | 官方 payload 原样解压，另加 `CFW/e84_rollback.sh`（护栏要求的独立回滚脚本） |
| `LEEME.TXT`、`receipt.json` | 官方包原样文件 |
| `E84ROLLBACK/` | 官方 `copie_scr.official.bin`、`patched.diff`、`make_patch.py`、`test_guard.sh` |
| `plugins/n57-monitor/` | 官方 Live Monitor 0.9.1（`menu=VehicleInformation`，`min_framework=7`） |
| `plugins/e84f1/` | Step 1 自研隔离插件 MVP（`type=app`，`min_framework=5`，`menu=Multimedia`） |
| `E84_STEP0_STEP1/` | 原包参考文件：指南、`MEVD1724.profile`、`src/app.c`、`build_e84f1.py` |
| `CICDUMP/`、`E84_IOC_CAPTURE*/`、`ioc-capture/`、`E84_STAGE1_OUT/` | 之前实车采集与 Stage 1 结果，未改动 |

旧 Stage 1 / IOC 包根目录入口文件（旧 `copie_scr.sh`、`e84-stage1-ui/`、旧 TAG、`README.md`、`SHA256SUMS` 等）已从 U 盘根目录移除，完整备份在：  
`/home/zdw/Backups/BMW_USB-before-cfw.ZT7iD4`

## 上车操作

1. 保持 CIC 已开机（不要在关机时插盘），插入手套箱 USB 口，等屏幕进度条走完。**不要在安装过程中拔盘或断电**。安装报告写在 U 盘根目录 `CFWINSTALL.TXT`，重点看四行：`E84_PREFLIGHT`、`E84_SNAPSHOT_OK /mnt/hbdebug/cicfw_rollback/<N>`、`E84_VERIFY_OK`、`E84_ARMED`。有变更且复核通过时 CIC 会自动重启。
2. **Step 0 验收**：打开 `Vehicle information > BMW CIC Live Monitor`，确认宽屏显示、R 挡 PDC/倒车影像让出与恢复，以及实时 RPM / 冷却液温度 / 进气温度 / 扭矩。
3. **Step 1 验收**：打开 `Multimedia > E84 F1 MVP`（RPM 仪表 + 5 张卡 + 3 个 iDrive 菜单项；`Read Once` 手动查询，`Status: Raw Hex` 查看原始报文）。
4. **导出日志**：新建空文件 `CFW/logs_only`，插盘即可把 `framework.log` 与 `e84f1/plugin.log`、`n57-monitor/plugin.log` 导出到 U 盘 `CFWLOGS/`（不会重装、不重启）。Live Monitor 的 CSV 日志在其 Settings 中开启并选 **Export logs to USB**，导出到 `CFW_DATA/n57-monitor/`。

## 失败时怎么办

| 现象 | 判据 | 处理 |
| --- | --- | --- |
| 屏幕 `ERR ERROR 84` | 快照失败，**未写入** | 拔盘看 `CFWINSTALL.TXT` 的 `E84_SNAP_*` 行，修好再插 |
| 日志有 `E84_RESTORE_BEGIN` / `E84_RESTORE_DONE` | 写入或复核失败，**已自动还原** | 车机保持原状且未重启；看日志定位失败项 |
| 重启后 HmiMain 正常但插件异常 | 菜单缺失 / app 崩溃 | 用下面的 U 盘回滚 |
| 重启后 HmiMain 起不来 | 黑屏但系统不重启（HmiMain 无重启策略） | 用下面的 shell 回滚；通道不通则 ISTA |

**U 盘回滚**（HmiMain 还活着时最省事）：`touch CFW/uninstall CFW/uninstall_apps`，插盘即可卸载 flash 插件、菜单槽位和 `/mnt/hbdebug/cicfw` 并重启。护栏会先做快照再卸载。

**shell 回滚**（不需要 U 盘，HmiMain 死掉时用）：

```
sh /mnt/hbdebug/cicfw_rollback/<N>/rollback.sh
```

`<N>` 见 `CFWINSTALL.TXT` 的 `E84_SNAPSHOT_OK` 一行。脚本还原 flash 插件目录、`R00..R15` 和 `/mnt/hbdebug/cicfw` 后重启 CIC；想先不重启，就在快照目录里 `touch noreboot`。

## 关于版本和 profile 的两点说明

- **为什么用 CFW 0.12.0（上游标记为 Test version）**：`type=app` 隔离插件从 CFW 0.10.0（framework ABI 5）才引入；`plugins/e84f1/app.so` 预编译时锁定的 LVGL 合约与 0.12.0 一致，已核对 `cicfw-app` 导出其所需的全部符号。当前稳定版 0.9.5 不包含该能力。
- **`MEVD1724.profile` 不需要手动覆盖**：本包 `E84_STEP0_STEP1/MEVD1724.profile` 与 Live Monitor 0.9.1 内置的 `MEVD1724` profile 及 `plugins/n57-monitor/MEVD1724.profile` **逐字节一致**。Live Monitor 对 N20 DME 自动走 `22 F150` 识别，识别索引为 `F1810` 后使用内置 profile。`plugins/n57-monitor/dde.profile` 是官方自带的 N57 配置，**不要**用 `MEVD1724.profile` 直接覆盖：0.9.1 的外部 `dde.profile` 解析要求带 `identity` 行，覆盖后会解析失败。若实车 `CFWLOGS/n57-monitor/plugin.log` 里的 `ECU index=` 不是 `F1810`（或 DME 无应答），把该日志发回再据此生成带正确 identity 的 profile。

## 校验

- 官方包 SHA-256：`13c2067853910dbab091d37a4f4ec5d252f64bf8cf839dbdd6d0a33d58f4dff4`（与 GitHub Release 一致）。
- `plugins/e84f1/app.so` SHA-256：`83b43d2a170f0ae89a11e967c49c7aa7907cff347a48e54f007d9c1d1c268633`
- 补丁版 `copie_scr.sh` SHA-256：`d3155856be56e05a6957fa3b9e4d51e4828d7e0fc013fbbd89bf2c3c205e1805`
- 官方原版 `E84ROLLBACK/copie_scr.official.bin` SHA-256：`65ac72bcee219b7214d19512d03519da08aa7c8ab1cb1a9ed550ba9d336b02db`
- `CFW/e84_rollback.sh` SHA-256：`f0a26fe516ad9a0e80920f76ce3008f8caea91097a204176b0ab078d63661770`

编码可复现：`tools/encdec_sh.py` 解码再编码与原文件逐字节一致（已验证），所以 `patched.diff` 就是相对官方脚本的完整改动。
