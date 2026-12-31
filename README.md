# BMW E84 CIC Sport Data

**English** | [简体中文](#简体中文)

Real-car-grounded sport telemetry stack for **BMW E84 X1 N20 (`CIC HIGH B1203-490-1143A Build 72`, QNX 6.3.2 / Renesas SH7785)** built on **CFW 0.12.0** + native QNX **`mtp03`** read-only diagnostics (`cfwdiagd_mtp03`) + **`E84 Sport v2.0.0`** (9 lazy-loaded themes).

![Vehicle](https://img.shields.io/badge/Vehicle-BMW%20E84%20X1%20N20%20(MEVD17.2.4%20%2F%208HP45)-1f6feb)
![Headunit](https://img.shields.io/badge/Headunit-CIC%20HIGH%20Build%2072%20(QNX%206.3.2%20SH--4)-334155)
![Runtime](https://img.shields.io/badge/Base-CFW%200.12.0%20%2F%20LVGL%208.3-2ea043)
![Safety](https://img.shields.io/badge/Diagnostics-Read--Only%201A%2F21%2F22%20%7C%20Zero%20NOR-dc2626)

---

## Real-Car Baseline Architecture

Stock CFW `cfwdiagd` (`18,296 B`) only connects to TCP `127.0.0.1:10200` (MOIP 1.2), which does not exist on E84 Build 72 (`TCP_10200_LISTENING=0`). This baseline keeps **CFW 0.12.0** intact and replaces only `/mnt/hbdebug/cicfw/cfwdiagd` on HDD with **`cfwdiagd_mtp03`** (`27,888 B`), talking directly to native QNX IPC `/dev/name/local/mtp03-{in,out}`.

```mermaid
flowchart LR
    UI["E84 Sport v2.0.0 (app.so, 41,992 B)<br/>VehicleInformation · 9 Lazy Themes"] -->|"LVGL 8.3"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>Read-only sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29 · KOMBI 0x60"]
    APP -.->|"Passive push (0 bus cost)"| PUSH["CFW:231 Speed · CFW:234 Accel"]
```

## E84 Sport v3.5.0 — 6× Refined C99 Themes & Passive Telemetry (Host Render + QEMU SH-4)

Reproducible source lives in [`instrument/cfw_sport_v3/`](instrument/cfw_sport_v3/) (`app_e84_sport_v3.c`, `sport_passive.h`, `sport_qnx.h`, `f1_host_gfx_fast.c`, `e84_math.c`, `app.ver`, `build_cfw_app.sh`). Built with `qnx6-sh4-gcc 13.5.0`: `320,668 B`, SHA-256 `27da3a72592c9bbc69c4cd761fe69d82ae60555a423d34d5716120a28ec84a9e`, `fpchg == 0`, zero `DT_NEEDED`, sole export `cfw_app_query`. Slot order (saved under `theme_v33`): **`1/6 #10 GT-R MFD v2 Flat` (default)** → **`2/6 #09 McLaren 720S`** → `3/6 #06 GT3 Boost` → `4/6 #07 RS Runway HUD` → `5/6 #16 BMW iD8.5 Live` → `6/6 #17 Ferrari 296 Corsa`. All 6 themes drop steering/brake/pedal widgets and add a live `0.6 G` inertial ball driven by passive `CPxy 0x500` (`27,578/27,580` valid on `s01`). Passive `CPxy 0x228` supplies `P/R/N/1–8` gear (skipping `18:210A`/`12:225881` when fresh `<= 250 ms`), NDR wheel pulses assist `CFW:231` speed (`~10 Hz`), and `Q_PEDAL`/`Q_DSC` are dropped (`202` req / `100` rounds, `7.87–8.33 Hz` empirical steady rate).

![E84 Sport v3.5.0 — 6× Refined C99 Themes (Real s01 0x500 G-Force Trail)](instrument/cfw_sport_v3/previews/e84_sport_v35_6themes_sheet.png)

Individual `1280×480` renders: [`#10 GT-R MFD v2 Flat (default)`](instrument/cfw_sport_v3/previews/theme_0.png) · [`#10 parked P`](instrument/cfw_sport_v3/previews/theme_0_pn.png) · [`#10 warn/hot`](instrument/cfw_sport_v3/previews/theme_0_alarm.png) · [`#09 McLaren 720S`](instrument/cfw_sport_v3/previews/theme_1.png) · [`#06 GT3 Boost`](instrument/cfw_sport_v3/previews/theme_2.png) · [`#07 RS Runway HUD`](instrument/cfw_sport_v3/previews/theme_3.png) · [`#07 redline`](instrument/cfw_sport_v3/previews/theme_3_alarm.png) · [`#16 BMW iD8.5 Live`](instrument/cfw_sport_v3/previews/theme_4.png) · [`#17 Ferrari 296 Corsa`](instrument/cfw_sport_v3/previews/theme_5.png) · [`v3.5.0 verification sheet`](instrument/cfw_sport_v3/previews/e84_sport_v35_verify_sheet.png)

## Verification Status (Fact vs. Pending)

| Component | Status | Concrete Evidence |
| --- | --- | --- |
| **Native `mtp03` diagnostic path** | **Verified on real car** | `E84_MTP03_PROBE` & `R2`: `DONE=OK`, 104 MOST registry entries, `00/60/12/18` `1A80 OK`, `TCP_10200_LISTENING=0` |
| **HDD-only `cfwdiagd_mtp03` swap** | **Verified on real car** | [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log): `DONE=OK`, `BACKUP_EXISTS=.../cfwdiagd.orig`, `SZ_SRC=27888 SZ_TMP=27888`, `MV_RC=0`, `INSTALLED_OK` |
| **Signal mapping (`e84-matrix`)** | **Verified on real car** | `v0.1.1` video + `v0.2.0` `e84_matrix_v2.log` (`1,660` lines, `244.6s`, 4 aligned videos) + `v0.3.0` `e84_matrix_v3.csv` (`671` data rows, `691.3s`, `0–76.9 km/h`, `677–3866 rpm`, ZF 8HP45 G1–G8 ratios within `-0.6% ~ +1.7%`) |
| **`plugins/e84-sport` v2.0.0** | **Verified in SH-4 QNX QEMU** | `app.so` (`41,992 B`, SHA-256 `7b9ab38a...`): 9 lazy-loaded themes + 10-query fast poll + 20 ms smoothing; real-car road validation of v2.0.0 UI is **pending** |
| **Blank-unit cold install of `deploy/usb_pack/`** | **Not yet re-tested** | `deploy/usb_pack/copie_scr.sh` is the HDD-only `cfwdiagd_mtp03` swapper (see Prerequisites below) |
| **Earlier dual-process stack (`instrument/`)** | **Host + QEMU only** | Standalone `e84_telemetry_d` + `e84_dash_ui` + 9 `.so` plugins archived in `archive/dual_process_usb_pack/`; not bound to `/dev/ipc` real K-CAN |

## Real-Car Verified Signals (`docs/e84_signal_mapping.json`)

25 machine-readable entries (`19` locked, `1` `pn_only_caps_at_6`, `1` `unit_tbd`, `1` `scale_est`, `2` `redundant`, `1` `dsc_volt_raw`)—full byte offsets and formulas in [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md):

| Tier | Source / Request | Signals (Measured Range) |
| --- | --- | --- |
| **Passive push** (`0` bus cost) | `CFW:231`, `CFW:234` | `speed_kmh` (`0.0–76.9 km/h`), `accel_long_raw` (`-118 ~ +91`, unit TBD) |
| **Fast** (`~150–250 ms`) | DME `12:224000` (43 B bundle) | `rpm` (`677–3866 rpm`), `torque_nm` (`-23.5 ~ +215.0 Nm`), `iat_c` (`15.7–33.0 °C`), `coolant_c` (`71.2–93.7 °C`) |
| **Fast** (`~150–250 ms`) | DME `12:224600`, `12:225881` | `throttle_pct` (`0.0–86.9%`), `gear_dme` (P/N check only; caps at 6th gear) |
| **Fast** (`~150–250 ms`) | EGS `18:210A` | `gear_egs` (real 8-speed `1..8`, `0x0A=R`; ZF 8HP45 ratio match `< 1%` on G2–G7) |
| **Fast** (`~150–250 ms`) | DSC `29:2102` | `steer_deg` (`-517.9° ~ +398.5°`), `brake_raw` (`37–6972`, bar scale est.), `dsc_volt_raw` (`158–189`) |
| **Medium** (`300–500 ms`) | `12:22480B`, `12:224205`, `18:2103/04/05`, `29:2101/05` | `pedal_pct` (`0–39.6%`), `map_mbar` (`≤1344`), `egs_out_rpm`, `turbine_rpm`, 4-wheel speeds, `brake_switch`, `wheel_dir_fwd` |
| **Slow** (`3–10 s`) | `12:224402`, `12:224201`, `18:2101`, `60:2121` | `oil_c` (`63.7–89.2 °C`), `baro_mbar` (`1020–1023`), `atf_c` (`46–62 °C`), `volt_v` (`12.81–15.03 V`) |

## Known Real-Car Pitfalls
1. **EGS `0x18` rejects UDS `22 xxxx`**: `22600C/22602E/22DA2E/226000` return `NRC 0x12`; use **KWP `18:21xx`**.
2. **DME `12:225881` caps at gear 6**: G7/G8 report `6`; use **`18:210A`** for true 8-speed gear (with `12:225881 == 0` for P/N).
3. **Standard OBD `22 F4xx` / `22 F150` & KOMBI `22 xxxx` are dead (`NRC 0x12`)**: Use `12:224000` (43 B bundle) and `60:2121`.
4. **CFW plugin compiler bug**: Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` with `-Os -fPIC` drops `static` flag loads/tests (`SIGSEGV ip=0x08057454`). **Use `qnx6-sh4-gcc 13.5.0` or GCC 14+**, and keep `fpchg == 0`.
5. **Minimal QNX 6.3.2 shell lacks `wc` / `tr`**: USB scripts use pure `ksh` + `ls -l` field 5 for binary size verification.

## Quick Start — Real-Car USB Deployment (`deploy/usb_pack/`)

**Prerequisite (blank head unit):** Enable `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` and install official **CFW 0.12.0** first. Current `deploy/usb_pack/copie_scr.sh` (`3,500 B`) is the **HDD-only `cfwdiagd_mtp03` swapper** (zero NOR writes; it does **not** install CFW 0.12.0 onto a blank unit).

1. Verify checksums on your computer:
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. Copy everything inside `deploy/usb_pack/` directly to the **root of a FAT32 USB drive** (`E84_MTP03_CFWDIAG/DONE` is intentionally omitted so first insertion executes the swap).
3. Start the CIC and plug into the glovebox USB port; wait **10–15 s** for `copie_scr.sh` to replace `/mnt/hbdebug/cicfw/cfwdiagd` (`18,296 B → 27,888 B`, backing up `cfwdiagd.orig`) and write `E84_MTP03_CFWDIAG/DONE=OK`.
4. Open **Settings → CFW → Install and manage apps → + E84 Sport**, then launch **Vehicle Information → E84 Sport**.
5. **Rollback**: Remove plugin in CFW Settings, or create an empty file `E84_MTP03_CFWDIAG/rollback` on USB and re-insert to restore `cfwdiagd.orig`.

## Repository Layout & Branch Model
| Path | Purpose |
| --- | --- |
| `deploy/usb_pack/` | **PRD FAT32 USB root mirror** (`copie_scr.sh`, `E84_MTP03_CFWDIAG/`, `plugins/e84-sport/` v2.0.0, `CFW/`, `E84ROLLBACK/`, `USB_DEPLOY_MANUAL.md`, `SHA256SUMS`) |
| `integration/e84-mtp03-cfwdiag/` | `cfwdiagd_mtp03.c` source, build scripts, `sprint2.2` USB snapshot, and real-car `receipts/` (`DONE`, `install.log`, `e84_matrix_v2.log`, `e84_matrix_v3.csv`) |
| `integration/` | `e84-stage1-ui/`, `e84-passive-probe/`, `e84_ioc_capture.*`, `legacy-usb-dump/` |
| `instrument/` | Core C99 dashboard source, host VM, SH-4 theme plugins, `audit_sh4_elf.sh`, and test suites (`LC_ALL=C make verify-all test-plugins`) |
| `archive/dual_process_usb_pack/` | Archived earlier standalone dual-process SH-4 USB pack |
| `docs/` | Signal mapping, handoff, parking handoff, architecture, and artifacts docs |

| Branch | Role | Tags |
| --- | --- | --- |
| **`main`** (PRD / default) | Real-car verified baseline + `deploy/usb_pack/`; `SIM_DEMO=0` / `passive_kcan` | `archive/sprint1`, `archive/sprint2`, `archive/sprint2.2` |
| **`DEV`** | Active development (`SIM_DEMO=1` / `hybrid_uds`) + rescued `e84_moip_ro` & field-probe WIP | — |

## Documentation
- [Signal Mapping (MD)](docs/E84_SIGNAL_MAPPING.md) · [Machine-Readable JSON](docs/e84_signal_mapping.json)
- [PRD USB Deployment & Rollback Manual](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [Native `mtp03` & `cfwdiagd_mtp03` Notes](integration/e84-mtp03-cfwdiag/README.md)
- [From-Scratch E84 CIC Handoff](docs/HANDOFF.md) · [Parking Handoff](docs/E84_PARKING_HANDOFF.md)
- [Dual-Process Architecture (Legacy/Ref)](docs/architecture.md) · [Local Artifacts](docs/artifacts.md)

## Safety Notice
Only read-only diagnostic services (`1A/21/22`) are allowed—no writes, no `0x14` DTC clear, no `22F190` VIN read. OEM firmware dumps (`CICDUMP/`) and personal logs are excluded from Git. Always back up your head unit before modifying HDD files.

---

# 简体中文

[English](#bmw-e84-cic-sport-data) | **简体中文**

面向 **BMW E84 X1 N20（`CIC HIGH B1203-490-1143A Build 72`，QNX 6.3.2 / Renesas SH7785）** 的实车基线运动遥测方案：基于 **CFW 0.12.0** + 原生 QNX **`mtp03`** 只读诊断桥（`cfwdiagd_mtp03`）+ **`E84 Sport v2.0.0`**（9 套懒加载主题）。

## 实车基线架构

CFW 原版 `cfwdiagd`（`18,296 B`）仅连接 TCP `127.0.0.1:10200`（MOIP 1.2），但本车 Build 72 无 `10200` 监听（`TCP_10200_LISTENING=0`）。当前真机基线保持 **CFW 0.12.0** 不变，仅替换 HDD 上的 `/mnt/hbdebug/cicfw/cfwdiagd` 为 **`cfwdiagd_mtp03`**（`27,888 B`），直连原生 QNX IPC `/dev/name/local/mtp03-{in,out}`。

```mermaid
flowchart LR
    UI["E84 Sport v2.0.0 (app.so, 41,992 B)<br/>车辆信息 · 9 套懒加载主题"] -->|"LVGL 8.3"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>只读白名单 sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29 · KOMBI 0x60"]
    APP -.->|"被动推送 (0 总线耗时)"| PUSH["CFW:231 车速 · CFW:234 加速度"]
```

## E84 Sport v3.5.0 — 6 套精简 C99 主题与被动数据源（主机渲染 + QEMU SH-4）

可复现源码位于 [`instrument/cfw_sport_v3/`](instrument/cfw_sport_v3/)（`app_e84_sport_v3.c`、`sport_passive.h`、`sport_qnx.h`、`f1_host_gfx_fast.c`、`e84_math.c`、`app.ver`、`build_cfw_app.sh`）。由 `qnx6-sh4-gcc 13.5.0` 编译：`320,668 B`，SHA-256 `27da3a72592c9bbc69c4cd761fe69d82ae60555a423d34d5716120a28ec84a9e`，`fpchg == 0`，零 `DT_NEEDED`，唯一导出 `cfw_app_query`。主题顺序（存档键 `theme_v33`）：**`1/6 #10 GT-R MFD v2 扁平版`（默认首屏）** → **`2/6 #09 McLaren 720S`** → `3/6 #06 GT3 Boost` → `4/6 #07 RS Runway HUD` → `5/6 #16 BMW iD8.5 Live` → `6/6 #17 Ferrari 296 Corsa`。六主题全部取消方向盘/刹车/踏板，接入被动 `CPxy 0x500` `0.6 G` 惯性球（`s01` `27,578/27,580` 有效），`CPxy 0x228` 提供 `P/R/N/1–8` 挡位（有效期内跳过 `18:210A`/`12:225881`），NDR 轮脉冲辅助 `CFW:231` 车速（`~10 Hz`），已移除 `Q_PEDAL`/`Q_DSC`（每 100 轮 `202` 请求，实测模型稳态 `7.87–8.33 Hz`）。

![E84 Sport v3.5.0 — 6 套精简 C99 主题（实车 s01 0x500 G 力轨迹）](instrument/cfw_sport_v3/previews/e84_sport_v35_6themes_sheet.png)

单张 `1280×480` 原图：[`#10 GT-R MFD v2 扁平版（默认）`](instrument/cfw_sport_v3/previews/theme_0.png) · [`#10 驻车 P`](instrument/cfw_sport_v3/previews/theme_0_pn.png) · [`#10 告警/高温`](instrument/cfw_sport_v3/previews/theme_0_alarm.png) · [`#09 McLaren 720S`](instrument/cfw_sport_v3/previews/theme_1.png) · [`#06 GT3 Boost`](instrument/cfw_sport_v3/previews/theme_2.png) · [`#07 RS Runway HUD`](instrument/cfw_sport_v3/previews/theme_3.png) · [`#07 红线闪烁`](instrument/cfw_sport_v3/previews/theme_3_alarm.png) · [`#16 BMW iD8.5 Live`](instrument/cfw_sport_v3/previews/theme_4.png) · [`#17 Ferrari 296 Corsa`](instrument/cfw_sport_v3/previews/theme_5.png) · [`v3.5.0 验证汇总`](instrument/cfw_sport_v3/previews/e84_sport_v35_verify_sheet.png)

## 验证状态（事实与待测边界）

| 模块 | 状态 | 实证依据 |
| --- | --- | --- |
| **原生 `mtp03` 诊断链路** | **实车已验证** | `E84_MTP03_PROBE` 与 `R2`：`DONE=OK`、104 项 MOST 注册表、`00/60/12/18` 四路 `1A80 OK`、`TCP_10200_LISTENING=0` |
| **HDD 替换 `cfwdiagd_mtp03`** | **实车已验证** | [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log)：`DONE=OK`、`BACKUP_EXISTS=.../cfwdiagd.orig`、`SZ_SRC=27888 SZ_TMP=27888`、`MV_RC=0`、`INSTALLED_OK` |
| **信号标定（`e84-matrix`）** | **实车已验证** | `v0.1.1` 录像 + `v0.2.0` `e84_matrix_v2.log`（`1,660` 行，`244.6s`，4 段对齐视频）+ `v0.3.0` `e84_matrix_v3.csv`（`671` 条数据，`691.3s`，`0–76.9 km/h`，`677–3866 rpm`，ZF 8HP45 G1–G8 齿比误差 `-0.6% ~ +1.7%`） |
| **`plugins/e84-sport` v2.0.0** | **SH-4 QNX QEMU 已验证** | `app.so`（`41,992 B`，SHA-256 `7b9ab38a...`）：9 套懒加载主题 + 10-query 快轮询 + 20 ms 平滑；**实车路试待验证** |
| **空白车机整包冷装 `deploy/usb_pack/`** | **尚未复测** | 当前根目录 `copie_scr.sh` 为纯 HDD `cfwdiagd_mtp03` 替换脚本（见下方前置条件） |
| **早期双进程方案（`instrument/`）** | **仅宿主 + QEMU** | 独立 `e84_telemetry_d` + `e84_dash_ui` + 9 个 `.so` 已归档至 `archive/dual_process_usb_pack/`，未接入实车 `/dev/ipc` K-CAN |

## 实车信号 Mapping 概览（`docs/e84_signal_mapping.json`）

共 **25 条机读记录**（`19` 项 `locked`、`1` 项 `pn_only_caps_at_6`、`1` 项 `unit_tbd`、`1` 项 `scale_est`、`2` 项 `redundant`、`1` 项 `dsc_volt_raw`），完整字节偏移与公式见 [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md)：

| 分层 | ECU / 请求 | 信号与实车范围 |
| --- | --- | --- |
| **被动推送**（`0` 耗时） | `CFW:231`、`CFW:234` | `speed_kmh`（`0.0–76.9 km/h`）、`accel_long_raw`（`-118 ~ +91`，单位待精标） |
| **高频**（`~150–250 ms`） | DME `12:224000`（43 B 一包多用） | `rpm`（`677–3866 rpm`）、`torque_nm`（`-23.5 ~ +215.0 Nm`）、`iat_c`（`15.7–33.0 °C`）、`coolant_c`（`71.2–93.7 °C`） |
| **高频**（`~150–250 ms`） | DME `12:224600`、`12:225881` | `throttle_pct`（`0.0–86.9%`）、`gear_dme`（仅判 `P/N`，6 挡封顶） |
| **高频**（`~150–250 ms`） | EGS `18:210A` | `gear_egs`（真实 8 挡 `1..8`、`0x0A=R`，G2–G7 齿比误差 `< 1%`） |
| **高频**（`~150–250 ms`） | DSC `29:2102` | `steer_deg`（`-517.9° ~ +398.5°`）、`brake_raw`（`37–6972`，bar 比例为估算）、`dsc_volt_raw`（`158–189`） |
| **中频**（`300–500 ms`） | `12:22480B`、`12:224205`、`18:2103/04/05`、`29:2101/05` | `pedal_pct`（`0–39.6%`）、`map_mbar`（`≤1344`）、`egs_out_rpm`、`turbine_rpm`、四轮轮速、`brake_switch`、`wheel_dir_fwd` |
| **低频**（`3–10 s`） | `12:224402`、`12:224201`、`18:2101`、`60:2121` | `oil_c`（`63.7–89.2 °C`）、`baro_mbar`（`1020–1023`）、`atf_c`（`46–62 °C`）、`volt_v`（`12.81–15.03 V`） |

## 实车已踩坑与避坑清单
1. **EGS `0x18` 不支持 UDS `22 xxxx`**：`22600C/22602E/22DA2E/226000` 全返 `NRC 0x12`，必须用 **KWP `18:21xx`**。
2. **DME `12:225881` 6 挡封顶**：7/8 挡仍报 `6`，主挡位必须用 **`18:210A`**（仅用 `12:225881 == 0` 判 `P/N`）。
3. **标准 OBD `22 F4xx` / `22 F150` 与 KOMBI `22 xxxx` 全死（`NRC 0x12`）**：必须用 `12:224000`（43 B 打包）与 `60:2121`。
4. **CFW 插件编译器缺陷**：Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` 在 `-Os -fPIC` 下会错误优化 `static` 标志导致 `SIGSEGV ip=0x08057454`。**必须用 `qnx6-sh4-gcc 13.5.0` 或 GCC 14+**，且保持 `fpchg == 0`。
5. **QNX 6.3.2 极简环境无 `wc` / `tr`**：U 盘脚本已改用纯 `ksh` + `ls -l` 第 5 列校验文件大小。

## 快速上手 — 实车 U 盘部署（`deploy/usb_pack/`）

**前置条件（空白车机）：** 需先刷 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` 并装好官方 **CFW 0.12.0** 底座。当前 `deploy/usb_pack/copie_scr.sh`（`3,500 B`）是 **纯 HDD `cfwdiagd_mtp03` 替换脚本**（零 NOR 写入，**不会**在空白车机上自动安装 CFW 0.12.0）。

1. 电脑端校验完整性：
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. 将 `deploy/usb_pack/` **内全部文件直接拷入 FAT32 U 盘根目录**（包内刻意不含 `E84_MTP03_CFWDIAG/DONE`，确保首次插盘自动执行）。
3. 车机启动后插入手套箱 USB，等待 **10–15 秒**，让 `copie_scr.sh` 自动将 `/mnt/hbdebug/cicfw/cfwdiagd` 替换为 `cfwdiagd_mtp03`（`18,296 B → 27,888 B`，保留 `cfwdiagd.orig` 备份）并生成 `E84_MTP03_CFWDIAG/DONE=OK`。
4. 进 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装，回 **`车辆信息 → E84 Sport`** 打开。
5. **回滚**：在 CFW 菜单移除插件；如需还原原版 `cfwdiagd`，在 U 盘 `E84_MTP03_CFWDIAG/` 下新建空文件 `rollback` 后重新插盘即可。

## 目录结构与分支模型
| 路径 | 用途 |
| --- | --- |
| `deploy/usb_pack/` | **PRD FAT32 U 盘根目录镜像**（`copie_scr.sh`、`E84_MTP03_CFWDIAG/`、`plugins/e84-sport/` v2.0.0、`CFW/`、`E84ROLLBACK/`、`USB_DEPLOY_MANUAL.md`、`SHA256SUMS`） |
| `integration/e84-mtp03-cfwdiag/` | `cfwdiagd_mtp03.c` 源码、构建脚本、`sprint2.2` U 盘快照及实车 `receipts/`（`DONE`、`install.log`、`e84_matrix_v2.log`、`e84_matrix_v3.csv`） |
| `integration/` | `e84-stage1-ui/`、`e84-passive-probe/`、`e84_ioc_capture.*`、`legacy-usb-dump/` |
| `instrument/` | 核心 C99 源码、宿主模拟器、SH-4 插件、`audit_sh4_elf.sh` 与测试套件（`LC_ALL=C make verify-all test-plugins`） |
| `archive/dual_process_usb_pack/` | 归档的早期自研双进程 SH-4 U 盘包 |
| `docs/` | 信号 Mapping、交接手册、驻车交接、架构说明与依赖文档 |

| 分支 | 用途 | 归档 Tag |
| --- | --- | --- |
| **`main`**（PRD 默认主分支） | 实车验证基线 + `deploy/usb_pack/`；`SIM_DEMO=0` / `passive_kcan` | `archive/sprint1`、`archive/sprint2`、`archive/sprint2.2` |
| **`DEV`**（活跃开发分支） | `SIM_DEMO=1` / `hybrid_uds`，含抢救的 `e84_moip_ro` 与现场探针 WIP | — |

## 文档导航
- [实车信号 Mapping（MD）](docs/E84_SIGNAL_MAPPING.md) · [机读 JSON](docs/e84_signal_mapping.json)
- [PRD U 盘部署与回滚手册](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [原生 `mtp03` 与 `cfwdiagd_mtp03` 说明](integration/e84-mtp03-cfwdiag/README.md)
- [从零交接手册](docs/HANDOFF.md) · [驻车交接文档](docs/E84_PARKING_HANDOFF.md)
- [双进程架构（历史/参考）](docs/architecture.md) · [本地依赖与大文件](docs/artifacts.md)

## 安全声明
仅允许只读诊断服务（`1A/21/22`），严禁写入、`0x14` 清码与 `22F190` VIN 读取。原厂固件转储（`CICDUMP/`）与个人隐私数据不入仓。修改 HDD 文件前请务必确认备份完整。
