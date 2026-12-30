# BMW E84 CIC Sport Data

**English** | [简体中文](#简体中文)

Read-only sport telemetry stack for **BMW E84 X1 N20 (`CIC HIGH B1203-490-1143A Build 72`, QNX 6.3.2 / Renesas SH7785)** running on **[CFW 0.12.0](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)** (LVGL 8.3), native QNX **`mtp03`** diagnostics (`cfwdiagd_mtp03`), and the **`E84 Sport v3.3.0`** UI plugin.

![Vehicle](https://img.shields.io/badge/Vehicle-BMW%20E84%20X1%20N20%20(MEVD17.2.4%20%2F%208HP45)-1f6feb)
![Headunit](https://img.shields.io/badge/Headunit-CIC%20HIGH%20Build%2072%20(QNX%206.3.2%20SH--4)-334155)
![Runtime](https://img.shields.io/badge/Base-CFW%200.12.0%20%2F%20LVGL%208.3-2ea043)
![Safety](https://img.shields.io/badge/Diagnostics-Read--Only%201A%2F21%2F22%20%7C%20Zero%20NOR-dc2626)
[![License: MITNC-1.1](https://img.shields.io/badge/License-MITNC--1.1-red.svg)](LICENSE)

---

## Live Preview (`E84 Sport v3.3.0` — 6 Curated Themes, QEMU SH-4 QNX 6.3.2)

![E84 Sport v3.3.0 — 6 Curated Themes (QEMU SH-4 QNX 6.3.2)](docs/assets/e84_sport_v33_6themes_sheet.png)

| # | Theme | Integrated Boost Gauge (`0.00–1.50 bar`) | Individual `1280×480` Render |
| :---: | --- | --- | --- |
| 1/6 | **#10 Nissan GT-R R35 MFD v2 Flat** (default) | Pure 2D flat 3-dial (`0–7000 RPM`), outer amber `PEAK` triangle | [`theme_0.png`](docs/assets/theme_0.png) |
| 2/6 | **#09 McLaren 720S** | Wide sweeping 24-segment brow (Papaya → Red) | [`theme_1.png`](docs/assets/theme_1.png) |
| 3/6 | **#06 Porsche 992 GT3 Boost** (sole center dial) | Tapered ribbon arc (Gold → Crimson, peak hold) | [`theme_2.png`](docs/assets/theme_2.png) |
| 4/6 | **#07 Audi RS Runway HUD** | Fighter-jet vertical tape (Cyan → Red overboost) | [`normal`](docs/assets/theme_3.png) · [`overboost`](docs/assets/theme_3_alarm.png) |
| 5/6 | **#16 BMW iD8.5 M Live** | M Cyan scrolling boost trace inside 3-card layout | [`theme_4.png`](docs/assets/theme_4.png) |
| 6/6 | **#17 Ferrari 296 Corsa** | Wide 7-block sweeping tach + 20-seg slanted torque bar + trace | [`theme_5.png`](docs/assets/theme_5.png) |

Verification sheet (default slot 0/1, `2.6 s` glitch hold, `9.1 s` offline expiry, parked `PN` + dead `EGS 0x18`): [`e84_sport_v33_verify_sheet.png`](docs/assets/e84_sport_v33_verify_sheet.png)

### Real-Car Demo GIF (Original CIC on Retrofitted Android Screen)

![Real BMW E84 CIC theme cycling on a retrofitted Android screen (v3.0.0 GIF)](docs/assets/real_car_cic_android_themes_v3_0_0.gif)

> **Note:** Captured on the actual BMW E84 X1 with an aftermarket Android screen retaining the **original CIC head unit** (`640×276`, 188 frames, `23.5 s`, `4.9 MiB`). Shows live theme switching on the earlier **`v3.0.0`** build (featuring `AMG SuperSport`, `GT3 High Noon`, `RS Runway`, `LFA Sport`, `McLaren`, `GT-R`, and `BMW iD8.5 Live` with G-Meter; cold-start live data: Oil/Coolant/IAT `15°C`, `0 KM/H`, `0 RPM`, `P`, steer `+10.0°`). Current PRD `v3.3.0` hosts the 6 themes above with pure positive boost (`0.00–1.50 bar`) and `#10 GT-R v2 Flat` default; a `v3.3.0` real-car capture will be added after road flashing.

## Prerequisites (Required Framework)

> **Important:** `deploy/usb_pack/copie_scr.sh` (`3,500 B`) is an HDD-only `cfwdiagd_mtp03` installer (zero NOR writes) and **does not** install CFW 0.12.0 on a blank head unit. Complete steps 1–2 first:

1. **Coding prerequisite:** Enable `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv`.
2. **Base framework — CFW 0.12.0 (`min_framework=7`):**
   - Upstream repository: **https://github.com/josemalm32/cic-plugin-framework**
   - Required release: **https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0**
   - Download **`CFW-0.12.0-usb.zip`**, extract to a **FAT32 USB root** (`copie_scr.sh` + `CFW/`), insert into the glovebox USB with CIC running, wait for automatic reboot, and confirm **`CFW`** appears at the bottom of **Settings**.
3. **E84 native `mtp03` diagnostic bridge + UI plugin:** Follow [USB Deployment](#usb-deployment-deployusb_pack) below.

## Architecture

On E84 Build 72, stock CFW `cfwdiagd` (`18,296 B`) targets TCP `127.0.0.1:10200`, which is absent on this head unit (`TCP_10200_LISTENING=0`). This stack runs **`cfwdiagd_mtp03`** (`27,888 B`) at `/mnt/hbdebug/cicfw/cfwdiagd` while keeping CFW 0.12.0 intact, forwarding read-only `cfw_car_query()` requests over native QNX IPC `/dev/name/local/mtp03-{in,out}`.

```mermaid
flowchart LR
    UI["E84 Sport v3.3.0 (app.so, 311,912 B)<br/>VehicleInformation · 6 Curated C99 Themes"] -->|"0xFFRRGGBB Direct<br/>LVGL 8.3 (15.15 Hz)"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>Read-only sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29"]
    APP -.->|"Passive push (0 bus cost)"| PUSH["CFW:231 Speed"]
```

## Verification Status

| Component | Status | Evidence |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD deployment** | **Verified on real car** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE) (`OK`) and [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log) (`BACKUP_EXISTS=.../cfwdiagd.orig`, `SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`, `MV_RC=0`, `INSTALLED_OK`) |
| **ECU signal mapping & road validation** | **Verified on real car** | [e84_matrix_v2.log](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v2.log) (`1,660` lines), [e84_matrix_v3.csv](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v3.csv) (`671` rows, `0/669` negative boost samples on N20 Valvetronic, ZF 8HP45 G1–G8 ratio match `-0.6% ~ +1.7%`), and `e84_dsc_matrix.csv` (`1,195` rows / `21.9 min`, pedal `0–100%`, steer `-525.6°..+514.3°`) |
| **`plugins/e84-sport` v3.3.0** | **Verified in SH-4 QNX QEMU** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json): `app.so` (`311,912 B`, SHA-256 `b0da9433...`, `.bss 4,956,744 B`), 6 themes (`#10 GT-R v2 Flat` default → `#09 McLaren` → `#06/#07/#16/#17`), pure positive `0.00–1.50 bar` boost (`12:224205 − 12:224201`), `±360°` steering slider, pure gear `1..8/R/PN` (direct `PN` refresh from `12:225881 == 0`), `0xFFRRGGBB` direct canvas, `15.15 Hz` + `lv_refr_now()`, `600 ms` timeout, skip `< 5` fails / `1.5s → 3s` backoff (`>= 5/8` fails) + `200 ms` all-backoff busy-spin fix (P0), `15 ms` poll gap, stale `8s/15s/20s` + parked `CFW:231` speed hold, `fpchg == 0`, zero `DT_NEEDED`, `UNIT_V33_DONE fail=0`, 5-shot visual check passed; real-car road validation of v3.3.0 pending |
| **Blank-unit install with `deploy/usb_pack/`** | **Requires CFW 0.12.0 prerequisite** | Install official `CFW-0.12.0-usb.zip` first (see [Prerequisites](#prerequisites-required-framework)) |

## Signal Map Summary (`docs/e84_signal_mapping.json`)

25 machine-readable entries (`19` `locked`, `1` `pn_only_caps_at_6`, `1` `unit_tbd`, `1` `scale_est`, `2` `redundant`, `1` `dsc_volt_raw`). Full offsets, byte order, and formulas are in [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md).

| Tier | Source / Request | Signals (`v3.3.0` usage) |
| --- | --- | --- |
| **Passive push** (`0` bus cost) | `CFW:231` | `speed_kmh` (`0.0–86.7 km/h` verified) |
| **Every cycle** | DME `12:224000` (43 B) | `rpm`, `torque_nm`, `iat_c`, `coolant_c` |
| **Every cycle** | DME `12:22480B` | `pedal_pct` (`0.0–100.0%` verified) |
| **Every cycle** | DME `12:224205` | `map_mbar` → pure positive boost `0.00–1.50 bar` (`max(0, MAP − BARO)`, red zone `≥ 1.10`) |
| **Every cycle** | EGS `18:210A` | `gear_egs` (`1..8`, `0x0A=R`; pure digit display) |
| **Alternating (every 2nd)** | DSC `29:2102` | `steer_deg` (bar `±360°`, full numeric), `brake_raw > 200` |
| **Throttled (app-side)** | `12:225881` (`250 ms`, `< 2 km/h`), `12:224402` (`3 s`), `12:224201` (`30 s`, primed before first `4205`) | `gear_dme` (P/N check only), `oil_c`, `baro_mbar` |

## Known Real-Car Constraints

1. **EGS `0x18` rejects UDS `22 xxxx`** (`NRC 0x12`): use KWP `18:21xx`.
2. **Diagnostic bus cannot split `P` vs `N` or `D` vs `S` vs `M`**: `18:210A` + `12:225881` display pure `1..8`, `R`, or `PN`.
3. **N20 Valvetronic MAP reads positive gauge pressure only**: `0/669` samples were negative in `e84_matrix_v3.csv`, so the boost scale is `0.00–1.50 bar` without a vacuum half.
4. **`cfwdiagd_mtp03` has no server-side `max_age` cache**: `v3.3.0` enforces real app-side polling intervals, `15 ms` inter-cycle gap, `600 ms` per-query timeouts, skip `< 5` straight fails, `1.5s → 3s` backoff (`>= 5/8` fails) with `200 ms` idle sleep when all ECUs are in backoff, and `8s/15s/20s` stale windows (holding `CFW:231` speed while parked).
5. **SH-4 plugin toolchain**: Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` with `-Os -fPIC` drops `static` flag checks (`SIGSEGV ip=0x08057454`). Compile CFW `app.so` with `qnx6-sh4-gcc 13.5.0` or GCC 14+, keeping `fpchg == 0`.
6. **Minimal QNX 6.3.2 shell lacks `wc` / `tr`**: USB scripts use pure `ksh` and `ls -l` field 5 for size checks.
7. **DME `MEVD17.2.4` rejects multi-DID `0x22` and dynamic DID `0x2C`**: Real-car probe ([e84_dme_probe.log](integration/e84-mtp03-cfwdiag/receipts/e84_dme_probe.log)) returned **`NRC 0x12`** in `39–80 ms` for `22 4000 480B 4205`, `22 480B 4205`, `2C 03 F303`, `2C 01 F303`, and `2C 01 F304`. Only single `0x22` requests (and factory bundles like `12:224000`, `59 ms` for `43 B`) are supported. Note that `12:224205` also dropped a single reply at `2519 ms` (`rc=2`) while immediately following queries answered in `64–80 ms`, validating `v3.3.0`'s `600 ms` timeout, skip `< 5` fails, and `8 s` stale hold.

## USB Deployment (`deploy/usb_pack/`)

1. Complete [Prerequisites](#prerequisites-required-framework) (`REMOTE_HMI = aktiv` + official **CFW 0.12.0**).
2. Verify checksums on PC:
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
3. Copy everything inside `deploy/usb_pack/` to the **root of a FAT32 USB drive** (`E84_MTP03_CFWDIAG/DONE` is absent so first insertion runs automatically).
4. Start the CIC, plug into the glovebox USB port, and wait **10–15 s** for `copie_scr.sh` to install `cfwdiagd_mtp03` (`18,296 B → 27,888 B`, backing up `/mnt/hbdebug/cicfw/cfwdiagd.orig`) and write `E84_MTP03_CFWDIAG/DONE=OK`.
5. Open **Settings → CFW → Install and manage apps → + E84 Sport**, then open **Vehicle Information → E84 Sport** (opens `#10 GT-R v2 Flat` by default; rotate iDrive knob to cycle the 6 themes, persisted under `theme_v33`).
6. **Rollback**: Remove the plugin in CFW Settings; to restore stock `cfwdiagd.orig`, create an empty file `E84_MTP03_CFWDIAG/rollback` on the USB drive and re-insert.

## Repository Layout & Build Notes

| Path | Contents |
| --- | --- |
| `deploy/usb_pack/` | Ready-to-copy FAT32 USB root (`copie_scr.sh`, `E84_MTP03_CFWDIAG/`, `plugins/e84-sport/` `v3.3.0`, `CFW/`, `E84ROLLBACK/`, `USB_DEPLOY_MANUAL.md`, `SHA256SUMS`) |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`, `src/build_usb_cfwdiag.py`, `receipts/` (`DONE`, `install.log`, `e84_matrix_v2.log`, `e84_matrix_v3.csv`, `e84_dme_probe.log`) |
| `docs/` | `E84_SIGNAL_MAPPING.md`, `e84_signal_mapping.json`, and `assets/` (6-theme QEMU renders + verification sheet + real-car GIF) |
| `LICENSE` | `MITNC-1.1` (MIT + No Capture License, `LicenseRef-MITNC-1.1`) |

- `deploy/usb_pack/plugins/e84-sport/` ships prebuilt SH-4 `app.so`, `plugin.ini`, and `receipt.json`; its reproducible C source is maintained on the `DEV` branch (`instrument/cfw_sport_v3/`).

## Documentation

- [Signal Mapping (MD)](docs/E84_SIGNAL_MAPPING.md) · [Signal Mapping (JSON)](docs/e84_signal_mapping.json)
- [USB Deployment & Rollback Manual](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` Source & Receipts](integration/e84-mtp03-cfwdiag/README.md)

## Safety

Only read-only diagnostic services (`1A/21/22`) are allowed (`sdata_diag_allowed()`). No ECU writes, no `0x14` DTC clear, and no `22F190` VIN read.

## License

Licensed under the **[MIT + No Capture License (`MITNC-1.1`)](LICENSE)** (`SPDX-License-Identifier: LicenseRef-MITNC-1.1`, upstream: [`the-shop/mitnc`](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)). **`NC` means No Capture — NOT Non-Commercial**: use, modification, distribution, and commercial use are free for everyone except an Excluded Party as defined in Section 2 (entities whose Controlled Group trains general-purpose AI models on public works while imposing asymmetric research restrictions or VIP gating, with TDM rights reserved including EU Directive 2019/790 Art. 4(3)). `MITNC-1.1` is a source-available license (not OSI Open Source). Third-party components such as [CFW](https://github.com/josemalm32/cic-plugin-framework) and LVGL remain under their own upstream licenses. Use on real vehicles is strictly at your own risk.

---

# 简体中文

[English](#bmw-e84-cic-sport-data) | **简体中文**

面向 **BMW E84 X1 N20（`CIC HIGH B1203-490-1143A Build 72`，QNX 6.3.2 / Renesas SH7785）** 的只读运动遥测方案：基于 **[CFW 0.12.0](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)**（LVGL 8.3）、原生 QNX **`mtp03`** 诊断守护进程（`cfwdiagd_mtp03`）与 **`E84 Sport v3.3.0`** 仪表插件。

## 效果示意图（`E84 Sport v3.3.0` — 6 套精选主题，QEMU SH-4 QNX 6.3.2 实机渲染）

![E84 Sport v3.3.0 — 6 套精选主题（QEMU SH-4 QNX 6.3.2）](docs/assets/e84_sport_v33_6themes_sheet.png)

| 序号 | 主题 | 融合式增压表（`0.00–1.50 bar`） | `1280×480` 单图 |
| :---: | --- | --- | --- |
| 1/6 | **#10 Nissan GT-R R35 MFD v2 扁平版**（默认） | 纯 2D 扁平三圆表（`0–7000 RPM`），外缘琥珀金 `PEAK` 三角标 | [`theme_0.png`](docs/assets/theme_0.png) |
| 2/6 | **#09 McLaren 720S** | 宽幅 24 段浅弧眉弓（木瓜橙→红 + 峰值线） | [`theme_1.png`](docs/assets/theme_1.png) |
| 3/6 | **#06 Porsche 992 GT3 Boost**（唯一保留中间大圆盘） | 渐宽能量弧（金→橙→GT3红 + 峰值线） | [`theme_2.png`](docs/assets/theme_2.png) |
| 4/6 | **#07 Audi RS Runway HUD** | 战机 HUD 竖向刻度尺（青→红超增压双态） | [`常规`](docs/assets/theme_3.png) · [`超增压`](docs/assets/theme_3_alarm.png) |
| 5/6 | **#16 BMW iD8.5 M Live** | 三卡等高布局内嵌 M 青色实时增压曲线 | [`theme_4.png`](docs/assets/theme_4.png) |
| 6/6 | **#17 Ferrari 296 Corsa** | 7 段修长宽弧转速 + 20 段斜切扭矩条 + 增压曲线 | [`theme_5.png`](docs/assets/theme_5.png) |

验证汇总图（默认 1/6 与 2/6、`2.6 s` 短断保活、`9.1 s` 断联过期、停车 `PN` + `EGS 0x18` 失效）：[`e84_sport_v33_verify_sheet.png`](docs/assets/e84_sport_v33_verify_sheet.png)

### 实车刷写效果 GIF（改安卓大屏，保留原厂 CIC 主机）

![BMW E84 原厂 CIC 实车切主题动图（安卓大屏显示，v3.0.0 GIF）](docs/assets/real_car_cic_android_themes_v3_0_0.gif)

> **说明：** 实车改装了安卓大屏，但**保留了原厂 BMW CIC 主机**，图为原厂 CIC 通道实机刷写与主题切换动图（`640×276`，188 帧，`23.5 s`，`4.9 MiB`）。本图拍于上一版 **`v3.0.0`**（实拍依次切过 `AMG SuperSport`、`GT3 High Noon`、`RS Runway`、`LFA Sport`、`McLaren`、`GT-R`、`BMW iD8.5 Live` 等主题与 G 值表；冷车实测油温/水温/进气温度均为 `15°C`、`0 KM/H`、`0 RPM`、`P` 挡、方向盘 `+10.0°`）。当前 PRD `v3.3.0` 已升级为上方 6 套纯正压（`0.00–1.50 bar`）主题并默认直进 `#10 GT-R v2 扁平版`，后续实车刷入 `v3.3.0` 后再补充对应实拍。

## 前置框架与环境（必装）

> **重要说明：** `deploy/usb_pack/copie_scr.sh`（`3,500 B`）仅执行纯 HDD 的 `cfwdiagd_mtp03` 部署（零 NOR 写入），**不会**在空白车机上安装 CFW 0.12.0。请先完成以下前置步骤：

1. **车机设码：** 开启 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv`。
2. **安装前置框架 CFW 0.12.0（`min_framework=7`）：**
   - 官方开源仓库：**https://github.com/josemalm32/cic-plugin-framework**
   - 指定发行版本：**https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0**
   - 下载 **`CFW-0.12.0-usb.zip`** 解压至 **FAT32 U 盘根目录**（含 `copie_scr.sh` 与 `CFW/`），车机启动后插入手套箱 USB，等待自动重启完成，确认 **`设置` 最底部出现 `CFW`**。
3. **部署 E84 原生 `mtp03` 诊断桥与运动仪表插件：** 按下方 [U 盘部署](#u-盘部署deployusb_pack) 执行。

## 架构

E84 Build 72 不存在原版 CFW `cfwdiagd`（`18,296 B`）所连接的 TCP `127.0.0.1:10200`（`TCP_10200_LISTENING=0`）。本方案保持 CFW 0.12.0 不变，在 `/mnt/hbdebug/cicfw/cfwdiagd` 运行 **`cfwdiagd_mtp03`**（`27,888 B`），将只读 `cfw_car_query()` 请求直接转发至原生 QNX IPC `/dev/name/local/mtp03-{in,out}`。

```mermaid
flowchart LR
    UI["E84 Sport v3.3.0 (app.so, 311,912 B)<br/>车辆信息 · 6 套精选 C99 主题"] -->|"0xFFRRGGBB 直绘<br/>LVGL 8.3 (15.15 Hz)"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>只读白名单 sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29"]
    APP -.->|"被动推送 (0 总线耗时)"| PUSH["CFW:231 车速"]
```

## 验证状态

| 组件 | 状态 | 依据 |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD 部署** | **实车已验证** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE)（`OK`）与 [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log)（`BACKUP_EXISTS=.../cfwdiagd.orig`、`SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`、`MV_RC=0`、`INSTALLED_OK`） |
| **ECU 信号 Mapping 与路试采集** | **实车已验证** | [e84_matrix_v2.log](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v2.log)（`1,660` 行）、[e84_matrix_v3.csv](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v3.csv)（`671` 行，N20 Valvetronic 增压 `0/669` 负压样本，ZF 8HP45 G1–G8 齿比误差 `-0.6% ~ +1.7%`）及 `e84_dsc_matrix.csv`（`1,195` 行 / `21.9 min`，踏板 `0–100%`、方向盘 `-525.6°..+514.3°`） |
| **`plugins/e84-sport` v3.3.0** | **SH-4 QNX QEMU 已验证** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json)：`app.so`（`311,912 B`，SHA-256 `b0da9433...`，`.bss 4,956,744 B`），6 套精选主题（默认 `#10 GT-R v2 扁平版` → `#09 McLaren` → `#06/#07/#16/#17`）、纯正压 `0.00–1.50 bar`（`12:224205 − 12:224201`）、`±360°` 方向盘滑条、纯档位 `1..8/R/PN`（`12:225881 == 0` 直刷 `PN`）、`0xFFRRGGBB` 直绘、`15.15 Hz` + `lv_refr_now()`、`600 ms` 超时、`< 5` 次失败跳过 / `>= 5/8` 次 `1.5s → 3s` 退避及全退避 `200 ms` 休眠保护（P0）、`15 ms` 轮询间隙、`fast 8s / temp 15s / oil 20s` 保质期、`CFW:231` 停车保速、`fpchg == 0`、零 `DT_NEEDED`、`UNIT_V33_DONE fail=0`、5 场景视觉核对通过；v3.3.0 实车路试待验证 |
| **空白车机使用 `deploy/usb_pack/`** | **需前置 CFW 0.12.0** | 请先安装官方 `CFW-0.12.0-usb.zip`（见 [前置框架与环境](#前置框架与环境必装)） |

## 信号 Mapping 概览（`docs/e84_signal_mapping.json`）

共 **25 条机读记录**。完整字节偏移、端序与解码公式见 [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md)。

| 分层 | ECU / 请求 | 信号（`v3.3.0` 使用口径） |
| --- | --- | --- |
| **被动推送**（`0` 耗时） | `CFW:231` | `speed_kmh`（已实测 `0.0–86.7 km/h`） |
| **每轮高频** | DME `12:224000`（43 B） | `rpm`、`torque_nm`、`iat_c`、`coolant_c` |
| **每轮高频** | DME `12:22480B` | `pedal_pct`（已实测 `0.0–100.0%`） |
| **每轮高频** | DME `12:224205` | `map_mbar` → 纯正压 `0.00–1.50 bar`（`max(0, MAP − BARO)`，红区 `≥ 1.10`） |
| **每轮高频** | EGS `18:210A` | `gear_egs`（`1..8`、`0x0A=R`，纯数字显示） |
| **隔轮交替** | DSC `29:2102` | `steer_deg`（进度条 `±360°`，数字显示全量程）、`brake_raw > 200` |
| **应用层真节流** | `12:225881`（`250 ms`、`< 2 km/h`）、`12:224402`（`3 s`）、`12:224201`（`30 s`，首采先于 `4205`） | `gear_dme`（仅判 `P/N`）、`oil_c`、`baro_mbar` |

## 实车约束

1. **EGS `0x18` 不支持 UDS `22 xxxx`**（`NRC 0x12`）：使用 KWP `18:21xx`。
2. **诊断总线无法区分 `P/N` 与 `D/S/M`**：统一显示纯挡位 `1..8`、`R` 或 `PN`。
3. **N20 Valvetronic 进气压力传感仅测正表压**：`e84_matrix_v3.csv` 中 `0/669` 样本为负压，故增压表统一为 `0.00–1.50 bar` 无负压半区。
4. **`cfwdiagd_mtp03` 无服务端 `max_age` 缓存**：`v3.3.0` 已在应用层实现真实时间戳节流、`15 ms` 轮询间隙、`600 ms` 超时、`< 5` 次失败跳过、`>= 5/8` 次 `1.5s → 3s` 退避（含全退避 `200 ms` 休眠保护）及 `8s/15s/20s` 保质期（`CFW:231` 车速停车保活）。
5. **SH-4 插件编译器**：Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` 在 `-Os -fPIC` 下会错误优化 `static` 标志检查（`SIGSEGV ip=0x08057454`）。编译 CFW `app.so` 须使用 `qnx6-sh4-gcc 13.5.0` 或 GCC 14+，且保持 `fpchg == 0`。
6. **QNX 6.3.2 极简环境无 `wc` / `tr`**：U 盘脚本使用纯 `ksh` 与 `ls -l` 第 5 列校验文件大小。
7. **DME `MEVD17.2.4` 不支持多 DID `0x22` 合并读与 `0x2C` 动态 DID**：实车回执（[e84_dme_probe.log](integration/e84-mtp03-cfwdiag/receipts/e84_dme_probe.log)）中 `22 4000 480B 4205`、`22 480B 4205`、`2C 03 F303`、`2C 01 F303`、`2C 01 F304` 全部在 `39–80 ms` 秒回 **`NRC 0x12`**，无法合并发包（只能单发 `0x22` 并复用 `12:224000` 这类原厂 `43 B` 打包 DID，`59 ms`）。同时单条 `12:224205`（MAP）曾偶发丢包超时 **`2519 ms`**（`rc=2`），而紧接其后的查询立即正常应答（`64–80 ms`），直接印证了 `v3.3.0` 的 `600 ms` 超时、`< 5` 次跳过与 `8 s` 保质期设计。

## U 盘部署（`deploy/usb_pack/`）

1. 先完成 [前置框架与环境](#前置框架与环境必装)（`REMOTE_HMI = aktiv` + 官方 **CFW 0.12.0**）。
2. 电脑端校验完整性：
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
3. 将 `deploy/usb_pack/` 内全部文件拷贝至 **FAT32 U 盘根目录**（包内不含 `E84_MTP03_CFWDIAG/DONE`，首次插盘自动执行）。
4. 车机启动后插入手套箱 USB，等待 **10–15 秒**，`copie_scr.sh` 自动将 `cfwdiagd_mtp03` 部署到 `/mnt/hbdebug/cicfw/cfwdiagd`（`18,296 B → 27,888 B`，保留 `cfwdiagd.orig` 备份）并写入 `E84_MTP03_CFWDIAG/DONE=OK`。
5. 进入 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装，回 **`车辆信息 → E84 Sport`** 打开（默认直进 `#10 GT-R v2 扁平版`，iDrive 旋钮切换 6 套主题，退出自动记忆 `theme_v33`）。
6. **回滚**：在 CFW 菜单移除插件；如需还原原版 `cfwdiagd.orig`，在 U 盘 `E84_MTP03_CFWDIAG/` 下创建空文件 `rollback` 后重新插盘。

## 目录结构与构建说明

| 路径 | 内容 |
| --- | --- |
| `deploy/usb_pack/` | 即拷即用 FAT32 U 盘根目录（`copie_scr.sh`、`E84_MTP03_CFWDIAG/`、`plugins/e84-sport/` `v3.3.0`、`CFW/`、`E84ROLLBACK/`、`USB_DEPLOY_MANUAL.md`、`SHA256SUMS`） |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`、`src/build_usb_cfwdiag.py`、`receipts/`（`DONE`、`install.log`、`e84_matrix_v2.log`、`e84_matrix_v3.csv`、`e84_dme_probe.log`） |
| `docs/` | `E84_SIGNAL_MAPPING.md`、`e84_signal_mapping.json` 及 `assets/`（6 套主题 QEMU 预览图、验证汇总图与实车动图） |
| `LICENSE` | `MITNC-1.1`（MIT + No Capture 许可，`LicenseRef-MITNC-1.1`） |

- `deploy/usb_pack/plugins/e84-sport/` 仅含预编译 SH-4 `app.so`、`plugin.ini` 与 `receipt.json`，其可复现 C 源码维护于 `DEV` 分支（`instrument/cfw_sport_v3/`）。

## 文档导航

- [信号 Mapping（MD）](docs/E84_SIGNAL_MAPPING.md) · [信号 Mapping（JSON）](docs/e84_signal_mapping.json)
- [U 盘部署与回滚手册](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` 源码与实车回执](integration/e84-mtp03-cfwdiag/README.md)

## 安全声明

仅允许只读诊断服务（`1A/21/22`，由 `sdata_diag_allowed()` 约束）；严禁 ECU 写入、`0x14` 清码与 `22F190` VIN 读取。

## 开源协议

本项目采用 **[MIT + No Capture License（`MITNC-1.1`）](LICENSE)**（`SPDX-License-Identifier: LicenseRef-MITNC-1.1`，上游协议文本：[`the-shop/mitnc`](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)）。**这里的 `NC` 指 No Capture（非“非商业”）**：除第 2 条定义的受排除主体（使用公开作品训练通用 AI 模型、同时对公众施加不对称研究限制或 VIP 门槛的实体及其受控集团，同时保留包括 EU Directive 2019/790 Art. 4(3) 在内的文本与数据挖掘权利）外，其余个人与企业均享有自由使用、修改、分发及商用权利。*说明：`MITNC-1.1` 属于 source-available（源码可用）协议，并非 OSI 认证的标准开源协议；[CFW](https://github.com/josemalm32/cic-plugin-framework) 与 LVGL 等第三方组件仍遵循各自上游协议；实车使用风险自负。*
