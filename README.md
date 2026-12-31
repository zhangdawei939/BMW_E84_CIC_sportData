# BMW E84 CIC Sport Data

**English** | [简体中文](#简体中文)

Read-only sport telemetry stack for **BMW E84 X1 N20 (`CIC HIGH B1203-490-1143A Build 72`, QNX 6.3.2 / Renesas SH7785)** running on **[CFW 0.12.0](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)** (LVGL 8.3), native QNX **`mtp03`** diagnostics (`cfwdiagd_mtp03`), Build 72 read-only passive telemetry (`0x228` gear, `0x500` G-force, NDR wheel pulses), and the **`E84 Sport v3.5.0`** UI plugin.

![Vehicle](https://img.shields.io/badge/Vehicle-BMW%20E84%20X1%20N20%20(MEVD17.2.4%20%2F%208HP45)-1f6feb)
![Headunit](https://img.shields.io/badge/Headunit-CIC%20HIGH%20Build%2072%20(QNX%206.3.2%20SH--4)-334155)
![Runtime](https://img.shields.io/badge/Base-CFW%200.12.0%20%2F%20LVGL%208.3-2ea043)
![Safety](https://img.shields.io/badge/Diagnostics-Read--Only%201A%2F21%2F22%20%7C%20Zero%20NOR-dc2626)
[![License: MITNC-1.1](https://img.shields.io/badge/License-MITNC--1.1-red.svg)](LICENSE)

---

## Live Preview (`E84 Sport v3.5.0` — 6 Refined Themes, Host C99 Render w/ Real `s01` G-Force Trail)

![E84 Sport v3.5.0 — 6 Refined Themes (Real s01 0x500 G-Force Trail)](docs/assets/e84_sport_v35_6themes_sheet.png)

| # | Theme | Refined Layout (All Steering / Brake / Pedal Widgets Removed) | Individual `1280×480` Render |
| :---: | --- | --- | --- |
| 1/6 | **#10 Nissan GT-R R35 MFD v2 Flat** (default) | Restored multi-band temp bars (`WATER`/`OIL`/`INTAKE` w/ warn/hot), `PRESSURE` (`BAROMETRIC mbar` + `PEAK BOOST bar`), `ENGINE` RPM dial + big `TORQUE Nm` + red-bordered `GEAR`, concentric `BOOST / BAR` scale + cyan `0.6 G` ball | [`normal`](docs/assets/theme_0.png) · [`parked P`](docs/assets/theme_0_pn.png) · [`warn/hot`](docs/assets/theme_0_alarm.png) |
| 2/6 | **#09 McLaren 720S** | Top 34-cell orange RPM strip, left 3 segmented temp bars, orange-bordered `GEAR` + `SPEED`, big `TORQUE` + upward segmented orange `BOOST` arc, right orange `0.6 G` ball | [`theme_1.png`](docs/assets/theme_1.png) |
| 3/6 | **#06 Porsche 992 GT3 Boost** (sole center dial) | Hero tach dial (throttle arc removed) + yellow-bordered `GEAR` + `SPEED`, right-side `BOOST BAR` arc, left 3 temp bars, right `TORQUE` + yellow `0.6 G` ball | [`theme_2.png`](docs/assets/theme_2.png) |
| 4/6 | **#07 Audi RS Runway HUD** | Left 3 temp bars, center runway (`0..7000 RPM` calibrated) with only `GEAR` & `SPEED`, boost removed, right `TORQUE` + cyan corner-reticle `0.6 G` ball | [`normal`](docs/assets/theme_3.png) · [`redline`](docs/assets/theme_3_alarm.png) |
| 5/6 | **#16 BMW iD8.5 M Live** | 3-card layout: `THERMAL HEALTH` (+ M stripes), `ENGINE` (28-seg LED RPM bar + `SPEED` + cyan `GEAR` + scrolling `BOOST HISTORY` trace), right `TORQUE` + cyan `0.6 G` ball | [`theme_4.png`](docs/assets/theme_4.png) |
| 6/6 | **#17 Ferrari 296 Corsa** | Top 7-block curved yellow RPM tach, subtle blueprint grid, left `TEMPERATURES`, center-left yellow `0.6 G` ball, center wing-bracketed `GEAR` + `SPEED`, right `TORQUE` + round mechanical `BOOST` dial | [`theme_5.png`](docs/assets/theme_5.png) |

Verification sheet (parked `P` via `0x228`, `#10` thermal warn/hot blocks + peak `1.42 bar`, `#07` redline shift-flash, empty `--` fallback): [`e84_sport_v35_verify_sheet.png`](docs/assets/e84_sport_v35_verify_sheet.png)

> Rendered using the exact C99 `f1_host_gfx_fast.c` + `theme_*.c` renderer with real `s01` capture G-force trail (`409000..412680 ms`, `4850 RPM / 258 Nm / 118 km/h / 4 / 0.92 bar / peak 1.24 bar / 1013 mbar / OIL 102°C / CLT 90°C / IAT 28°C`).

### What's New in `v3.5.0`

- **Passive telemetry integration (zero diagnostic bus cost, Build 72 read-only `/proc/<pid>/as` + `/dev/ndr`)**:
  - **Gear (`CPxy 0x228 CGearBox`)**: Background reader polls every `~40 ms`, displaying **`P / R / N / 1–8`** (real-car `s01` confirmed no `D/DS/M` mode bit exists; no fake prefix is drawn). Skips `EGS 18:210A` and `DME 12:225881` while fresh (`<= 250 ms`), automatically falling back to diagnostics (`PN / R / 1–8`) if lost.
  - **G-force (`CPxy 0x500 CAccelerationVehicle`)**: Reuses the same `/proc/<pid>/as` fd (`12`-bit signed `× 0.025 m/s²` converted to `mg` with pure integer math, error `< 0.02%`), 24-sample faded trail + `600 ms` expiry, driving the `0.6 G` inertial ball across all 6 themes. Verified across all `27,580` `s01` rows (`27,578` valid, `lon -530..+280 mg`, `lat -265..+311 mg`).
  - **Wheel-pulse speed assist (`/dev/ndr/name/sensor/WheelCounter/AllWheels`)**: `~300 ms` trailing window estimates `~10 Hz` speed corroborated against `CFW:231`, automatically deferring to `CFW:231` below `5 km/h`, when stale, or if delta exceeds `10 km/h`.
- **Faster MTP03 polling (`Q_PEDAL` & `Q_DSC` dropped)**:
  - Removed `12:22480B` (pedal) and `29:2102` (steering/brake); with passive gear active, driving rounds execute only `12:224000` (RPM/Torque/CLT/IAT) and `12:224205` (Boost/MAP) — **`202` requests per `100` rounds** (`-33.3%` bus load).
  - Empirical `s01` latency model (`POLL_GAP_MS=15 ms`): **`5.62–5.99 Hz → 7.87–8.33 Hz` steady (`+39%–40%`)**, **`3.78 Hz → 5.13 Hz` incl. ~6% timeouts (`+35.7%`)**.
- **6 Refined C99 themes + audit fixes**:
  - Removed steering/brake/throttle widgets across all 6 themes; restored GT-R multi-band temperature bars and concentric `BOOST`/`G-FORCE` dial (widened `BST_R=154 / GBL_R=78` + circular dirty-rect restore so axis labels and peak triangle never collide or clip).
  - Calibrated Audi RS runway RPM scale (`8000u → 7000u`), fixed GT3 invalid-RPM needle park & gear-box overlap redraw, added `72I` font fallback for 2-char `PN`, eliminated single-sample passive disconnect/flicker, made `g_seq` monotonic across `passive_reset()`, and unified `app_tick()` lock snapshot + symmetric negative-torque rounding.

### Real-Car Demo GIF (Original CIC on Retrofitted Android Screen)

![Real BMW E84 CIC theme cycling on a retrofitted Android screen (v3.0.0 GIF)](docs/assets/real_car_cic_android_themes_v3_0_0.gif)

> **Note:** Captured on the actual BMW E84 X1 with an aftermarket Android screen retaining the **original CIC head unit** (`640×276`, 188 frames, `23.5 s`, `4.9 MiB`). Shows live theme switching on the earlier **`v3.0.0`** build. Current PRD `v3.5.0` uses the 6 refined themes above with passive `0x228`/`0x500`/wheel telemetry; a `v3.5.0` real-car capture will be added after road validation.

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
    UI["E84 Sport v3.5.0 (app.so, 320,668 B)<br/>VehicleInformation · 6 Refined C99 Themes"] -->|"0xFFRRGGBB Direct<br/>LVGL 8.3 (15.15 Hz)"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>Read-only sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 (RPM/TRQ/Boost/CLT/IAT/OIL)<br/>Fallback: EGS 0x18"]
    APP -.->|"Passive push / RO mem (0 bus cost)"| PUSH["CFW:231 Speed · NDR Wheel ~10Hz<br/>CPxy 0x228 Gear · CPxy 0x500 G-Force"]
```

## Verification Status

| Component | Status | Evidence |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD deployment** | **Verified on real car** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE) (`OK`) and [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log) (`BACKUP_EXISTS=.../cfwdiagd.orig`, `SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`, `MV_RC=0`, `INSTALLED_OK`) |
| **ECU & passive signal mapping** | **Verified on real car** | `e84_matrix_v2.log` (`1,660` lines), `e84_matrix_v3.csv` (`671` rows, `0/669` negative boost on N20 Valvetronic, ZF 8HP45 G1–G8 ratio match `-0.6% ~ +1.7%`), and `s01` passive capture (`27,580` `HmiMain` samples @ `40.53 Hz`, `0x228` `280/280` match, `0x500` `27,578/27,580` valid @ `9.10 Hz`, NDR wheel `9.99 Hz`) |
| **`plugins/e84-sport` v3.5.0** | **Verified in Host ASan/UBSan/`gcov` + QEMU SH-4 QNX 6.3.2** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json): `app.so` (`320,668 B`, SHA-256 `27da3a72...`, `fpchg=0`, zero `DT_NEEDED`, sole export `cfw_app_query`). ASan+UBSan 0 errors; `gcov`: `app_e84_sport_v3.c` `99.47%` lines / `99.40%` branches, `sport_passive.h` `100%`, all 6 themes `100%`. QEMU SH-4: `CFW_HOST_EXIT=0`, `REPLAY_EXIT=0`, `PERF_EXIT=0`; Build 72 `/proc/<pid>/as` `0.57 ms/cycle` (`1,754 Hz` cap), themes `bake 58–126 ms`, steady `tick 0–2 ms` avg (`2–4 ms` max). **Real-car road validation of `v3.5.0` pending** |
| **Blank-unit install with `deploy/usb_pack/`** | **Requires CFW 0.12.0 prerequisite** | Install official `CFW-0.12.0-usb.zip` first (see [Prerequisites](#prerequisites-required-framework)) |

## Signal Map Summary (`docs/e84_signal_mapping.json`)

| Tier | Source / Request | Signals (`v3.5.0` usage) |
| --- | --- | --- |
| **Passive / RO mem** (`0` bus cost) | `CPxy 0x228`, `CPxy 0x500`, `CFW:231`, `NDR wheel` | `gear` (`P/R/N/1–8`), `lon/lat G` (`0.6 G` ball + 24-pt trail), `speed_kmh` (`CFW:231` + `~10 Hz` wheel pulse assist) |
| **Every cycle** | DME `12:224000` (43 B) | `rpm`, `torque_nm`, `iat_c`, `coolant_c` |
| **Every cycle** | DME `12:224205` | `map_mbar` (`500–3500 mbar` validated) → pure positive boost `0.00–1.50 bar` (`max(0, MAP − BARO)`, red `≥ 1.10`) |
| **Aux fallback only** | `EGS 18:210A`, `DME 12:225881` (`< 2 km/h`, `250 ms`) | Used only when passive `0x228` is unavailable/stale (`> 250 ms`); displays `PN / R / 1–8` |
| **Slow throttled** | `12:224402` (`10 s`) · `12:224201` (`600 s`, startup gate) | `oil_c`, `baro_mbar` (`700–1150 mbar`) |

## Known Real-Car Constraints

1. **No `D / DS / M` mode flag on any verified source**: Real-car `s01` confirmed `CPxy 0x228` (`01/02/03/05..0C`), `EGS 18:210A`, `DME 12:225881`, and `NDR rev` carry no selector-mode bit; forward gears display `1–8` without a misleading `D`/`M` prefix.
2. **EGS `0x18` rejects UDS `22 xxxx`** (`NRC 0x12`): fallback uses KWP `18:21xx`.
3. **N20 Valvetronic MAP reads positive gauge pressure only**: `0/669` samples were negative in `e84_matrix_v3.csv`, so the boost scale is `0.00–1.50 bar`.
4. **`cfwdiagd_mtp03` has no server-side `max_age` cache**: `v3.5.0` enforces app-side intervals, `15 ms` gap, `600 ms` timeout, per-request backoff (`1.5 s → 3 s` at `>= 5/8` fails), and `8s/15s/20s` stale windows.
5. **SH-4 plugin toolchain**: Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` with `-Os -fPIC` drops `static` flag checks. Compile CFW `app.so` with `qnx6-sh4-gcc 13.5.0` or GCC 14+, keeping `fpchg == 0`.
6. **Minimal QNX 6.3.2 shell lacks `wc` / `tr`**: USB scripts use pure `ksh` and `ls -l` field 5.
7. **DME `MEVD17.2.4` rejects multi-DID `0x22` and dynamic DID `0x2C`** (`NRC 0x12`, see [e84_dme_probe.log](integration/e84-mtp03-cfwdiag/receipts/e84_dme_probe.log)).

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
| `deploy/usb_pack/` | Ready-to-copy FAT32 USB root (`copie_scr.sh`, `E84_MTP03_CFWDIAG/`, `plugins/e84-sport/` `v3.5.0`, `CFW/`, `E84ROLLBACK/`, `USB_DEPLOY_MANUAL.md`, `SHA256SUMS`) |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`, `src/build_usb_cfwdiag.py`, `receipts/` (`DONE`, `install.log`, `e84_matrix_v2.log`, `e84_matrix_v3.csv`, `e84_dme_probe.log`) |
| `docs/` | `E84_SIGNAL_MAPPING.md`, `e84_signal_mapping.json`, and `assets/` (6-theme `v3.5.0` previews + verification sheet + individual renders + real-car GIF) |
| `LICENSE` | `MITNC-1.1` (MIT + No Capture License, `LicenseRef-MITNC-1.1`) |

- `deploy/usb_pack/plugins/e84-sport/` ships prebuilt SH-4 `app.so`, `plugin.ini`, and `receipt.json`; its reproducible C source and unit tests are maintained on the `DEV` branch (`instrument/cfw_sport_v3/`, `instrument/themes/`, `instrument/tests/`).

## Documentation

- [Signal Mapping (MD)](docs/E84_SIGNAL_MAPPING.md) · [Signal Mapping (JSON)](docs/e84_signal_mapping.json)
- [Passive Channels & Real-Car `s01` Findings (MD)](docs/E84_PASSIVE_CHANNELS.md)
- [USB Deployment & Rollback Manual](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` Source & Receipts](integration/e84-mtp03-cfwdiag/README.md)

## Safety

Only read-only diagnostic services (`1A/21/22`) are allowed (`sdata_diag_allowed()`). Passive Build 72 reads use read-only `/proc/<pid>/as` with strict identity/vtable/FktID/conn-state guards. No ECU writes, no `0x14` DTC clear, and no `22F190` VIN read.

## License

Licensed under the **[MIT + No Capture License (`MITNC-1.1`)](LICENSE)** (`SPDX-License-Identifier: LicenseRef-MITNC-1.1`, upstream: [`the-shop/mitnc`](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)). **`NC` means No Capture — NOT Non-Commercial**: use, modification, distribution, and commercial use are free for everyone except an Excluded Party as defined in Section 2 (entities whose Controlled Group trains general-purpose AI models on public works while imposing asymmetric research restrictions or VIP gating, with TDM rights reserved including EU Directive 2019/790 Art. 4(3)). `MITNC-1.1` is a source-available license (not OSI Open Source). Third-party components such as [CFW](https://github.com/josemalm32/cic-plugin-framework) and LVGL remain under their own upstream licenses. Use on real vehicles is strictly at your own risk.

---

# 简体中文

[English](#bmw-e84-cic-sport-data) | **简体中文**

面向 **BMW E84 X1 N20（`CIC HIGH B1203-490-1143A Build 72`，QNX 6.3.2 / Renesas SH7785）** 的只读运动遥测方案：基于 **[CFW 0.12.0](https://github.com/josemalm32/cic-plugin-framework/releases/tag/v0.12.0)**（LVGL 8.3）、原生 QNX **`mtp03`** 诊断守护进程（`cfwdiagd_mtp03`）、Build 72 被动只读通道（`0x228` 挡位、`0x500` G 力、NDR 轮脉冲）与 **`E84 Sport v3.5.0`** 仪表插件。

## 效果示意图（`E84 Sport v3.5.0` — 6 套精简主题，主机 C99 渲染含实车 `s01` G 力轨迹）

![E84 Sport v3.5.0 — 6 套精简主题（实车 s01 0x500 G 力轨迹）](docs/assets/e84_sport_v35_6themes_sheet.png)

| 序号 | 主题 | 精简布局（全部取消方向盘 / 刹车 / 油门踏板） | `1280×480` 单图 |
| :---: | --- | --- | --- |
| 1/6 | **#10 Nissan GT-R R35 MFD v2 扁平版**（默认） | 恢复原版多区间温度条（WATER/OIL/INTAKE 含告警/高温底块），左下改为气压与增压峰值，中间 RPM 表盘 + 大字扭矩 + 红框挡位，右侧同心 `BOOST / BAR` 刻度 + 青色 `0.6 G` 球 | [`常规`](docs/assets/theme_0.png) · [`驻车 P`](docs/assets/theme_0_pn.png) · [`告警/高温`](docs/assets/theme_0_alarm.png) |
| 2/6 | **#09 McLaren 720S** | 顶部 34 格橙色转速条，左侧仅 3 条分段温度条，橙框挡位 + 车速，大字扭矩 + 向上分段橙色增压弧，右侧橙色 `0.6 G` 球 | [`theme_1.png`](docs/assets/theme_1.png) |
| 3/6 | **#06 Porsche 992 GT3 Boost**（唯一保留中间大圆表） | 中央大圆表（取消油门弧）+ 黄框挡位 + 车速，右侧增压弧，左 3 条温度条，右扭矩 + 黄色 `0.6 G` 球 | [`theme_2.png`](docs/assets/theme_2.png) |
| 4/6 | **#07 Audi RS Runway HUD** | 左 3 条温度条，中央跑道（`0..7000 RPM` 校准）仅留挡位与车速，取消增压，右扭矩 + 青色角标 `0.6 G` 球 | [`常规`](docs/assets/theme_3.png) · [`红线闪烁`](docs/assets/theme_3_alarm.png) |
| 5/6 | **#16 BMW iD8.5 M Live** | 三卡片布局：`THERMAL HEALTH`（含 M 条纹）、`ENGINE`（28 段 LED 转速灯条 + 车速 + 青框挡位 + 增压历史曲线）、右上独立扭矩 + 青色 `0.6 G` 球 | [`theme_4.png`](docs/assets/theme_4.png) |
| 6/6 | **#17 Ferrari 296 Corsa** | 顶部 7 段弯弧黄转速表、底纹网格、左温度区、中左黄色 `0.6 G` 球、中央翼框挡位 + 车速、右扭矩 + 机械风格圆形增压表 | [`theme_5.png`](docs/assets/theme_5.png) |

验证汇总图（`0x228` 驻车 `P`、`#10` 告警/高温底块 + 峰值 `1.42 bar`、`#07` 红线闪烁、全空 `--` 回退）：[`e84_sport_v35_verify_sheet.png`](docs/assets/e84_sport_v35_verify_sheet.png)

### `v3.5.0` 主要更新

- **被动数据源接入（零诊断总线耗时，Build 72 只读 `/proc/<pid>/as` + `/dev/ndr`）**：
  - **挡位 `CPxy 0x228 CGearBox`**：后台线程每 ~40 ms 轮询，显示 **`P / R / N / 1–8`**（实车 `s01` 确认无 `D/DS/M` 模式位，不伪造前缀）；有效期内（`<= 250 ms`）跳过 `EGS 18:210A` 与 `DME 12:225881`，失联自动回退诊断源（`PN / R / 1–8`）。
  - **G 力 `CPxy 0x500 CAccelerationVehicle`**：复用同一 `/proc/<pid>/as` 句柄，12 位有符号 × `0.025 m/s²` 纯整数转 `mg`（误差 `< 0.02%`），24 点渐隐轨迹 + `600 ms` 过期，驱动六套主题 `0.6 G` 惯性球。已全量回放 `s01` `27,580` 条原始载荷（`27,578` 有效，`lon -530..+280 mg`、`lat -265..+311 mg`）。
  - **轮脉冲车速 `/dev/ndr/name/sensor/WheelCounter/AllWheels`**：~300 ms 窗口提供 `~10 Hz` 车速估计，经 `CFW:231` 交叉校验；低于 `5 km/h`、超时或偏差 `> 10 km/h` 时退回 `CFW:231`。
- **主动 MTP03 提速（已移除 `Q_PEDAL` 与 `Q_DSC`）**：
  - 删除 `12:22480B`（油门踏板）与 `29:2102`（方向盘/刹车）；被动挡位生效时每轮仅查 `12:224000` 与 `12:224205`，每 100 轮总请求 **`202` 次（-33.3%）**。
  - 按实车 `s01` 延迟建模（`POLL_GAP_MS=15 ms`）：稳态刷新率 **`5.62–5.99 Hz → 7.87–8.33 Hz`（+39%–40%）**，含 ~6% 超时 **`3.78 Hz → 5.13 Hz`（+35.7%）**。
- **六套主题精简与逻辑走查修复**：
  - 全主题移除方向盘/刹车/踏板组件；GT-R 放大 `BST_R=154 / GBL_R=78` 且 G 力球改为圆形背景恢复，杜绝 `L/.25`、`R/1.25`、`+/.75` 碰撞与峰值三角擦伤；Audi RS 跑道量程修正为 `7000 RPM`；修复 GT3 失针滞留与挡位框擦伤、补 `PN` 72I 字号降级、消除被动通道单帧误断连与 `g_seq` 归零撞号、合并 `app_tick()` 单锁拷贝并修正负扭矩对称舍入。

### 实车刷写效果 GIF（改安卓大屏，保留原厂 CIC 主机）

![BMW E84 原厂 CIC 实车切主题动图（安卓大屏显示，v3.0.0 GIF）](docs/assets/real_car_cic_android_themes_v3_0_0.gif)

> **说明：** 实车改装了安卓大屏，但**保留了原厂 BMW CIC 主机**，图为原厂 CIC 通道实机刷写与主题切换动图（`640×276`，188 帧，`23.5 s`，`4.9 MiB`）。本图拍于早期 **`v3.0.0`** 版本。当前 PRD `v3.5.0` 已升级为上方 6 套精简主题 + 被动 `0x228`/`0x500`/轮脉冲数据源，待上车实测后再补充对应实拍。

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
    UI["E84 Sport v3.5.0 (app.so, 320,668 B)<br/>车辆信息 · 6 套精简 C99 主题"] -->|"0xFFRRGGBB 直绘<br/>LVGL 8.3 (15.15 Hz)"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>只读白名单 sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 (RPM/扭矩/增压/温/油)<br/>回退: EGS 0x18"]
    APP -.->|"被动推送/只读内存 (0 总线耗时)"| PUSH["CFW:231 车速 · NDR 轮脉冲 ~10Hz<br/>CPxy 0x228 挡位 · CPxy 0x500 G 力"]
```

## 验证状态

| 组件 | 状态 | 依据 |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD 部署** | **实车已验证** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE)（`OK`）与 [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log)（`BACKUP_EXISTS=.../cfwdiagd.orig`、`SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`、`MV_RC=0`、`INSTALLED_OK`） |
| **ECU 与被动信号采集标定** | **实车已验证** | `e84_matrix_v2.log`（`1,660` 行）、`e84_matrix_v3.csv`（`671` 行，N20 Valvetronic 增压 `0/669` 负压样本，ZF 8HP45 G1–G8 齿比误差 `-0.6% ~ +1.7%`）及 `s01` 被动采集（`27,580` 次 `HmiMain` 采样 @ `40.53 Hz`，`0x228` `280/280` 一致，`0x500` `27,578/27,580` 有效 @ `9.10 Hz`，NDR 轮脉冲 `9.99 Hz`） |
| **`plugins/e84-sport` v3.5.0** | **主机 ASan/UBSan/`gcov` + QEMU SH-4 QNX 6.3.2 已验证** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json)：`app.so`（`320,668 B`，SHA-256 `27da3a72...`，`fpchg=0`，零 `DT_NEEDED`，唯一导出 `cfw_app_query`）。ASan+UBSan 0 错误；`gcov` 行覆盖 `app_e84_sport_v3.c` `99.47%`（分支 `99.40%`）、`sport_passive.h` `100%`、6 套主题 `100%`。QEMU SH-4：`CFW_HOST_EXIT=0`、`REPLAY_EXIT=0`、`PERF_EXIT=0`；实 `HmiMain` `/proc/<pid>/as` `0.57 ms/轮`（理论 `1,754 Hz`），6 主题 `bake 58–126 ms`、稳态 `tick 0–2 ms`（峰值 `2–4 ms`）。**`v3.5.0` 真车路试待验证** |
| **空白车机使用 `deploy/usb_pack/`** | **需前置 CFW 0.12.0** | 请先安装官方 `CFW-0.12.0-usb.zip`（见 [前置框架与环境](#前置框架与环境必装)） |

## 信号 Mapping 概览（`docs/e84_signal_mapping.json`）

| 分层 | ECU / 请求 | 信号（`v3.5.0` 使用口径） |
| --- | --- | --- |
| **被动推送 / 只读内存**（`0` 耗时） | `CPxy 0x228`、`CPxy 0x500`、`CFW:231`、`NDR wheel` | `gear`（`P/R/N/1–8`）、前后/左右 G 力（`0.6 G` 球 + 24 点轨迹）、`speed_kmh`（`CFW:231` + `~10 Hz` 轮脉冲辅助） |
| **每轮必采** | DME `12:224000`（43 B） | `rpm`、`torque_nm`、`iat_c`、`coolant_c` |
| **每轮必采** | DME `12:224205` | `map_mbar`（`500–3500 mbar` 校验）→ 纯正压 `0.00–1.50 bar`（`max(0, MAP − BARO)`，红区 `≥ 1.10`） |
| **仅回退使用** | `EGS 18:210A`、`DME 12:225881`（`< 2 km/h`、`250 ms`） | 仅在 `0x228` 不可用/超时（`> 250 ms`）时启用，显示 `PN / R / 1–8` |
| **低频节流** | `12:224402`（`10 s`）· `12:224201`（`600 s`，首采门禁） | `oil_c`、`baro_mbar`（`700–1150 mbar`） |

## 实车约束

1. **已验证通道无 `D / DS / M` 模式位**：实车 `s01` 确认 `CPxy 0x228`（`01/02/03/05..0C`）、`EGS 18:210A`、`DME 12:225881` 与 `NDR rev` 均无模式标志，前进挡保持显示 `1–8` 不伪造 `D`/`M` 前缀。
2. **EGS `0x18` 不支持 UDS `22 xxxx`**（`NRC 0x12`）：回退使用 KWP `18:21xx`。
3. **N20 Valvetronic 进气压力传感仅测正表压**：`e84_matrix_v3.csv` 中 `0/669` 样本为负压，增压表统一为 `0.00–1.50 bar`。
4. **`cfwdiagd_mtp03` 无服务端 `max_age` 缓存**：`v3.5.0` 在应用层实现节流、`15 ms` 间隙、`600 ms` 超时、独立退避（`1.5s → 3s`）及 `8s/15s/20s` 保质期。
5. **SH-4 插件编译器**：Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` 在 `-Os -fPIC` 下会错误优化 `static` 标志检查。编译 CFW `app.so` 须使用 `qnx6-sh4-gcc 13.5.0` 或 GCC 14+，且保持 `fpchg == 0`。
6. **QNX 6.3.2 极简环境无 `wc` / `tr`**：U 盘脚本使用纯 `ksh` 与 `ls -l` 第 5 列校验文件大小。
7. **DME `MEVD17.2.4` 不支持多 DID `0x22` 合并读与 `0x2C` 动态 DID**（`NRC 0x12`，见 [e84_dme_probe.log](integration/e84-mtp03-cfwdiag/receipts/e84_dme_probe.log)）。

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
| `deploy/usb_pack/` | 即拷即用 FAT32 U 盘根目录（`copie_scr.sh`、`E84_MTP03_CFWDIAG/`、`plugins/e84-sport/` `v3.5.0`、`CFW/`、`E84ROLLBACK/`、`USB_DEPLOY_MANUAL.md`、`SHA256SUMS`） |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`、`src/build_usb_cfwdiag.py`、`receipts/`（`DONE`、`install.log`、`e84_matrix_v2.log`、`e84_matrix_v3.csv`、`e84_dme_probe.log`） |
| `docs/` | `E84_SIGNAL_MAPPING.md`、`e84_signal_mapping.json` 及 `assets/`（6 套主题 `v3.5.0` 预览图、验证汇总图、单图及实车动图） |
| `LICENSE` | `MITNC-1.1`（MIT + No Capture 许可，`LicenseRef-MITNC-1.1`） |

- `deploy/usb_pack/plugins/e84-sport/` 仅含预编译 SH-4 `app.so`、`plugin.ini` 与 `receipt.json`，其可复现 C 源码与单测维护于 `DEV` 分支（`instrument/cfw_sport_v3/`、`instrument/themes/`、`instrument/tests/`）。

## 文档导航

- [信号 Mapping（MD）](docs/E84_SIGNAL_MAPPING.md) · [信号 Mapping（JSON）](docs/e84_signal_mapping.json)
- [被动通道实测结论与语义说明（`s01`）](docs/E84_PASSIVE_CHANNELS.md)
- [U 盘部署与回滚手册](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` 源码与实车回执](integration/e84-mtp03-cfwdiag/README.md)

## 安全声明

仅允许只读诊断服务（`1A/21/22`，由 `sdata_diag_allowed()` 约束）；Build 72 被动内存读取走只读 `/proc/<pid>/as` 并严格校验身份特征、vtable、FktID 与连接状态；严禁 ECU 写入、`0x14` 清码与 `22F190` VIN 读取。

## 开源协议

本项目采用 **[MIT + No Capture License（`MITNC-1.1`）](LICENSE)**（`SPDX-License-Identifier: LicenseRef-MITNC-1.1`，上游协议文本：[`the-shop/mitnc`](https://github.com/the-shop/mitnc/blob/v1.1/LICENSE)）。**这里的 `NC` 指 No Capture（非“非商业”）**：除第 2 条定义的受排除主体（使用公开作品训练通用 AI 模型、同时对公众施加不对称研究限制或 VIP 门槛的实体及其受控集团，同时保留包括 EU Directive 2019/790 Art. 4(3) 在内的文本与数据挖掘权利）外，其余个人与企业均享有自由使用、修改、分发及商用权利。*说明：`MITNC-1.1` 属于 source-available（源码可用）协议，并非 OSI 认证的标准开源协议；[CFW](https://github.com/josemalm32/cic-plugin-framework) 与 LVGL 等第三方组件仍遵循各自上游协议；实车使用风险自负。*
