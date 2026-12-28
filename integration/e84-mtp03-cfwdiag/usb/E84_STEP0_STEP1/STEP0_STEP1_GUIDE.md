# E84 X1 (N20 / MEVD17.2.4 / CIC HIGH) Step 0 + Step 1 实车跑通指南

本压缩包用于**零风险跑通全链路**：先用官方现成工具完成 Step 0 实车冒烟测试，再直接把本包里已编译好的 SH-4 插件 `plugins/e84f1/` 放进同一个 U 盘，完成 Step 1 自己的程序上车跑通。

## 包内文件说明

- `plugins/e84f1/app.so`：已交叉编译并通过 CFW 合约校验的 SH-4 QNX 独立进程插件（只导出 `cfw_app_query`，零 `DT_NEEDED`，SysV `.hash`）。
- `plugins/e84f1/plugin.ini`：插件清单（挂在 CIC `Multimedia -> E84 F1 MVP` 菜单下）。
- `MEVD1724.profile`：适配 E84 N20（Bosch MEVD17.2.4）的只读诊断配置文件，Step 0 直接用。
- `src/app.c` 与 `build_e84f1.py`：Step 1 源码和编译脚本，后续迭代直接在 `src/app.c` 上改。

## Step 0：30 分钟零代码实车冒烟（确认 CIC 与 N20 DME 通道可用）

1. **开启 CIC 刷写前提（仅需一次）**
   - 用 BimmerCode（或 NCS Expert）进入 `HU_CIC -> 3000 HMI`，将 `REMOTE_HMI` 改为 `aktiv` 并写入保存，等待主机重启完成。
2. **准备 U 盘**
   - 准备一个 **FAT32** 格式 U 盘，插**副驾手套箱 USB 口**（不要插扶手箱）。
   - 从 GitHub 下载 `cic-plugin-framework`（CFW）和 `cic-live-monitor` 的官方 Release 包，按 CFW 说明解压到 U 盘根目录。
   - 把本包里的 `MEVD1724.profile` 复制到 U 盘 `cic-live-monitor` 对应的配置目录（按官方 README 放置）。
3. **上车安装与 5 项验收**
   - 通电（建议着车或外接稳压电源），插入手套箱 USB，按屏幕提示完成安装并重启 CIC。
   - 验收以下 5 点：
     1. CIC `Multimedia` 菜单中出现插件入口。
     2. 打开后 1280×480 宽屏显示正常（无花屏/拉伸）。
     3. 挂倒挡（R 挡）触发 PDC / 倒车影像时，画面自动让出；退回 P/D 挡后可恢复。
     4. `MEVD1724.profile` 能读到实时 **RPM、冷却液温度、进气温度、扭矩**。
     5. 拔插日志/卸载流程正常，能够导出 `CFWLOGS/`。

## Step 1：跑通你自己的 `e84f1` 独立进程插件

Step 0 跑通后，无需重新刷写底层框架，也不碰 `HmiMain`：

1. **把插件放进 CFW U 盘**
   - 将本包中的整个 `plugins/e84f1/` 文件夹（内含 `app.so` 和 `plugin.ini`）复制到同一个 CFW 安装 U 盘的 `plugins/` 目录下。
2. **手套箱 USB 更新插件**
   - 插回副驾手套箱 USB，按提示更新插件列表（因为 `type=app` 运行在 CFW 隔离的 `cicfw-app` 子进程中，即使异常也只会结束自己，绝不会导致 CIC 重启或黑屏）。
3. **上车验证**
   - 打开 `Multimedia -> E84 F1 MVP`。
   - 界面包含 1 个 RPM 仪表 + 5 张只读数据卡（`RPM`、`Coolant`、`Intake`、`Torque`、`Oil Temp`）+ 3 个 iDrive 菜单项：
     - `Auto 1Hz: ON/OFF`：开关 1Hz 自动轮询。
     - `Read Once`：手动触发单次只读查询。
     - `Status: Summary / Raw Hex`：在底部状态栏切换摘要模式与**原始十六进制报文模式**（直接显示 `rc`、`nrc`、报文长度、前 6 字节和机油 DID 结果，方便实车排错）。
4. **查看实车日志**
   - 导出 U 盘中的 `CFWLOGS/e84f1/plugin.log`，里面会记录前 5 次完整轮询结果以及任何错误码变化，把这份日志发回来即可直接进入 Step 2（换装 F1 11 卡片自定义界面与高频数据）。
