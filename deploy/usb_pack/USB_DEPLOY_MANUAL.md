# BMW E84 CIC 运动仪表：PRD U 盘部署与回滚

**这是 QNX 6.3.2 / SH‑4A 离线验证包，尚不能用于实车刷写。** 当前缺少经验证的自动热插拔入口和独立安全遥测。Build 72 原厂 HMI 缓存可供九套主题显示使用；在没有独立 `REAL_KCAN` 数据时，原厂 HMI 保持显示权。模拟遥测请使用宿主模拟器构建或 `DEV` 分支。

## 1. 两个独立的 FAT32 验证布局

- `E84_INSTALL_OFFLINE.zip`：`run_installer.ksh` 调起临时菜单。默认 **Close**；选中 **Install dashboard** 或 **Roll back dashboard** 后进入第二页，默认 **Cancel**，须另外旋到 **Confirm** 并按下。`BACK` 直接退出。菜单要求独立且新鲜的 P 挡、取整前确认的零车速和关闭的 PDC 页面证据；发现疑似换挡、PDC、输入异常、拔盘或数据失效即关闭。确认后在目标文件系统暂存并逐字节校验，完成后启用 HDD 仪表和 **Sport Data** 插件。安装脚本不重启 HMI。
- `E84_RECOVERY_OFFLINE.zip`：`run_recovery.ksh` 直接禁用并回滚；无需菜单、IOC 或仪表进程。仪表已占用显示资源时，安装菜单不会打开，请使用独立恢复入口。它只处理本项目标记过的 HDD 文件和菜单注册，能重复运行。

两个 ZIP 分别解压到隔离测试环境的 FAT32 介质根目录，各自在解压根目录执行 `sha256sum -c SHA256SUMS`。两种标签不得放在同一介质。验证环境将介质挂载到 `/fs/usb0`，从 QNX shell 启动相应的 `run_*.ksh`。安装菜单还需要验证环境发布已知的挡位和车速测试数据，当前 PRD 后端不会满足这一条件。ZIP 不含自动执行入口；插到实车上不会自动运行。旧的采集盘不要混用。

## 2. 在电脑上校验已有的 shell 验证包

在电脑上进入 `deploy/usb_pack/e84_dash/`，运行 `sha256sum -c SHA256SUMS`，确认所有文件均通过。包内含两个二进制、九个主题、安装／启动／回滚脚本及供宿主使用的 ELF 审计工具。

## 3. 在隔离 QNX 环境中直接验证安装和启动

以下使用安装验证 ZIP，并假设 U 盘挂载在 `/fs/usb0`，`/mnt/hbdebug` 和隔离环境的 `/usr/Hmi/data/ro/Plugins` 可写。应使用副本进行验证。安装使用独立目录 `/mnt/hbdebug/e84_dash_prd` 和 `Plugins/E84`，拒绝覆盖已有安装或同名插件。退出此前手工启动的旧版仪表后执行：

```sh
/fs/usb0/e84_dash/e84_deploy_lock /fs/usb0/e84_dash/install_prd.sh /fs/usb0/e84_dash
```

在允许加载原生插件的验证环境中，HmiMain 下次启动后可从 **Vehicle Information → Sport Data → Open Dashboard** 调用 HDD 启动器，无需保留安装介质。入口注册不改 OEM 菜单文件或车辆编码。启动器只读附着匹配的 Build 72 HmiMain，将有效缓存发布到 `/dev/shmem/e84_hmi_cache_v2`；独立遥测使用 `/dev/shmem/e84_telemetry_v2`。`--check-vehicle-ready` 只接受新鲜的 `REAL_KCAN`。当前点开后仍留在原厂页面。若要单独验证启动器的诊断路径，可在隔离 QNX 中运行 `ksh /mnt/hbdebug/e84_dash_prd/watchdog_boot_dual.sh`。

QEMU 使用原厂 E84 HmiMain（Build 72 / Rev 66393）、隔离可写磁盘、合成 `REMOTE_HMI` 编码和模拟 iDrive／MOST。已验证免安装介质启动菜单、HDD 启动器只读附着，以及独立恢复后保留用户偏好、下次 HMI 启动入口消失。该模拟环境没有有效的车辆缓存字段。本车实际编码、插件目录可写性、USB 热插拔执行和独立恢复入口尚未验收。

## 4. 更新单个主题

在装有 Bash、`readelf` 和 QNX SH‑4 `objdump` 的电脑上审计单个 `.so`。`OBJDUMP` 可指向匹配的可执行文件：

```sh
bash audit_sh4_elf.sh --require-fpchg new_theme.so
```

审计通过后，把主题复制到 U 盘，然后在 QNX 上更新。临时文件与目标必须都放在 HDD 上；QNX 6.3.2 的 `/dev/shmem` 不支持 C `rename()`。

```sh
state=/mnt/hbdebug/e84_dash_prd
cp /fs/usb0/new_theme.so "$state/themes/.new_theme.tmp" &&
chmod 0755 "$state/themes/.new_theme.tmp" &&
mv -f "$state/themes/.new_theme.tmp" "$state/themes/new_theme.so" &&
echo RESCAN > "$state/.input.tmp" &&
mv -f "$state/.input.tmp" "$state/input"
```

文件输入为每行一个标记，例如 `OPTION`、`CW`、`PUSH`、`BACK`、`RESCAN` 或 `RESUME`，由适配器在 HDD 上发布。已有对应输入适配的环境也可从 `Themes` 菜单重扫。`Display & Perf` 的 **Grid Margins** 只调整校准网格，各主题的布局由主题本身定义。

## 5. 让权和回滚

- R 挡、疑似倒车、PDC 页面开启或显示期间输入失联时，UI 停止提交画面并交回原厂。同批出现停车信号与 `OPTION` 时，停车信号优先。疑似倒车后须收到更新的独立非 R 样本，确认 PDC 页面已关闭，再按一次 `OPTION` 切回。PDC 灯仍亮但页面关闭不妨碍恢复。文件 `RESUME` 用于未连接物理 IOC 的诊断运行。仪表已可见时，新的 `OPTION` 恢复普通菜单功能。
- 创建 `/mnt/hbdebug/e84_dash_prd/disabled.flag` 可停止由 PRD 启动器运行的双进程，并阻止再次启动。
- 在隔离 QNX 中，用独立恢复盘执行 `ksh /fs/usb0/run_recovery.ksh`。它先持久化禁用标记，撤销本项目的 Sport Data 注册，再等待仪表释放锁并移除包内固定文件，保留用户偏好、诊断和额外主题。如果恢复时找不到 HDD 安装目录，脚本仍会撤销带有本项目标记的菜单注册；若 HDD 之后恢复可见，再运行一次恢复以清理 HDD 上的安装。HmiMain 下次启动时入口消失；若仍占用插件 `.so`，重启后再运行一次恢复。恢复完成后可在原目录直接重装。拷贝期间断电会留下禁用标记；请先运行恢复再重装。旧版 `/mnt/hbdebug/e84_dash` 和其他原厂插件不受影响。
