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
- `plugins/e84-sport/`：`E84 Sport v3.3.0` 预编译 SH-4 插件（`app.so` `311,912 B`，SHA-256 `b0da9433...`，6 套 C99 主题，默认顺序 `#10 GT-R v2 扁平版 → #09 McLaren 720S → #06 GT3 Boost → #07 RS Runway HUD → #16 BMW iD8.5 Live → #17 Ferrari 296 Corsa`；纯正压 `0.00–1.50 bar`、`±360°` 方向盘滑条、纯档位 `1..8/R/PN`、原生 `0xFFRRGGBB` 直绘、`15.15 Hz` + `lv_refr_now()`、`600 ms` 超时、`< 5` 次失败跳过 / `>= 5` 次 `1.5s → 3s` 退避与全退避 `200 ms` 休眠保护、`15 ms` 轮询间隙、`fast 8s / temp 15s / oil 20s` 保质期、`CFW:231` 停车保速及 `DME 12:225881 == 0` 直刷 `PN`；`fpchg == 0`，零 `DT_NEEDED`，`menu=VehicleInformation`，`min_framework=7`）。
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
