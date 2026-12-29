# BMW E84 CIC 运动仪表 U 盘部署包（PRD · 解压即用）

本目录 **`deploy/usb_pack/`** 为实车已验证路线的 **FAT32 U 盘根目录镜像**：将本目录下所有文件直接拷贝到 **FAT32 U 盘根目录**，插上手套箱 USB 即可使用，无需修改任何文件或重新编译。

> **空白车机前置条件**：当前 `copie_scr.sh`（`3,500 B`）仅执行 HDD 上的 `cfwdiagd_mtp03` 替换（零 NOR 写入），**不会**在空白车机上自动安装 CFW 0.12.0。空白车机请先刷 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` 并装好官方 **CFW 0.12.0** 底座。

## 1. 目录清单
- `copie_scr.sh`：U 盘插盘自动执行入口（加密纯 `ksh` 修复版，对应 `E84_MTP03_CFWDIAG/copie_scr_plain.ksh`），自动将 `/mnt/hbdebug/cicfw/cfwdiagd` 替换为原生 `mtp03` 版本（零 NOR 写入）。
- `E84_MTP03_CFWDIAG/`：`cfwdiagd_mtp03`（`27,888 B`）与明文脚本（刻意**不含** `DONE`，确保新车/首次插盘会自动执行安装）。
- `CFW/`、`E84ROLLBACK/`、`README.md`、`LEEME.TXT`、`receipt.json`：CFW 0.12.0 底座与回滚备份组件。
- `plugins/e84-sport/`：`E84 Sport v2.0.0`（9 套懒加载主题 + 10-query 快轮询 + 20 ms 平滑，`menu=VehicleInformation`）。
- `SHA256SUMS`：本部署包全部文件校验清单。

## 2. 上车 3 步使用
1. 将本目录内全部内容拷贝至 **FAT32 U 盘根目录**（可在 PC 上先运行 `sha256sum -c SHA256SUMS` 校验）。
2. 启动车机并插入手套箱 USB，等待约 **10–15 秒**，让 `copie_scr.sh` 自动完成 `cfwdiagd_mtp03` 替换（完成后 U 盘会生成 `E84_MTP03_CFWDIAG/DONE`，内容为 `OK`）。
3. 进入 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装插件（零 NOR 写入），回主菜单 **`车辆信息 → E84 Sport`** 打开。

## 3. 回滚与卸载
- 卸载插件：`设置 → CFW → Install and manage apps → E84 Sport → Remove`。
- 恢复原版 `cfwdiagd`：在 U 盘 `E84_MTP03_CFWDIAG/` 下创建空文件 `rollback` 后重新插盘，脚本会还原 `cfwdiagd.orig` 并重启 `cfwdiagd`。
