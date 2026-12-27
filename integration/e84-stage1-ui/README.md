# E84 CIC 阶段 1：最小单指标显示链路验证

只验证一条最小链路：**已有 shell 入口 → 启动 SH-4A 绘图程序 → `layermanager` / Carmine 上屏显示单个实时指标（`FRAMES`）→ 10 秒后自动释放图层回到原厂 HMI → 日志与状态写回 U 盘**。

## 安全边界
- 不写 NOR Flash（`/mnt/EFS_RO`），不写 HDD（`/mnt/hbdebug`），不注册常驻插件，不重启 `HmiMain`。
- 不打开 `/dev/ipc/ioc/*` 或 `/dev/ndr/*`，不影响原厂 iDrive / PDC。
- 单实例锁（`e84-dash-ui`）；固定 10 秒自动退出（`-d` 限 `1..30`）；带 `-t <tag>` 拔盘即退出。

## 文件
- `e84_stage1_ui.c`：单指标最小绘图程序（`1280×480`，10 Hz 刷新 `FRAMES` 与进度条）。
- `e84_stage1_entry.ksh`：CIC ksh 兼容入口（自动扫 `usb0..usb2`、不覆盖旧日志、拷到 `/tmp/e84_stage1_ui` 执行、写 `STATUS.TXT` 和 `STAGE1_UI.LOG`）。
- `e84_stage1_usb_entry.ksh`：U 盘插盘自动触发外壳明文源码；车机 USB 更新机制会解码并执行根目录 `copie_scr.sh`，该外壳校验 `E84-STAGE1-UI.TAG` 后转调 `e84_stage1_entry.ksh`。
- `encode_copie_scr.py`：与车机 `EncDecSH` 字节一致的 PRNG XOR 编解码器。
- 退出码：`0` 正常完成，`2` 参数错误，`3` 缺失标记，`5` 图层锁占用，`10` 图形初始化失败，`11` 分辨率不符，`12` `lmgr_open` 失败，`13` 提交失败，`14` 关闭失败，`15` 拔盘中止，`130` 信号中断。

## 重新生成 U 盘根目录 `copie_scr.sh`
```sh
python3 integration/e84-stage1-ui/encode_copie_scr.py \
  integration/e84-stage1-ui/e84_stage1_usb_entry.ksh \
  deploy/stage1_usb/copie_scr.sh
```
