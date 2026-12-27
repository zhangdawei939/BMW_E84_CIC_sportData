# E84 CIC PRD Sprint 1 · U 盘部署包（单指标显示链路验证）

将本目录全部内容直接复制到 **FAT32 U 盘根目录**（保持目录结构不变）。

## 目录内容
```text
E84-STAGE1-UI.TAG
README.md
SHA256SUMS
e84-stage1-ui/
  e84_stage1_entry.ksh
  e84_stage1_ui
```

## 校验与启动方式
1. 在电脑上进入本目录执行 `sha256sum -c SHA256SUMS`，确认全部通过。
2. 接入你现有的统一 USB shell 启动入口（本目录只含明文第二阶段入口 `e84-stage1-ui/e84_stage1_entry.ksh`，不含自动执行外壳；`copie_scr.sh` 引导与编码工具参见 `deploy/usb_pack/reference/f1d/`）。
3. 车机完全启动且驻车状态下调用：
   ```sh
   /bin/ksh /fs/usb0/e84-stage1-ui/e84_stage1_entry.ksh
   ```
   入口会自动扫描 `/fs/usb0`～`/fs/usb2`，校验 `E84-STAGE1-UI.TAG` 后将 `e84_stage1_ui` 拷到 `/tmp`（无 `/tmp` 时回退 `/dev/shmem`）运行 **10 秒**，显示单个实时指标 **`FRAMES`** 和进度条，随后自动卸载图层回到原厂 HMI。

## 安全边界
- 完全只读：不写 NOR Flash（`/mnt/EFS_RO`）、不写 HDD（`/mnt/hbdebug`）、不注册常驻插件、不重启 `HmiMain`。
- 不打开 `/dev/ipc/ioc/*` 或 `/dev/ndr/*`，不影响原厂 iDrive / PDC。
- 单实例锁（`e84-dash-ui`）；固定 10 秒自动退出；拔盘即退出。

## 结果回查
每次运行会创建新目录 `E84_STAGE1_OUT`（或 `_1`～`_9`，不覆盖旧日志）：
- `STATUS.TXT`：`STARTED usb=...` → `DONE`（或 `ERROR exit=<rc>`）
- `STAGE1_UI.LOG`：系统版本（`QNX 6.3.2 HB_SH7785`）、`w x h`、`window16`、`STAGE1_LMGR_OPEN`、`frames`、`close_rc` 与退出码。

## 当前验证状态
- **已验证**：QEMU Build 72（原厂 `io-display` + `layermanager` + `HmiMain`）运行 10.079 秒提交 92 帧，`close_rc=0 rc=0`，退出后与原厂画面逐像素一致。
- **待验证**：真车出图、`window16` 行为与真车统一 USB 入口调用。
