# BMW E84 CIC Sport Data

**English** | [简体中文](#简体中文)

Custom sport telemetry dashboard, native `mtp03` read-only diagnostic bridge (`cfwdiagd_mtp03`), and ready-to-use USB deployment pack for **BMW E84 X1 (CIC HIGH, QNX 6.3.2 / Renesas SH7785)**.

![Platform](https://img.shields.io/badge/Platform-BMW%20E84%20CIC%20(QNX%206.3.2%20SH--4)-1f6feb)
![Base](https://img.shields.io/badge/Framework-CFW%200.12.0%20%2F%20LVGL%208.3-2ea043)
![Themes](https://img.shields.io/badge/Themes-9%20Lazy--Loaded%20Themes-f59e0b)
![Mode](https://img.shields.io/badge/Bus%20Safety-Read--Only%20(Zero%20NOR%20Writes)-dc2626)

---

## Key Features
- **Zero-NOR HDD-only deployment**: Runs via **CFW 0.12.0** on `/mnt/hbdebug/cicfw/` and replaces only `/mnt/hbdebug/cicfw/cfwdiagd` with the native `mtp03` daemon (`27,888 B`, verified on car: `DONE=OK`, `MV_RC=0`, `INSTALLED_OK`).
- **Ready-to-use PRD USB pack (`deploy/usb_pack/`)**: Copy all contents directly to the root of a **FAT32 USB stick**—no extra build or edits required (30 files, `1.4 MB`, verified with `SHA256SUMS`).
- **9 automotive sport themes (`plugins/e84-sport` v2.0.0)**: Lazy-loaded themes mounted under OEM **Vehicle Information (`menu=VehicleInformation`)** with fast 10-query polling and 20 ms smoothing.
- **Verified real-car signal mapping**: 21 read-only signal mappings validated on an E84 X1 N20 (`Bosch MEVD17.2.4 / B1203-490-1143A Build 72`) with ZF 8HP45 gear-ratio verification.
- **Safety & rollback**: Strictly read-only diagnostic queries (`1A/21/22`; no writes, no DTC clear), `cfwdiagd.orig` backup for one-step rollback, and `fpchg == 0` SH-4A binary auditing.

## Repository Layout
| Path | Purpose |
| --- | --- |
| `deploy/usb_pack/` | **PRD ready-to-use FAT32 USB root image** (`CFW/`, `E84_MTP03_CFWDIAG/`, `E84ROLLBACK/`, `plugins/e84-sport/` v2.0.0, `copie_scr.sh`, `USB_DEPLOY_MANUAL.md`, `SHA256SUMS`) |
| `instrument/` | Core C99 dashboard source, SH-4 theme plugins, host simulator, deployment/audit scripts, and test suites |
| `integration/` | Real-car `mtp03` probe sources, `cfwdiagd_mtp03`, Stage 1 UI probe, and archived real-car receipts (`integration/e84-mtp03-cfwdiag/receipts/`) |
| `archive/dual_process_usb_pack/` | Archived earlier standalone dual-process SH-4 USB pack (`e84_telemetry_d` + `e84_dash_ui` + 9 `.so` plugins) |
| `docs/` | Bilingual handoff, architecture, signal mapping, artifacts, and USB deployment manuals |

## Branch Model
| Branch | Purpose | Archive Tags |
| --- | --- | --- |
| **`main`** (PRD / default) | Stable production baseline with ready-to-use `deploy/usb_pack/`; simulator mode disabled (`SIM_DEMO=0`, `passive_kcan`) | `archive/sprint1`, `archive/sprint2`, `archive/sprint2.2` |
| **`DEV`** | Active development branch synced from `main` with simulator defaults (`SIM_DEMO=1`, `hybrid_uds`) and in-progress MOIP/field probes | — |

## Quick Start

### 1. Deploy to Car (USB, zero NOR writes)
1. Verify integrity on your computer:
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. Copy everything inside `deploy/usb_pack/` to the **root of a FAT32 USB drive**.
3. Plug into the glovebox USB port and wait **10–15 s** (`copie_scr.sh` replaces `/mnt/hbdebug/cicfw/cfwdiagd` and writes `E84_MTP03_CFWDIAG/DONE=OK`).
4. Open **Settings → CFW → Install and manage apps → + E84 Sport**, then launch **Vehicle Information → E84 Sport**.

> See [deploy/usb_pack/USB_DEPLOY_MANUAL.md](deploy/usb_pack/USB_DEPLOY_MANUAL.md) for rollback steps (`rollback` marker file or CFW Remove).

### 2. Host Build & Tests
```bash
cd instrument
LC_ALL=C make verify-all test-plugins
```

## Documentation
- [Real-Car Signal Mapping (21 Signals & ZF 8HP45)](docs/E84_SIGNAL_MAPPING.md)
- [USB Deployment Manual (PRD)](deploy/usb_pack/USB_DEPLOY_MANUAL.md) · [Dual-Process Manual](docs/USB_DEPLOY_MANUAL.md)
- [From-Scratch E84 CIC Handoff Guide](docs/HANDOFF.md)
- [Decoupled Frontend/Backend & Plugin Architecture](docs/architecture.md)
- [Local Dependencies & Large Artifacts](docs/artifacts.md)

## Safety Notice
Tested on **BMW E84 X1 (`N20 / B1203-490-1143A Build 72 / QNX 6.3.2`)** with read-only diagnostic commands only. Firmware dumps (`CICDUMP/`), OEM images, and personal vehicle logs are excluded from Git. Use at your own risk and always back up your head unit before modifying HDD files.

---

# 简体中文

[English](#bmw-e84-cic-sport-data) | **简体中文**

面向 **BMW E84 X1（CIC HIGH，QNX 6.3.2 / Renesas SH7785）** 的运动遥测仪表、原生 `mtp03` 只读诊断桥（`cfwdiagd_mtp03`）与解压即用 U 盘部署包。

## 核心特性
- **零 NOR 写入、纯 HDD 部署**：基于 **CFW 0.12.0** 运行于 `/mnt/hbdebug/cicfw/`，仅替换 HDD 上的 `/mnt/hbdebug/cicfw/cfwdiagd` 为原生 `mtp03` 版本（`27,888 B`，实车回执已确认：`DONE=OK`、`MV_RC=0`、`INSTALLED_OK`）。
- **PRD 解压即用 U 盘包（`deploy/usb_pack/`）**：将目录内全部文件直接拷入 **FAT32 U 盘根目录** 即可使用，无需额外操作或重编（30 个文件、`1.4 MB`，附 `SHA256SUMS` 校验）。
- **9 套运动主题（`plugins/e84-sport` v2.0.0）**：挂载在原厂 **车辆信息（`menu=VehicleInformation`）**，支持懒加载切换、10-query 快轮询与 20 ms 平滑显示。
- **实车信号标定归档**：已在实车 E84 X1 N20（`Bosch MEVD17.2.4 / B1203-490-1143A Build 72`）完成 21 路只读信号 Mapping 与 ZF 8HP45 齿比核验。
- **安全与回滚**：严格只读诊断（仅 `1A/21/22`，无写入、无清码），自动备份 `cfwdiagd.orig` 支持一键回滚，并通过 SH-4A `fpchg == 0` 强校验。

## 目录结构
| 路径 | 用途 |
| --- | --- |
| `deploy/usb_pack/` | **PRD 解压即用 FAT32 U 盘根目录镜像**（`CFW/`、`E84_MTP03_CFWDIAG/`、`E84ROLLBACK/`、`plugins/e84-sport/` v2.0.0、`copie_scr.sh`、`USB_DEPLOY_MANUAL.md`、`SHA256SUMS`） |
| `instrument/` | 仪表核心 C99 源码、SH-4 主题插件、宿主模拟器、部署审计脚本与测试套件 |
| `integration/` | 实车原生 `mtp03` 探针、`cfwdiagd_mtp03` 源码、Stage 1 UI 探针及实车回执归档（`integration/e84-mtp03-cfwdiag/receipts/`） |
| `archive/dual_process_usb_pack/` | 归档的早期自研双进程 SH-4 U 盘包（`e84_telemetry_d` + `e84_dash_ui` + 9 个 `.so` 插件） |
| `docs/` | 交接手册、架构说明、信号 Mapping、本地依赖与部署手册 |

## 分支约定
| 分支 | 用途 | 归档 Tag |
| --- | --- | --- |
| **`main`**（PRD 默认主分支） | 稳定生产基线，含解压即用 `deploy/usb_pack/`；关闭模拟数据（`SIM_DEMO=0`、`passive_kcan`） | `archive/sprint1`、`archive/sprint2`、`archive/sprint2.2` |
| **`DEV`**（活跃开发分支） | 与 `main` 同步，默认开启模拟数据（`SIM_DEMO=1`、`hybrid_uds`），保留在研 MOIP 与现场探针改动 | — |

## 快速开始

### 1. 实车 U 盘部署（零 NOR 写入）
1. 在电脑上校验部署包完整性：
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. 将 `deploy/usb_pack/` **内全部文件直接拷到 FAT32 U 盘根目录**（不含 `DONE` 文件，确保首次插盘自动执行）。
3. 插入手套箱 USB，等待 **10–15 秒**（`copie_scr.sh` 会自动替换 `/mnt/hbdebug/cicfw/cfwdiagd` 并生成 `E84_MTP03_CFWDIAG/DONE=OK`）。
4. 在车机进入 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装，再回到 **`车辆信息 → E84 Sport`** 打开。

> 回滚与卸载说明见 [deploy/usb_pack/USB_DEPLOY_MANUAL.md](deploy/usb_pack/USB_DEPLOY_MANUAL.md)。

### 2. 宿主构建与回归测试
```bash
cd instrument
LC_ALL=C make verify-all test-plugins
```

## 文档导航
- [E84 X1 N20 实车信号 Mapping（21 路信号与 ZF 8HP45）](docs/E84_SIGNAL_MAPPING.md)
- [U 盘部署与操作手册（PRD 解压即用版）](deploy/usb_pack/USB_DEPLOY_MANUAL.md) · [双进程历史手册](docs/USB_DEPLOY_MANUAL.md)
- [从零开始的 E84 CIC 交接手册](docs/HANDOFF.md)
- [前后端分离与热插拔主题架构](docs/architecture.md)
- [本地依赖与大文件获取](docs/artifacts.md)

## 安全声明
已在实车 **BMW E84 X1（`N20 / B1203-490-1143A Build 72 / QNX 6.3.2`）** 验证只读诊断链路。原厂固件转储（`CICDUMP/`）与个人车辆隐私数据不入仓。实车操作请务必提前做好备份并自行承担风险。
