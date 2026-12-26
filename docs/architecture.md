# 前后端分离与热插拔主题架构

系统采用双进程严格解耦架构（Option B）与宿主共享 AA 字体/绘图 API 表（Option A），后端与前端可独立升级、重启或扩展。

## 1. 进程边界与数据契约

| 组件 | 二进制 / 产物 | 职责与权限 |
| --- | --- | --- |
| 后端守护进程 | `e84_telemetry_d`（SH-4 `28 KB`） | 独占 K-CAN / 只读 UDS 采集、解码、超时判定与 G-MAX 复位；**唯一**写端发布 POSIX 共享内存 `/dev/shmem/e84_telemetry_v1`（32-bit 原子 SeqLock，无 64-bit 原子依赖）。监听独立控制邮箱 `/dev/shmem/e84_telemetry_ctrl_v1`（`gmax_reset_seq`、`bus_mode_req_seq/val`）。 |
| 前端宿主 | `e84_dash_ui`（SH-4 `281 KB`） | 以 **`PROT_READ`** 只读打开 `/dev/shmem/e84_telemetry_v1`；持有 `layermanager` / `libgf` 显示权（双缓冲 `prev_dl ∪ cur_dl` 与切主题全槽失效）、唯一一份 9 档抗锯齿字体图集（`199 KB`）与绘图服务表 `e84_host_api_t`、右侧 `364×416` BMW iDrive `OPTION` 抽屉菜单，以及插件管理器 `f1_theme_mgr`。 |
| 主题插件 | `themes/*.so`（SH-4 单个 `6.1–8.5 KB`） | 仅导出单入口符号 `e84_theme_entry_v1()`，通过 `e84_host_api_t` 绘制；严禁直接访问 CAN/UDS/SHM/文件系统。支持运行时新增 `.so` 后经 `RESCAN` 无重启热加载；自动拒绝软链、损坏 ELF 与 ABI 不匹配插件并在 `PLUGIN HEALTH LIST` 记录原因；空目录自动回退内置 `00_builtin_fallback`。 |

## 2. 11 项真实 K-CAN / UDS 数据字段

`rpm` (`0x0AA`)、`speed_kmh` (`0x1A0`)、`gear_mode/num` (`0x1D2`/`0x304`)、`torque_nm` (`0x0A8`)、`thr_pct` (`0x0AA`)、`brk_active` (`0x0A8`)、`steer_deg_x10` (`0x0C4`/`0x0C8`)、`g_lat/lon/total/max` (`0x2B3` + `0x0CE` 轮速回退)、`coolant` (`0x1D0`)、`oil` (`0x1D0`/`0x5805`)、`iat`（UDS `0x22 F40F`，`<= 1 Hz`）。

## 3. iDrive 防误触交互（Option B）

- 行车关闭菜单（`MENU_CLOSED`）：旋钮 `CW / CCW` 严格无操作，避免颠簸误触；`OPTION` / `PUSH` 打开右侧 `364×416` 抽屉；`LONG_PUSH` 复位 `G-MAX`；`BACK` 让权原厂 `CID 256`。
- 菜单打开时：提供 `1. Themes`（含 `[ RESCAN themes/ ]` 热加载）、`2. Display & Perf`、`3. Bus & 11 Sensors`、`4. Maintenance`（含 `PLUGIN HEALTH LIST`、安全区网格、导出 `diag.txt`、恢复默认、返回原厂）；10 秒无操作自动关闭。

## 4. SH-4A QNX 6.3.2 约束与独立运维

- 所有可执行文件与 `.so` 均以 `-std=c99 -D_QNX_SOURCE -O2 -ml -m4a -matomic-model=hard-llcs -Wl,--hash-style=sysv` 构建，纯 `double`/整数运算，并通过 `deploy/audit_sh4_elf.sh` 强制校验 `fpchg == 0`、`LC_ALL=C` 与 SysV `.hash`。
- 单主题更新使用 `deploy/install_theme.sh` 原子替换 `themes/<name>.so` 并触发 `RESCAN`，不重启 `e84_telemetry_d` 且不触碰原厂 NOR；双进程启动使用 `deploy/watchdog_boot_dual.sh`。
- 单进程兼容入口 `cic_host_vm` 与原 7 套回归测试完整保留。
