# BMW E84 CIC USB Deployment Pack

**English** | [简体中文](#简体中文)

Ready-to-copy **FAT32 USB root** for BMW E84 X1 N20 (`CIC HIGH Build 72`, QNX 6.3.2 / SH-4) running **CFW 0.12.0**.

- **Prerequisite (blank head unit):** Enable `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` and install official **CFW 0.12.0** first. `copie_scr.sh` (`3,500 B`) is an HDD-only `cfwdiagd_mtp03` installer (zero NOR writes).
- **Quick deploy:** Run `sha256sum -c SHA256SUMS`, copy all contents to a FAT32 USB root, plug into the glovebox USB while CIC is running (`10–15 s`, writes `E84_MTP03_CFWDIAG/DONE=OK`), then install **`+ E84 Sport`** in **Settings → CFW → Install and manage apps**.
- **Full steps & rollback:** See [USB_DEPLOY_MANUAL.md](USB_DEPLOY_MANUAL.md).

---

# 简体中文

面向 BMW E84 X1 N20（`CIC HIGH Build 72`，QNX 6.3.2 / SH-4，**CFW 0.12.0**）的即拷即用 **FAT32 U 盘根目录** 部署包。

- **前置条件（空白车机）：** 先开启 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` 并安装官方 **CFW 0.12.0**。根目录 `copie_scr.sh`（`3,500 B`）仅执行纯 HDD `cfwdiagd_mtp03` 部署（零 NOR 写入）。
- **快速部署：** 执行 `sha256sum -c SHA256SUMS` 校验后，将本目录全部内容拷入 FAT32 U 盘根目录；车机开机后插手套箱 USB（等待 `10–15 s`，生成 `E84_MTP03_CFWDIAG/DONE=OK`），再进 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装。
- **完整步骤与回滚：** 见 [USB_DEPLOY_MANUAL.md](USB_DEPLOY_MANUAL.md)。
