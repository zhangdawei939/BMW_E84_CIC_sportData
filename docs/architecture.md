# 前后端分离与热插拔主题架构

系统采用双进程严格解耦架构（Option B）与宿主共享 AA 字体/绘图 API 表（Option A），后端与前端可独立升级、重启或扩展。

## 1. 进程边界与数据契约

| 组件 | 二进制 / 产物 | 职责与权限 |
| --- | --- | --- |
| 后端守护进程 | `e84_telemetry_d` | 每个遥测通道只有一个写端（32-bit SeqLock）、一个独立控制邮箱。`e84_telemetry_v2` 供独立遥测使用；`e84_hmi_cache_v2` 供 Build 72 缓存补充显示。宿主可显式启用模拟遥测；PRD 尚无独立 `REAL_KCAN` 数据生产者。 |
| 前端宿主 | `e84_dash_ui` | 只读映射遥测 SHM。独立遥测和 IOC 状态决定显示让权；QNX 生产入口在新鲜的非 R、PDC 页面关闭和新 `OPTION` 同时满足后才恢复。显示获准后才用缓存补齐公共快照。绘图、字体、抽屉和主题加载由宿主统一提供。 |
| 主题插件 | `themes/*.so`（SH-4 单个 `6.1–8.5 KB`） | 仅导出单入口符号 `e84_theme_entry_v1()`，通过 `e84_host_api_t` 绘制；严禁直接访问 CAN/UDS/SHM/文件系统。支持运行时新增 `.so` 后经 `RESCAN` 无重启热加载；自动拒绝软链、损坏 ELF 与 ABI 不匹配插件并在 `PLUGIN HEALTH LIST` 记录原因；空目录自动回退内置 `00_builtin_fallback`。 |

## 2. 宿主验证中的 K-CAN / UDS 数据字段

`rpm` (`0x0AA`)、`speed_kmh` (`0x1A0`)、`gear_mode/num` (`0x1D2`/`0x304`)、`torque_nm` (`0x0A8`)、`thr_pct` (`0x0AA`)、`brk_active` (`0x0A8`)、`steer_deg_x10` (`0x0C4`/`0x0C8`)、`g_lat/lon/total/max` (`0x2B3` + `0x0CE` 轮速回退)、`coolant` (`0x1D0`)、`oil` (`0x1D0`/`0x5805`)、`iat`（UDS `0x22 F40F`，`<= 1 Hz`）。

这些是宿主解码器和测试使用的映射。E84 CIC 的 Build 72 缓存使用另一套 CPxyVehicle 映射；缓存心跳表示进程仍在读取，不代表 ECU 数据更新时间。PRD 当前无主动诊断传输。见 [本车固件与录包证据](E84_PARKING_HANDOFF.md#本车固件的被动遥测接口)。

## 3. iDrive 防误触交互（Option B）

- 行车关闭菜单（`MENU_CLOSED`）：旋钮 `CW / CCW` 严格无操作，避免颠簸误触；`OPTION` / `PUSH` 打开右侧 `364×416` 抽屉；`LONG_PUSH` 复位 `G-MAX`；`BACK` 让权原厂 `CID 256`。
- 菜单打开时：提供 `1. Themes`（含 `[ RESCAN themes/ ]` 热加载）、`2. Display & Perf`、`3. Bus & 11 Sensors`、`4. Maintenance`（含 `PLUGIN HEALTH LIST`、安全区网格、导出 `diag.txt`、恢复默认、返回原厂）；10 秒无操作自动关闭。

## 4. SH-4A QNX 6.3.2 约束与独立运维

- 所有可执行文件与 `.so` 均以 `-std=c99 -D_QNX_SOURCE -O2 -ml -m4a -matomic-model=hard-llcs -Wl,--hash-style=sysv` 构建，纯 `double`/整数运算，并通过 `deploy/audit_sh4_elf.sh` 强制校验 `fpchg == 0`、`LC_ALL=C` 与 SysV `.hash`。
- PRD 安装、启动、单主题更新和回滚见 [U 盘操作手册](../deploy/usb_pack/USB_DEPLOY_MANUAL.md)。宿主模拟器用 `instrument/deploy/watchdog_boot_dual.sh`。
- 单进程兼容入口 `cic_host_vm` 与原 7 套回归测试完整保留。
