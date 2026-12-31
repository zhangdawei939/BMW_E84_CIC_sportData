# BMW E84 CIC USB Deployment Pack

**English** | [简体中文](#简体中文)

Ready-to-copy **FAT32 USB root** for BMW E84 X1 N20 (`CIC HIGH Build 72`, QNX 6.3.2 / SH-4) running **CFW 0.12.0** and **`E84 Sport v3.5.0`**.

- **Prerequisite framework (blank head unit):**
  1. Enable `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv`.
  2. Install official **CFW 0.12.0** (`CFW-0.12.0-usb.zip`) from [`josemalm32/cic-plugin-framework`](https://github.com/josemalm32/cic-plugin-framework) ([Release v0.12.0](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)).
  3. `copie_scr.sh` (`3,500 B`) in this pack is an HDD-only `cfwdiagd_mtp03` installer (zero NOR writes) and does not install CFW 0.12.0 on a blank unit.
- **Quick deploy:** Run `sha256sum -c SHA256SUMS`, copy all contents to a FAT32 USB root, plug into the glovebox USB while CIC is running (`10–15 s`, writes `E84_MTP03_CFWDIAG/DONE=OK`), then install **`+ E84 Sport`** (`v3.5.0`, `320,668 B`, 6 refined themes without steering/brake/pedal widgets, passive `0x228` `P/R/N/1–8` gear + `0x500` `0.6 G` ball + NDR wheel speed assist, `Q_PEDAL`/`Q_DSC` removed) in **Settings → CFW → Install and manage apps**.
- **Full steps & rollback:** See [USB_DEPLOY_MANUAL.md](USB_DEPLOY_MANUAL.md).

---

# 简体中文

面向 BMW E84 X1 N20（`CIC HIGH Build 72`，QNX 6.3.2 / SH-4，**CFW 0.12.0**）的即拷即用 **FAT32 U 盘根目录** 部署包（含 **`E84 Sport v3.5.0`**）。

- **前置框架（空白车机必装）：**
  1. 刷入 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv`。
  2. 先安装官方 **CFW 0.12.0**（`CFW-0.12.0-usb.zip`）：仓库地址 [`https://github.com/josemalm32/cic-plugin-framework`](https://github.com/josemalm32/cic-plugin-framework)（下载页面：[v0.12.0 Release](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)）。
  3. 本包根目录 `copie_scr.sh`（`3,500 B`）仅执行纯 HDD `cfwdiagd_mtp03` 部署（零 NOR 写入），不在空白车机上安装 CFW 0.12.0。
- **快速部署：** 执行 `sha256sum -c SHA256SUMS` 校验后，将本目录全部内容拷入 FAT32 U 盘根目录；车机开机后插手套箱 USB（等待 `10–15 s`，生成 `E84_MTP03_CFWDIAG/DONE=OK`），再进 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装（`v3.5.0`，`320,668 B`，6 套精简主题取消方向盘/刹车/踏板，接入被动 `0x228` `P/R/N/1–8` 挡位、`0x500` `0.6 G` 球与轮脉冲车速辅助，移除 `Q_PEDAL`/`Q_DSC`）。
- **完整步骤与回滚：** 见 [USB_DEPLOY_MANUAL.md](USB_DEPLOY_MANUAL.md)。
