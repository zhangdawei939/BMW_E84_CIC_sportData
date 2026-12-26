# BMW E84 CIC 运动仪表 U 盘部署与操作手册（PRD 主分支）

本手册随 `deploy/usb_pack/` 一同提供，适用于将预编译并完成严格审计的 SH-4 QNX 6.3.2 双进程仪表包拷贝至 U 盘后，进行部署、单主题热更新、日常操作及安全回滚。

> **重要说明（PRD 真机数据源边界）**
> - `PRD`（`main`）分支默认采用 **fail-closed 真实总线配置**（`bus_mode = passive_kcan`，`watchdog_boot_dual.sh` 不启用 `--sim-demo`），绝不向车机注入模拟假数据，也不主动写入 K-CAN。
> - 当前版本 `e84_telemetry_d` 仍链接 `emu_v850_bus.c` 接口适配层，**尚未绑定实车 QNX `/dev/ipc`（V850 K-CAN）硬件驱动**。在实车绑定真实 K-CAN 驱动前，界面会安全显示 `--`（离线降级态），不会干扰原厂 HMI 或 K-CAN 总线。
> - 若需在离线模拟器或开发联调中直接导入模拟工况数据，请切换到 **`DEV`** 分支（或显式传递 `--sim-demo`）。

---

## 1. U 盘目录结构（直接整包拷贝到 FAT32 U 盘根目录）

将仓库中的 `deploy/usb_pack/` 内容拷贝到 **FAT32 格式 U 盘根目录**，结构如下：

```text
<U盘根目录>/
├── USB_DEPLOY_MANUAL.md          # 本操作手册
└── e84_dash/
    ├── e84_telemetry_d           # 后端采集守护进程（SH-4 ELF32, fpchg=0）
    ├── e84_dash_ui               # 前端显示宿主（SH-4 ELF32, QNX Native, fpchg=0）
    ├── dash.conf                 # PRD 生产配置（passive_kcan, fail-closed）
    ├── watchdog_boot_dual.sh     # 双进程安全启动脚本（默认关闭 --sim-demo）
    ├── install_theme.sh          # 单主题 .so 原子热安装脚本
    ├── rollback_clean.sh         # 一键干净回滚脚本（保留原厂 NOR）
    ├── audit_sh4_elf.sh          # SH-4 ELF & fpchg==0 校验脚本
    ├── SHA256SUMS                # 全部文件 SHA-256 校验清单
    └── themes/                   # 9 套独立热插拔主题插件（每个 6–9 KB, fpchg=0）
        ├── 01_bmw_id7.so
        ├── 04_amg_super.so
        ├── 06_gt3_noon.so
        ├── 07_audi_runway.so
        ├── 08_lfa_bezel.so
        ├── 09_mclaren.so
        ├── 10_gtr_mfd.so
        ├── 13_amg_engine.so
        └── 16_bmw_live.so
```

---

## 2. 拷贝前完整性校验（在 PC / 宿主机执行）

拷贝到 U 盘后，在 U 盘 `e84_dash/` 目录核对校验和，确保零损坏、零截断：

```bash
cd /path/to/USB/e84_dash
sha256sum -c SHA256SUMS
```

所有文件必须全部显示 `OK`。

---

## 3. 部署到车机 / 模拟器硬盘分区（不动原厂 NOR）

本双进程方案全部文件部署在 `/mnt/hbdebug/e84_dash/`，**不修改原厂 EFS_RO / NOR 固件**：

```sh
# 1. 创建目标目录（假设 U 盘挂载在 /fs/usb0）
mkdir -p /mnt/hbdebug/e84_dash/themes

# 2. 拷贝二进制、配置、脚本与 9 个主题插件
cp /fs/usb0/e84_dash/e84_telemetry_d /mnt/hbdebug/e84_dash/
cp /fs/usb0/e84_dash/e84_dash_ui     /mnt/hbdebug/e84_dash/
cp /fs/usb0/e84_dash/dash.conf       /mnt/hbdebug/e84_dash/
cp /fs/usb0/e84_dash/*.sh            /mnt/hbdebug/e84_dash/
cp /fs/usb0/e84_dash/themes/*.so     /mnt/hbdebug/e84_dash/themes/

# 3. 赋予可执行权限
chmod 0755 /mnt/hbdebug/e84_dash/e84_telemetry_d \
           /mnt/hbdebug/e84_dash/e84_dash_ui \
           /mnt/hbdebug/e84_dash/*.sh \
           /mnt/hbdebug/e84_dash/themes/*.so
```

---

## 4. 启动方式

