# BMW E84 CIC 运动仪表 U 盘部署与回滚手册

本目录 **`deploy/usb_pack/`** 为 **FAT32 U 盘根目录镜像**：将目录内全部文件直接拷贝到 **FAT32 U 盘根目录**，插上手套箱 USB 即可执行，无需修改文件或重新编译。

> **空白车机前置框架（必读）**：根目录 `copie_scr.sh`（`3,500 B`）仅执行 HDD 上的 `cfwdiagd_mtp03` 部署（零 NOR 写入），不会在空白车机上安装 CFW 0.12.0。空白车机须按顺序先完成：
> 1. 设码：`HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv`；
> 2. 下载并安装官方 **CFW 0.12.0**（`CFW-0.12.0-usb.zip`）：
>    - 上游仓库：[`https://github.com/josemalm32/cic-plugin-framework`](https://github.com/josemalm32/cic-plugin-framework)
>    - 指定版本：[`https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0`](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)
>    - 将 `CFW-0.12.0-usb.zip` 解压到 FAT32 U 盘根目录，插手套箱 USB 等自动重启，确认 **`设置` 最底部出现 `CFW`**。

## 1. 目录清单

- `copie_scr.sh`：插盘自动执行入口（编码纯 `ksh` 脚本，对应 `E84_MTP03_CFWDIAG/copie_scr_plain.ksh`），将 `/mnt/hbdebug/cicfw/cfwdiagd` 安装为原生 `mtp03` 版本 `cfwdiagd_mtp03`（首次自动备份 `cfwdiagd.orig`，零 NOR 写入）。
- `E84_MTP03_CFWDIAG/`：`cfwdiagd_mtp03`（`27,888 B`，SHA-256 `bc93b7ff...`）与明文脚本（不含 `DONE`，确保首次插盘自动执行）。
- `plugins/e84-sport/`：`E84 Sport v3.5.0` 预编译 SH-4 插件（`app.so` `320,668 B`，SHA-256 `27da3a72...`，`plugin.ini` `version=3.5.0`，6 套精简 C99 主题取消方向盘/刹车/踏板，接入 Build 72 被动 `0x228` `P/R/N/1–8` 挡位、`0x500` `0.6 G` 惯性球与 NDR 轮脉冲车速辅助；移除 `Q_PEDAL`/`Q_DSC`，被动生效时每轮仅查 RPM/扭矩与 Boost，`7.87–8.33 Hz` 稳态；`fpchg == 0`，零 `DT_NEEDED`，`menu=VehicleInformation`，`min_framework=7`）。
- `CFW/`、`E84ROLLBACK/`、`LEEME.TXT`、`receipt.json`、`README.md`：CFW 0.12.0 运行包、回滚组件与说明文件。
- `SHA256SUMS`：本目录 30 个文件的 SHA-256 校验清单。

## 2. 上车部署（3 步）

1. 在电脑端校验并拷入 U 盘：
   ```bash
   sha256sum -c SHA256SUMS
   ```
   将本目录内全部内容拷贝至 **FAT32 U 盘根目录**。
2. 启动车机后插入手套箱 USB，等待约 **10–15 秒**，`copie_scr.sh` 自动完成 `cfwdiagd_mtp03` 部署并写入 `E84_MTP03_CFWDIAG/DONE`（内容为 `OK`）。
3. 进入 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装插件（零 NOR 写入），回主菜单 **`车辆信息 → E84 Sport`** 打开（默认直进 `#10 GT-R v2 扁平版`，iDrive 旋钮切换 6 套主题，存档键 `theme_v33`）。

## 3. 回滚与卸载

- **卸载插件**：`设置 → CFW → Install and manage apps → E84 Sport → Remove`。
- **恢复原版 `cfwdiagd`**：在 U 盘 `E84_MTP03_CFWDIAG/` 下创建空文件 `rollback` 后重新插盘，脚本会还原 `/mnt/hbdebug/cicfw/cfwdiagd.orig` 并重启 `cfwdiagd`。
