# BMW E84 CIC HIGH — 真固件 QEMU SH-4 模拟器与实车协议对齐指南

本指南整理自社区开源项目 `DotRhAM/bmw-cic-emulator`（基于 `isaacrivas10/bmw-cic-emulator`）与 `DotRhAM/bmw-cic-cpl-sd-int`（整合 `bmw-cic-sport-data` v1.1.6），用于将本项目从 **Phase 1 宿主机虚拟总线闭环** 推进到 **Phase 2 真 `HmiMain` 固件 1:1 仿真与实车台架验证**。

## 1. 真固件 QEMU SH-4 + QNX 6.3.2 模拟器接入（`DotRhAM/bmw-cic-emulator`）

> 当前云端沙箱不含商业软件 QNX Momentics 6.3.2 SDK，也不含你的 E84 `/dev/fs0` 固件转储，因此无法在此直接启动真 `HmiMain`。本节提供在 **Windows 11 + WSL2 (Ubuntu)** 或 Linux 宿主机上 1:1 复现的完整路径。

1. 克隆支持 64 MiB EFS NV 窗口（补丁 `0039`）的分支：
   ```bash
   git clone --recurse-submodules https://github.com/DotRhAM/bmw-cic-emulator.git
   cd bmw-cic-emulator
   ```
2. 准备 QNX 6.3.2 SDK（`6.3.2-linux-200709062316.iso`，校验 SHA-256 后解压至 `third_party/downloads/qnx632-sdk/`）。
3. 安装 WSL2 依赖并构建 QEMU 11.1.4（`-M r2d -cpu sh7785`，GTK 窗口）与默认 `f13-us` 镜像：
   ```bash
   sudo apt-get install -y build-essential ninja-build pkg-config libglib2.0-dev \
     libpixman-1-dev libpng-dev flex bison libslirp-dev libgtk-3-dev \
     python3-venv python3-pip p7zip-full git curl tar patch
   docker build --platform linux/386 -t bmw-cic-sh4-sdk:qnx632 sdk/
   python3 -m venv .venv && .venv/bin/pip install -e .
   .venv/bin/cic qemu build
   .venv/bin/cic image build
   .venv/bin/cic run
   ```
4. **导入你的 E84 CIC 固件**：通过只读 SSH/USB 导出 E84 `/dev/fs0`（128 MiB），运行：
   ```bash
   .venv/bin/cic firmware import private/car-dumps/<date> --name e84-x1
   .venv/bin/cic image build --profile e84-x1
   .venv/bin/cic run --profile e84-x1
   ```
5. **交互与已知限制**：截至 `DotRhAM/bmw-cic-emulator` 提交 `4461d4f`，WSL2 上推荐使用 `--headless` + `cic ctl key/rot` 驱动 iDrive；长按 `BACK` 在 QEMU 中按下/抬起间隔固定约 160ms，需以实车复核。

## 2. E84 N20 (`MEVD17.2.4`) 实车验证 DID 参考（来自 `sport-data` v1.1.6）

替换 Phase 1 占位模拟 DID 时，可优先对照 `sport-data/profiles/pid_maps/e8x_e9x_f10_n55_n20_mevd172.ini`（严格只读服务 `0x21 / 0x22`，GMTP `mtp03` 需设置 `pkt[11] = 0x01`）：

| 指标 | ECU 地址 | 请求 DID | 偏移 / 类型 / 公式 | 长度约束 |
|---|---|---|---|---|
| 水温 (WT °C) | `0x12` | `22 40 00` | `off=22, u8 * 3 / 4 - 48` | `len=43..47` (`bosch`) |
| 水温 (WT °C, E89 实车) | `0x12` | `22 58 05` | `off=3, u8 * 3 / 4 - 48` | `len=4` (`bosch`) |
| 机油温 (OIL °C) | `0x12` | `22 58 22` | `off=3, u8 - 60` | `len=4` (`bosch`) |
| 机油温 (OIL °C) | `0x12` | `22 44 08` | `off=3, s16be / 10` | `len=5` |
| 机油温 (OIL °C) | `0x12` | `22 44 02` | `off=3, u16be * 3 / 4 - 48` | `len=5` (`bosch`) |
| 转速 (RPM) | `0x12` | `22 40 00` | `off=13, u16be / 4` | `len=43..47` (`bosch`) |
| 转速 (RPM) | `0x12` | `22 48 07` | `off=3, u16be / 4` | `len=5` (`bosch`) |
| 电瓶电压 (0.1V) | `0x60` | `21 21` | `off=2, u16be / 100` | `len=4` |
| 剩余油量 (0.1L) | `0x60` | `21 0A` | `off=8, u16be * 10 / 128` | `minlen=10` |

## 3. 安全架构借鉴（Phase 2 目标）

- **倒车影像硬件态检测（`caplook.h`）**：在 K-CAN `PDC`/`R` 档让权之上，进一步只读探测 `dev-videoctrl` 视频采集通道状态；一旦处于相机态或无法读取，fail-closed 拒绝抢占图层。
- **NOR 永不变更壳 + HDD 独立进程（`CicApps` 模式）**：升级仪表 UI/逻辑时只更新 `/mnt/hbdebug/`，不重复写 NOR 闪存。
- **两级熔断开关**：全局 `DISABLE` 标志 + 65 秒跨整分钟 `boot_try.lock` 熔断器。
