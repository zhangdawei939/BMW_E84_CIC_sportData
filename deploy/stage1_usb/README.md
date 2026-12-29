# E84 CIC PRD Sprint 1 · U 盘部署包（单指标显示链路验证）

将本目录全部内容直接复制到 **FAT32 U 盘根目录**（保持目录结构不变）。

## 目录内容
```text
copie_scr.sh
E84-STAGE1-UI.TAG
README.md
SHA256SUMS
e84-stage1-ui/
  e84_stage1_entry.ksh
  e84_stage1_ui
```

## 校验与启动方式
1. 在电脑上进入本目录执行 `sha256sum -c SHA256SUMS`，确认全部通过。
2. 把本目录内容复制到 FAT32 U 盘根目录，在车机完全启动且驻车状态下插入手套箱 USB 口。车机的 USB 更新机制会解码并保存根目录 `copie_scr.sh`（`EncDecSH` 编码，明文源码见 `integration/e84-stage1-ui/e84_stage1_usb_entry.ksh`），随后自动执行：
   - `copie_scr.sh` 扫描 `/fs/usb0`～`/fs/usb2`，仅当 U 盘同时存在 `E84-STAGE1-UI.TAG` 和 `e84-stage1-ui/e84_stage1_entry.ksh` 时才调用后者；
   - `e84-stage1-ui/e84_stage1_entry.ksh` 将 `e84_stage1_ui` 拷到 `/tmp`（无 `/tmp` 时回退 `/dev/shmem`）运行 **10 秒**，显示单个实时指标 **`FRAMES`** 和进度条，随后自动卸载图层回到原厂 HMI。
3. 也可在车机 QNX shell 内手动执行：
   ```sh
   /bin/ksh /fs/usb0/e84-stage1-ui/e84_stage1_entry.ksh
   ```

## 安全边界
- 完全只读：不写 NOR Flash（`/mnt/EFS_RO`）、不写 HDD（`/mnt/hbdebug`）、不注册常驻插件、不重启 `HmiMain`。
- 不打开 `/dev/ipc/ioc/*` 或 `/dev/ndr/*`，不影响原厂 iDrive / PDC。
- 单实例锁（`e84-dash-ui`）；固定 10 秒自动退出；拔盘即退出。
- 车机根目录只能有一份 `copie_scr.sh`：旧 IOC 采集包的 `copie_scr.sh` 与本包不能同时生效；恢复采集请恢复旧入口与旧标记。

## 结果回查
每次运行会创建新目录 `E84_STAGE1_OUT`（或 `_1`～`_9`，不覆盖旧日志）：
- `STATUS.TXT`：`STARTED usb=...` → `DONE`（或 `ERROR exit=<rc>`）
- `STAGE1_UI.LOG`：系统版本（`QNX 6.3.2 HB_SH7785`）、`w x h`、`window16`、`STAGE1_LMGR_OPEN`、`frames`、`close_rc` 与退出码。

## 当前验证状态
- **已验证（QEMU）**：QEMU Build 72（原厂 `io-display` + `layermanager` + `HmiMain`）运行 10.079 秒提交 92 帧，`close_rc=0 rc=0`，退出后与原厂画面逐像素一致。
- **已验证（真车）**：驻车插盘后车机自动解码执行根目录 `copie_scr.sh`，无需手动调用；`1280x480`、`window16=0`、`STAGE1_LMGR_OPEN rc=0`，运行 10.498 秒提交 50 帧，`close_rc=0 rc=0`，退出后原厂画面恢复。U 盘只生成一个 `E84_STAGE1_OUT` 目录，即单次运行。
- **已知约束**：真车整帧提交约 200 ms/帧（4.8 fps），QEMU 约 110 ms/帧（9.1 fps）；后续多指标需按 ~5 Hz 预算设计，或改局部矩形提交。
- **待验证**：倒车影像优先权仲裁、异常终止（`kill -9`）后的画面自愈、多次插盘重复运行的稳定性；真车为单次测量，未做重复性统计。
