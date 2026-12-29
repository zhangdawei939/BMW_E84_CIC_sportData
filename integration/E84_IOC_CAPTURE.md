# E84 CIC 输入采集

## 可复用的公开证据

- **iDrive。** 上游 `p_ch4` 给出了 CIC `/dev/ipc/ioc/ch4` 的读法和事件格式。F13 原厂 CIC 的公开旋钮实录可用于回放，按压和 `OPTION` 的编码也见独立的 `cicinput` 实现记录。开发 iDrive 解码可以从这些资料开始，实车验收时再确认 E84 的兼容性。[协议与样本说明](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/docs/research/CH4-WIRE-FORMAT.md) · [F13 原始录包](https://github.com/DotRhAM/bmw-cic-emulator/tree/4461d4fd546266db95a0226d46f5c3391d752e3a/firmware/profiles/f13-us/recordings/ch4)
- **倒挡与 PDC。** F13 实测记录关联了 `05:00 / 0x22C = 02` 与 `C0:03 / 0xC22 = 05 01`，也记录了 `0xC22 = 00 00` 关闭 PDC 页的情况。E61 固件 DBC 给出车身 K-CAN 的候选信号，例如 `0x304` 挡位、`0x3B0` 倒挡和 `0x24A` PDC。这些资料涉及不同车型和通信层，需要 E84 的只读记录确认车机侧信号。公开的 `ch2`、`ch5` 早期抓包本身也有通道标签歧义。[F13 实车记录](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/docs/research/LEDGER.md#L228-L238) · [E61 DBC](https://github.com/mihaigabriel620/BMW-E-Series-CIC-CAN-Bus-Database/blob/494fbbcf7baac114bc033e8a6237df09c13cef6c/BMW_CIC_2.0.dbc) · [ch2/ch5 证据边界](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/docs/research/CH5-CH2-PROTOCOL-ANALYSIS.md#0-provenance-caveat--read-this-before-trusting-the-filenames)
- **常规遥测。** 开源 Sport Data 有 E84 的 `mtp03` 接入记录和 N47 温度、转速回放，使用诊断请求读取。这些证据适合参考诊断路径，现有 PRD 采用被动监听，仍需要确认被动通道能提供哪些字段。[Sport Data 车型验证表](https://github.com/wangshihao0726-lang/bmw-cic-sport-data/blob/e5e4247ce2204971ac0926ff6c3200cd5adf3dda/README_ZH.md#L50-L69)
- **本车后续证据。** 两轮录包都没有 `05:00 / 0x22C`；V2 的 `0x228` 有换挡相关变化，但还不能证明绝对挡位。`0x232` 的六字节变化与 PDC 阶段重叠。本车 Build 72 的本地插件 CDS 读取与订阅是空实现，隔离 QNX 的独立挡位、车速和转速请求没有回调。应另找被动来源；继续采集相同 IOC 通道不能验证这条 CDS 路径。[本车固件与探针记录](../docs/E84_PARKING_HANDOFF.md#本车固件的被动遥测接口)

## 在 E84 车机运行

从仓库根目录使用已配置的 SH‑4/QNX 工具链构建。

```sh
make -C instrument qnx-ioc-capture
```

将 `instrument/build/ioc-capture/` 中的工具和脚本放进 FAT32 U 盘的 `ioc-capture/` 目录。在车机 QNX shell 里运行下列命令，按实际挂载路径替换 `/fs/usb0`。

```sh
ksh /fs/usb0/ioc-capture/e84_ioc_capture.ksh
```

车辆保持停稳，挂挡全程踩住制动。按终端提示在同一轮记录里保持基线、挂入 R、退出 R。配有独立 PDC 键时，再分别开关一次 PDC。整轮约 32 秒。按 Ctrl+C 可结束采集。

脚本将 `e84-ioc-capture.log` 写到自身所在目录。再次采样时，可在命令末尾指定新文件名，例如 `e84-ioc-capture-2.log`。带回日志，并注明没有执行的动作、与提示明显错开的动作及原厂 PDC 画面是否出现和消失。

程序为 IOC 的 `ch2` 至 `ch8` 各开一个独立的只读通道。每条记录包括实际路径、相对于同一启动时刻的时间、字节数和十六进制原文。跨通道对照时按时间字段排序。每路最多记录约 1 MiB 原始数据。`cue` 是操作提示时间，`summary` 给出每路数据量、读取超时数、最长采样间隔和是否采完整轮。若 `ch4` 没有数据或提前结束，程序返回失败并保留日志。

## 生成免 shell 的 U 盘包

从仓库根目录构建，`CIC_USB_ENCODER` 指向现有 CIC 工具工作区里的 `car/usb/encode.py`。压缩包产出在 `instrument/build/E84_IOC_AUTO_USB.zip`。车上使用步骤见 [自动采集说明](E84_IOC_USB_README.md)。

```sh
make -C instrument qnx-ioc-auto-usb CIC_USB_ENCODER=/absolute/path/to/bmw-cic-emulator/car/usb/encode.py
```
