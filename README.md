# BMW E84 CIC Sport Data

**English** | [简体中文](#简体中文)

Read-only sport telemetry stack for **BMW E84 X1 N20 (`CIC HIGH B1203-490-1143A Build 72`, QNX 6.3.2 / Renesas SH7785)** running on **CFW 0.12.0** (LVGL 8.3), native QNX **`mtp03`** diagnostics (`cfwdiagd_mtp03`), and the **`E84 Sport v3.0.0`** UI plugin.

![Vehicle](https://img.shields.io/badge/Vehicle-BMW%20E84%20X1%20N20%20(MEVD17.2.4%20%2F%208HP45)-1f6feb)
![Headunit](https://img.shields.io/badge/Headunit-CIC%20HIGH%20Build%2072%20(QNX%206.3.2%20SH--4)-334155)
![Runtime](https://img.shields.io/badge/Base-CFW%200.12.0%20%2F%20LVGL%208.3-2ea043)
![Safety](https://img.shields.io/badge/Diagnostics-Read--Only%201A%2F21%2F22%20%7C%20Zero%20NOR-dc2626)

---

## Architecture

On E84 Build 72, stock CFW `cfwdiagd` (`18,296 B`) targets TCP `127.0.0.1:10200`, which is absent on this head unit (`TCP_10200_LISTENING=0`). This stack runs **`cfwdiagd_mtp03`** (`27,888 B`) at `/mnt/hbdebug/cicfw/cfwdiagd` while keeping CFW 0.12.0 intact, forwarding read-only `cfw_car_query()` requests over native QNX IPC `/dev/name/local/mtp03-{in,out}`.

```mermaid
flowchart LR
    UI["E84 Sport v3.0.0 (app.so, 291,500 B)<br/>VehicleInformation · 8 1:1 C99 Themes"] -->|"LVGL 8.3"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>Read-only sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29 · KOMBI 0x60"]
    APP -.->|"Passive push (0 bus cost)"| PUSH["CFW:231 Speed · CFW:234 Accel"]
```

## Verification Status

| Component | Status | Evidence |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD deployment** | **Verified on real car** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE) (`OK`) and [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log) (`BACKUP_EXISTS=.../cfwdiagd.orig`, `SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`, `MV_RC=0`, `INSTALLED_OK`) |
| **ECU signal mapping** | **Verified on real car** | [e84_matrix_v2.log](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v2.log) (`1,660` lines) and [e84_matrix_v3.csv](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v3.csv) (`671` data rows, `0–76.9 km/h`, `677–3866 rpm`, ZF 8HP45 G1–G8 ratio match `-0.6% ~ +1.7%`) |
| **`plugins/e84-sport` v3.0.0** | **Verified in SH-4 QNX QEMU** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json): `app.so` (`291,500 B`, SHA-256 `eb8b664c...`), 8× 1:1 C99 themes (`#01/#04/#06/#07/#08/#09/#10/#16`), `12:22480B` pedal depth, `CFW:234` `0.026 m/s²/raw`, `fpchg == 0`, zero `DT_NEEDED`, background `e84_dsc_matrix.csv` logger (`29:2106..211F` sweep, 20k-row cap); real-car road validation pending |
| **Blank-unit install with `deploy/usb_pack/`** | **Requires CFW 0.12.0 prerequisite** | `deploy/usb_pack/copie_scr.sh` (`3,500 B`) performs HDD-only `cfwdiagd_mtp03` installation (zero NOR writes) and does not install CFW 0.12.0 onto a blank unit |

## Signal Map Summary (`docs/e84_signal_mapping.json`)

25 machine-readable entries (`19` `locked`, `1` `pn_only_caps_at_6`, `1` `unit_tbd`, `1` `scale_est`, `2` `redundant`, `1` `dsc_volt_raw`). Full offsets, byte order, and formulas are in [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md).

| Tier | Source / Request | Signals (Measured Range) |
| --- | --- | --- |
| **Passive push** (`0` bus cost) | `CFW:231`, `CFW:234` | `speed_kmh` (`0.0–76.9 km/h`), `accel_long_raw` (`-118 ~ +91`, `~0.026 m/s²/raw`) |
| **Fast** (`~150–250 ms`) | DME `12:224000` (43 B) | `rpm` (`677–3866 rpm`), `torque_nm` (`-23.5 ~ +215.0 Nm`), `iat_c` (`15.7–33.0 °C`), `coolant_c` (`71.2–93.7 °C`) |
| **Fast** (`~150–250 ms`) | DME `12:224600`, `12:225881` | `throttle_pct` (`0.0–86.9%`), `gear_dme` (P/N check only; caps at 6) |
| **Fast** (`~150–250 ms`) | EGS `18:210A` | `gear_egs` (`1..8`, `0x0A=R`; ZF 8HP45 ratio error `< 1%` on G2–G7) |
| **Fast** (`~150–250 ms`) | DSC `29:2102` | `steer_deg` (`-517.9° ~ +398.5°`), `brake_raw` (`37–6972`, bar scale est.), `dsc_volt_raw` (`158–189`) |
| **Medium** (`300–500 ms`) | `12:22480B`, `12:224205`, `18:2103/04/05`, `29:2101/05` | `pedal_pct` (`0–39.6%`), `map_mbar` (`≤1344`), `egs_out_rpm`, `turbine_rpm`, 4-wheel speeds, `brake_switch`, `wheel_dir_fwd` |
| **Slow** (`3–10 s`) | `12:224402`, `12:224201`, `18:2101`, `60:2121` | `oil_c` (`63.7–89.2 °C`), `baro_mbar` (`1020–1023`), `atf_c` (`46–62 °C`), `volt_v` (`12.81–15.03 V`) |

## Known Real-Car Constraints

1. **EGS `0x18` rejects UDS `22 xxxx`** (`NRC 0x12`): use KWP `18:21xx`.
2. **DME `12:225881` caps at gear 6**: use `18:210A` for true 8-speed gear (`12:225881 == 0` for P/N).
3. **Standard OBD `22 F4xx` / `22 F150` and KOMBI `22 xxxx` return `NRC 0x12`**: use `12:224000` and `60:2121`.
4. **SH-4 plugin toolchain**: Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` with `-Os -fPIC` drops `static` flag checks (`SIGSEGV ip=0x08057454`). Compile CFW `app.so` with `qnx6-sh4-gcc 13.5.0` or GCC 14+, keeping `fpchg == 0`.
5. **Minimal QNX 6.3.2 shell lacks `wc` / `tr`**: USB scripts use pure `ksh` and `ls -l` field 5 for size checks.

## USB Deployment (`deploy/usb_pack/`)

**Prerequisite (blank head unit):** Set `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` and install official **CFW 0.12.0** before using this USB pack.

1. Verify checksums on PC:
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. Copy everything inside `deploy/usb_pack/` to the **root of a FAT32 USB drive** (`E84_MTP03_CFWDIAG/DONE` is absent so first insertion runs automatically).
3. Start the CIC, plug into the glovebox USB port, and wait **10–15 s** for `copie_scr.sh` to install `cfwdiagd_mtp03` (`18,296 B → 27,888 B`, backing up `/mnt/hbdebug/cicfw/cfwdiagd.orig`) and write `E84_MTP03_CFWDIAG/DONE=OK`.
4. Open **Settings → CFW → Install and manage apps → + E84 Sport**, then open **Vehicle Information → E84 Sport**.
5. **Rollback**: Remove the plugin in CFW Settings; to restore stock `cfwdiagd.orig`, create an empty file `E84_MTP03_CFWDIAG/rollback` on the USB drive and re-insert.

## Repository Layout & Build Notes

| Path | Contents |
| --- | --- |
| `deploy/usb_pack/` | Ready-to-copy FAT32 USB root (`copie_scr.sh`, `E84_MTP03_CFWDIAG/`, `plugins/e84-sport/`, `CFW/`, `E84ROLLBACK/`, `USB_DEPLOY_MANUAL.md`, `SHA256SUMS`) |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`, `src/build_usb_cfwdiag.py`, `receipts/` (`DONE`, `install.log`, `e84_matrix_v2.log`, `e84_matrix_v3.csv`) |
| `docs/` | `E84_SIGNAL_MAPPING.md` and `e84_signal_mapping.json` |

- `deploy/usb_pack/plugins/e84-sport/` ships prebuilt SH-4 `app.so`, `plugin.ini`, and `receipt.json`; its C source is maintained on the `DEV` branch (`instrument/cfw_sport_v3/`).
- Rebuilding `integration/e84-mtp03-cfwdiag/src/cfwdiagd_mtp03.c` requires external headers `sdata/moip_ro.h` and `sdata/plat.h`; running `src/build_usb_cfwdiag.py` requires external `encdec_sh.py` and the compiled `cfwdiagd_mtp03` binary.

## Documentation

- [Signal Mapping (MD)](docs/E84_SIGNAL_MAPPING.md) · [Signal Mapping (JSON)](docs/e84_signal_mapping.json)
- [USB Deployment & Rollback Manual](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` Source & Receipts](integration/e84-mtp03-cfwdiag/README.md)

## Safety

Only read-only diagnostic services (`1A/21/22`) are allowed (`sdata_diag_allowed()`). No ECU writes, no `0x14` DTC clear, and no `22F190` VIN read.

---

# 简体中文

[English](#bmw-e84-cic-sport-data) | **简体中文**

面向 **BMW E84 X1 N20（`CIC HIGH B1203-490-1143A Build 72`，QNX 6.3.2 / Renesas SH7785）** 的只读运动遥测方案：基于 **CFW 0.12.0**（LVGL 8.3）、原生 QNX **`mtp03`** 诊断守护进程（`cfwdiagd_mtp03`）与 **`E84 Sport v3.0.0`** 仪表插件。

## 架构

E84 Build 72 不存在原版 CFW `cfwdiagd`（`18,296 B`）所连接的 TCP `127.0.0.1:10200`（`TCP_10200_LISTENING=0`）。本方案保持 CFW 0.12.0 不变，在 `/mnt/hbdebug/cicfw/cfwdiagd` 运行 **`cfwdiagd_mtp03`**（`27,888 B`），将只读 `cfw_car_query()` 请求直接转发至原生 QNX IPC `/dev/name/local/mtp03-{in,out}`。

```mermaid
flowchart LR
    UI["E84 Sport v3.0.0 (app.so, 291,500 B)<br/>车辆信息 · 8 套 1:1 C99 主题"] -->|"LVGL 8.3"| APP["cicfw-app (CFW 0.12.0)"]
    APP -->|"cfw_car_query()<br/>TCP 127.0.0.1:10210 CQ/CR/CA"| D["cfwdiagd_mtp03 (27,888 B)<br/>只读白名单 sdata_diag_allowed()"]
    D -->|"GMTP v1, b[11]=0x01<br/>tester=0xF7"| IPC["/dev/name/local/mtp03-in / out"]
    IPC --> ECU["DME 0x12 · EGS 0x18<br/>DSC 0x29 · KOMBI 0x60"]
    APP -.->|"被动推送 (0 总线耗时)"| PUSH["CFW:231 车速 · CFW:234 加速度"]
```

## 验证状态

| 组件 | 状态 | 依据 |
| --- | --- | --- |
| **`cfwdiagd_mtp03` HDD 部署** | **实车已验证** | [receipts/DONE](integration/e84-mtp03-cfwdiag/receipts/DONE)（`OK`）与 [receipts/install.log](integration/e84-mtp03-cfwdiag/receipts/install.log)（`BACKUP_EXISTS=.../cfwdiagd.orig`、`SZ_SRC=27888 SZ_TMP=27888 EXPECTED=27888`、`MV_RC=0`、`INSTALLED_OK`） |
| **ECU 信号 Mapping** | **实车已验证** | [e84_matrix_v2.log](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v2.log)（`1,660` 行）与 [e84_matrix_v3.csv](integration/e84-mtp03-cfwdiag/receipts/e84_matrix_v3.csv)（`671` 行数据，`0–76.9 km/h`，`677–3866 rpm`，ZF 8HP45 G1–G8 齿比误差 `-0.6% ~ +1.7%`） |
| **`plugins/e84-sport` v3.0.0** | **SH-4 QNX QEMU 已验证** | [receipt.json](deploy/usb_pack/plugins/e84-sport/receipt.json)：`app.so`（`291,500 B`，SHA-256 `eb8b664c...`），8 套 1:1 C99 主题（`#01/#04/#06/#07/#08/#09/#10/#16`）、`12:22480B` 踏板、`CFW:234` `0.026 m/s²/raw`、`fpchg == 0`、零 `DT_NEEDED`、后台 `e84_dsc_matrix.csv` 采集（`29:2106..211F` 扫频，20,000 行上限）；实车路试待验证 |
| **空白车机使用 `deploy/usb_pack/`** | **需前置 CFW 0.12.0** | `deploy/usb_pack/copie_scr.sh`（`3,500 B`）仅执行纯 HDD `cfwdiagd_mtp03` 安装（零 NOR 写入），不在空白车机上安装 CFW 0.12.0 |

## 信号 Mapping 概览（`docs/e84_signal_mapping.json`）

共 **25 条机读记录**（`19` 项 `locked`、`1` 项 `pn_only_caps_at_6`、`1` 项 `unit_tbd`、`1` 项 `scale_est`、`2` 项 `redundant`、`1` 项 `dsc_volt_raw`）。完整字节偏移、端序与解码公式见 [docs/E84_SIGNAL_MAPPING.md](docs/E84_SIGNAL_MAPPING.md)。

| 分层 | ECU / 请求 | 信号与实测范围 |
| --- | --- | --- |
| **被动推送**（`0` 耗时） | `CFW:231`、`CFW:234` | `speed_kmh`（`0.0–76.9 km/h`）、`accel_long_raw`（`-118 ~ +91`，约 `0.026 m/s²/raw`） |
| **高频**（`~150–250 ms`） | DME `12:224000`（43 B） | `rpm`（`677–3866 rpm`）、`torque_nm`（`-23.5 ~ +215.0 Nm`）、`iat_c`（`15.7–33.0 °C`）、`coolant_c`（`71.2–93.7 °C`） |
| **高频**（`~150–250 ms`） | DME `12:224600`、`12:225881` | `throttle_pct`（`0.0–86.9%`）、`gear_dme`（仅判 `P/N`，6 挡封顶） |
| **高频**（`~150–250 ms`） | EGS `18:210A` | `gear_egs`（`1..8`、`0x0A=R`，G2–G7 齿比误差 `< 1%`） |
| **高频**（`~150–250 ms`） | DSC `29:2102` | `steer_deg`（`-517.9° ~ +398.5°`）、`brake_raw`（`37–6972`，bar 比例为估算）、`dsc_volt_raw`（`158–189`） |
| **中频**（`300–500 ms`） | `12:22480B`、`12:224205`、`18:2103/04/05`、`29:2101/05` | `pedal_pct`（`0–39.6%`）、`map_mbar`（`≤1344`）、`egs_out_rpm`、`turbine_rpm`、四轮轮速、`brake_switch`、`wheel_dir_fwd` |
| **低频**（`3–10 s`） | `12:224402`、`12:224201`、`18:2101`、`60:2121` | `oil_c`（`63.7–89.2 °C`）、`baro_mbar`（`1020–1023`）、`atf_c`（`46–62 °C`）、`volt_v`（`12.81–15.03 V`） |

## 实车约束

1. **EGS `0x18` 不支持 UDS `22 xxxx`**（`NRC 0x12`）：使用 KWP `18:21xx`。
2. **DME `12:225881` 6 挡封顶**：主挡位使用 `18:210A`（`12:225881 == 0` 仅用于判别 `P/N`）。
3. **标准 OBD `22 F4xx` / `22 F150` 与 KOMBI `22 xxxx` 返回 `NRC 0x12`**：使用 `12:224000` 与 `60:2121`。
4. **SH-4 插件编译器**：Debian 12 `sh4-linux-gnu-gcc 12.2.0-13` 在 `-Os -fPIC` 下会错误优化 `static` 标志检查（`SIGSEGV ip=0x08057454`）。编译 CFW `app.so` 须使用 `qnx6-sh4-gcc 13.5.0` 或 GCC 14+，且保持 `fpchg == 0`。
5. **QNX 6.3.2 极简环境无 `wc` / `tr`**：U 盘脚本使用纯 `ksh` 与 `ls -l` 第 5 列校验文件大小。

## U 盘部署（`deploy/usb_pack/`）

**前置条件（空白车机）：** 先刷入 `HU_CIC -> 3000 HMI -> REMOTE_HMI = aktiv` 并安装官方 **CFW 0.12.0**。

1. 电脑端校验完整性：
   ```bash
   cd deploy/usb_pack && sha256sum -c SHA256SUMS
   ```
2. 将 `deploy/usb_pack/` 内全部文件拷贝至 **FAT32 U 盘根目录**（包内不含 `E84_MTP03_CFWDIAG/DONE`，首次插盘自动执行）。
3. 车机启动后插入手套箱 USB，等待 **10–15 秒**，`copie_scr.sh` 自动将 `cfwdiagd_mtp03` 部署到 `/mnt/hbdebug/cicfw/cfwdiagd`（`18,296 B → 27,888 B`，保留 `cfwdiagd.orig` 备份）并写入 `E84_MTP03_CFWDIAG/DONE=OK`。
4. 进入 **`设置 → CFW → Install and manage apps → + E84 Sport`** 安装，回 **`车辆信息 → E84 Sport`** 打开。
5. **回滚**：在 CFW 菜单移除插件；如需还原原版 `cfwdiagd.orig`，在 U 盘 `E84_MTP03_CFWDIAG/` 下创建空文件 `rollback` 后重新插盘。

## 目录结构与构建说明

| 路径 | 内容 |
| --- | --- |
| `deploy/usb_pack/` | 即拷即用 FAT32 U 盘根目录（`copie_scr.sh`、`E84_MTP03_CFWDIAG/`、`plugins/e84-sport/`、`CFW/`、`E84ROLLBACK/`、`USB_DEPLOY_MANUAL.md`、`SHA256SUMS`） |
| `integration/e84-mtp03-cfwdiag/` | `src/cfwdiagd_mtp03.c`、`src/build_usb_cfwdiag.py`、`receipts/`（`DONE`、`install.log`、`e84_matrix_v2.log`、`e84_matrix_v3.csv`） |
| `docs/` | `E84_SIGNAL_MAPPING.md` 与 `e84_signal_mapping.json` |

- `deploy/usb_pack/plugins/e84-sport/` 仅含预编译 SH-4 `app.so`、`plugin.ini` 与 `receipt.json`，其 C 源码维护于 `DEV` 分支（`instrument/cfw_sport_v3/`）。
- 重编 `integration/e84-mtp03-cfwdiag/src/cfwdiagd_mtp03.c` 依赖外部头文件 `sdata/moip_ro.h` 与 `sdata/plat.h`；运行 `src/build_usb_cfwdiag.py` 依赖外部 `encdec_sh.py` 与已编译的 `cfwdiagd_mtp03` 二进制。

## 文档导航

- [信号 Mapping（MD）](docs/E84_SIGNAL_MAPPING.md) · [信号 Mapping（JSON）](docs/e84_signal_mapping.json)
- [U 盘部署与回滚手册](deploy/usb_pack/USB_DEPLOY_MANUAL.md)
- [`cfwdiagd_mtp03` 源码与实车回执](integration/e84-mtp03-cfwdiag/README.md)

## 安全声明

仅允许只读诊断服务（`1A/21/22`，由 `sdata_diag_allowed()` 约束）；严禁 ECU 写入、`0x14` 清码与 `22F190` VIN 读取。