- **PRD 生产模式（默认，关闭模拟数据）**：
  ```sh
  # 车机 QNX ksh 直接启动双进程：
  /mnt/hbdebug/e84_dash/e84_telemetry_d \
    --shm-path /dev/shmem/e84_telemetry_v1 \
    --ctrl-path /dev/shmem/e84_telemetry_ctrl_v1 \
    --config /mnt/hbdebug/e84_dash/dash.conf \
    --pid-file /dev/shmem/e84_telemetry_d.pid &

  /mnt/hbdebug/e84_dash/e84_dash_ui \
    --shm-path /dev/shmem/e84_telemetry_v1 \
    --ctrl-path /dev/shmem/e84_telemetry_ctrl_v1 \
    --config /mnt/hbdebug/e84_dash/dash.conf \
    --themes-dir /mnt/hbdebug/e84_dash/themes \
    --user-conf /mnt/hbdebug/e84_dash/dash_user.conf \
    --diag-out /mnt/hbdebug/e84_dash/diag.txt
  ```
- **或使用封装启动脚本**（在带 `bash` 的环境 / 宿主沙箱）：
  ```bash
  bash /mnt/hbdebug/e84_dash/watchdog_boot_dual.sh            # PRD 真机默认（无模拟数据）
  bash /mnt/hbdebug/e84_dash/watchdog_boot_dual.sh --sim-demo # 显式开启模拟演示
  ```

---

## 5. 后续只新增 / 升级单个前端主题（零停机、不动后端）

以后扩展或修改某个主题时，**无需更新 `e84_telemetry_d` 或 `e84_dash_ui`**，只需将新编译且通过 `audit_sh4_elf.sh --require-fpchg` 校验的单个 `.so`（约 6–9 KB）拷到 U 盘：

```sh
# 原子拷贝到 themes/ 目录
cp /fs/usb0/new_theme.so /mnt/hbdebug/e84_dash/themes/.new_theme.so.tmp
chmod 0755 /mnt/hbdebug/e84_dash/themes/.new_theme.so.tmp
mv -f /mnt/hbdebug/e84_dash/themes/.new_theme.so.tmp /mnt/hbdebug/e84_dash/themes/new_theme.so

# 触发无重启热重载（或在 iDrive 菜单进入 1. Themes -> [ RESCAN themes/ ]）
echo RESCAN > /dev/shmem/e84-dash-input.tmp
mv -f /dev/shmem/e84-dash-input.tmp /dev/shmem/e84-dash-input
```

若新 `.so` 损坏、为软链接或 ABI 版本不匹配，`e84_dash_ui` 会自动拒绝并在菜单 **`4. Maintenance -> Plugin Health`** 中红色标出拒绝原因，绝不导致黑屏或崩溃。

---

## 6. iDrive 物理旋钮操作速查（Option B 防误触）

| 状态 | 操作 | 行为 |
| --- | --- | --- |
| 行车界面（菜单关闭） | 旋转 `CW` / `CCW` | **严格无操作**（防止颠簸或误碰旋钮切走仪表） |
| 行车界面（菜单关闭） | 按 `OPTION` 或 `PUSH` | 打开右侧 `364×416` BMW iDrive 操作抽屉 |
| 行车界面（菜单关闭） | 长按 `LONG_PUSH` | 通过控制邮箱请求后端复位 `G-MAX` |
| 行车界面（菜单关闭） | 按 `BACK` | 释放显示层，返回原厂 CIC HMI（`CID 256`） |
| 挂倒挡 / PDC 触发 | K-CAN `0x246` / `0x1D2 R` | 自动零脏矩形让权原厂倒车画面；退出倒挡后自动恢复 |
| 抽屉菜单打开时 | 旋转 `CW` / `CCW` | 上下选行（在 `1. Themes` 内旋转可实时左侧预览） |
| 抽屉菜单打开时 | 按 `PUSH` | 确认保存（持久化到 `dash_user.conf`）或进入子菜单 |
| 抽屉菜单打开时 | 按 `BACK` / `OPTION` | 返回上一级 / 关闭抽屉（10 秒无操作自动关闭） |

菜单 4 大功能页：
1. **`1. Themes`**：切换 9 套已加载 `.so` 插件 + 底部 `[ RESCAN themes/ ]` 热扫描。
2. **`2. Display & Perf`**：目标帧率（30/60 Hz）、慢速温度刷新周期（0.5/1/2 Hz）、安全区边距预设、换挡闪烁转速阈值、扭矩量程（350/500 Nm）、性能 HUD 开关。
3. **`3. Bus & 11 Sensors`**：切换 `PASSIVE CAN` / `HYBRID UDS`、复位 `G-MAX`、实时查看 11 项真实传感器数值与 `[OK]/[TO]` 状态。
4. **`4. Maintenance`**：`Plugin Health`（查看已加载 `.so` 字节数及被拒列表）、安全区校准网格、导出 `diag.txt`、恢复默认、返回原厂 HMI（`CID 256`）。

---

## 7. 安全回滚与应急禁用

- **立即禁用自启动（熔断）**：创建 `/mnt/hbdebug/e84_dash/disabled.flag` 即可令启动脚本直接退出（`rc=2`），恢复纯原厂 CIC。
- **彻底卸载回滚**：停止 `e84_dash_ui` 与 `e84_telemetry_d` 后删除 `/mnt/hbdebug/e84_dash/`（或执行 `rollback_clean.sh`），原厂 NOR 零改动。
