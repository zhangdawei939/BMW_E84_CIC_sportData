# E84 CIC 被动探针 · V2 / V3 验证包

只读采集 `/dev/ndr/name` 的陀螺、四轮计数、倒挡指示、温度和三轴加速度，保存原始数据及每路读取统计。它不注册常驻菜单，不打开 OEM IOC 通道，不重启或向 HmiMain 加载代码，也不主动发诊断请求。旧 CPxy/MOIP 源码留在工作区作为历史研究，未装入本包。NDR 样本仍需独立验证物理含义、单位、轮序和实车速率；非 R 不代表 P。

V3 字段有效性探针（`E84_FIELD_PROBE_V3_VALIDATION.zip`）是另一份独立包，测量两条候选数据通道在实车上实际能拿到什么字段，不做 NDR 采集，详见文末 V3 章节。两包互不依赖，可分别制作 U 盘。

## 隔离 QNX 验证

在解压后的 `e84-passive-probe/` 下执行 `sha256sum -c SHA256SUMS`。把介质挂到 `/fs/usb0` 的隔离环境中可调用 `ksh /fs/usb0/e84-passive-probe/e84_probe_usb_entry.ksh`；入口要求根目录有 `E84-FULL-PROBE-V2.TAG`。也可运行 `ksh e84_passive_probe.ksh -o /fs/usb0/e84-validation -d 10 -r /absolute/mock-ndr`，或用 `-n` 禁用显示。输出位置须允许创建目录。正式用户流程仍要求只开 `REMOTE_HMI` 后热插手套箱 USB，此验证包没有自动触发，不能用作实车交付。

## 显示与结果

- 只有已有的独立被动遥测生产者提供新鲜 P、取整前确认的零车速和关闭的 PDC 页面时，才显示驻车指导，且全过程复核。任何条件丢失、PDC 活跃、倒挡、显示故障或拔盘都会结束本次提示。提示退出后不会自动恢复。当前原车没有这样的生产者时只采集、不上屏；没有验证实车自动弹窗。
- 输出目录为 `E84_FULL_PROBE_OUT` 或 `_1` 至 `_9`；十个都占用则拒绝开始。保留旧日志；单实例运行。
- `STATUS.TXT` 起始为 `STARTED`；终态是 `NDR_CAPTURED`（五路均有多个尺寸正确且间隔可测的样本，没有读错误或 EOF）、`NDR_PARTIAL`、`NDR_EMPTY`、`INTERRUPTED` 或 `ERROR`。对应退出码为 0、4、3、130 或 1。并发拒绝为 5，无效参数为 2。`NDR_CAPTURED` 不表示信号映射或采样率已经验收。
- `SYSTEM.LOG` 记录运行配置和系统标识；`NDR.LOG` 记录收样及汇总。只有日志与结果文件同步返回成功后，主控才允许界面提示可拔盘。若无屏幕提示，隔离验证以进程退出及介质上的文件为准。意外拔盘或写入失败可能只有部分日志、没有终态，请保留已有文件。

## V3 字段有效性探针

目的是在写运动仪表代码之前，先实测两条候选数据通道在实车上各能拿到哪些字段、有效性标志是否真的置位、刷新间隔多少，据此决定每个信号走哪条通道。

- **OEM HMI 缓存**：按 Build 72 `CPxyVehicle` 子对象布局，通过 `/proc/<pid>/as` 只读读取转速、车速、踏板、方向盘角、扭矩、车辆加速度、挡位、水温 8 个字段。每个字段分别统计读取成功、vtable 匹配、`m_fktId` 匹配、`m_valid` 置位四项，并记录原始字节。找不到已连接车辆时，额外只读转储 `CSvcFactory::m_CreatedProxies` 链表，并定位未连接的 `CPxyVehicle` 对象做结构扫描（28 个子对象偏移的实际 `m_fktId` 与 `m_valid`），用于区分"链表为空""对象不匹配""对象存在但未连接"。
- **MOIP 只读诊断**：连接 `127.0.0.1:10200`，Tester 地址 `0xF7`，只发 `0x1A`/`0x21`/`0x22` 三类只读服务，共 17 条查询（DME `0x12`、EGS `0x18`、IKE `0x60`）。逐条记录状态、NRC、延迟、陈旧帧数与响应字节。

安全边界：不写 NOR，不接管屏幕，不注册菜单项，不查询 VIN，不发任何写服务或会话控制。探针只读，拔盘即终止。

### 运行

```
ksh /fs/usb0/e84-passive-probe/e84_field_probe_usb_entry.ksh
```

入口要求 U 盘根目录有 `E84-FULL-PROBE-V3.TAG`。默认时长 20 秒、采样间隔 100 ms；输出目录 `E84_FIELD_PROBE_OUT`（占用时顺延 `_1`..`_9`），单实例运行。可在隔离环境直接调 `e84_field_probe -d <秒> -i <间隔ms> -H <hmi_pid> -o <已存在目录>`。

### 输出

- `HMI_FIELDS.CSV`：`sample,ms,field,read_ok,vtable_ok,id_ok,valid,raw_hex` 逐样本逐字段。
- `MOIP.CSV`：`round,ms,tag,ecu,req_hex,state,nrc,latency_ms,stale,resp_hex` 逐轮逐查询。
- `SUMMARY.TXT`：运行配置、HMI 进程与已连接 `vehicle` 指针、采样间隔均值/最大值、每字段成功与变化次数；`hmi_vehicle_object`（未连接时也定位 `CPxyVehicle` 对象及其 `conn_state`）、`hmi_object_fields`（8 个字段的偏移、期望与实际 vtable/`m_fktId`、`m_valid`、原始字节）、`hmi_object_scan`（规格内 28 个子对象偏移的实际 `m_fktId` 与 `m_valid`）、`hmi_proxy_head`/`hmi_proxy_nodes`（`CSvcFactory::m_CreatedProxies` 只读转储）；以及每查询成功/NRC/超时/延迟统计。
- `STATUS.TXT` 终态与退出码：`FIELDS_CAPTURED`=0（两条通道都有有效数据）、`FIELDS_PARTIAL`=4（只有一条）、`FIELDS_EMPTY`=3（都没有）、`ERROR`=1（写盘失败）、参数错误=2、`INTERRUPTED`=130、并发拒绝=5。

`FIELDS_CAPTURED` 只表示拿到了数据，不表示字段含义、单位或量程已经验收；量程与单位须结合原始字节与实车读数另行确认。

### 制作

```
cd instrument && make qnx-field-probe
```

产出 `build/E84_FIELD_PROBE_V3_VALIDATION.zip`。仓库内 `SHA256SUMS` 是 V1 历史清单，不要用它校验 V2/V3 包；每个 zip 内的 `e84-passive-probe/SHA256SUMS` 才是对应包的清单。

### 模拟器复核

`make qnx-field-probe` 要求 `qnx6-sh4-gcc` 在 PATH 上。社区工具链装在 OCI 根内时，用 `bwrap` 把仓库和输出目录绑进去再编译（`-lsocket` 必需，QNX 的 socket 在 `libsocket.so.2`）：

```
bwrap --bind "$OCI_ROOT" / --dev /dev --proc /proc --tmpfs /tmp \
  --bind "$REPO" /work/repo --bind "$OUT" /work/out \
  --setenv PATH /opt/qnx6-sh4/bin:/usr/bin:/bin --setenv LC_ALL C /bin/sh -c '
    cd /work/repo && qnx6-sh4-gcc -std=c99 -O2 -D_QNX_SOURCE -ml -m4a \
      -matomic-model=hard-llcs -Iinstrument/include -Wall -Wextra -Werror \
      -Wl,--hash-style=sysv instrument/src/e84_moip_ro.c instrument/src/e84_hmi_cache.c \
      instrument/src/f1_config.c integration/e84-passive-probe/e84_field_probe.c \
      -lsocket -lm -o /work/out/e84_field_probe'
```

QEMU（`-M r2d -cpu sh7785`，载入原厂 startup 与 IFS）能把探针跑在真实 Build 72 HmiMain 上，用来复核读取链路和结构常量，但拿不到车辆数据：模拟环境没有 MOST/IPC 车辆通道，`CPxyVehicle` 对象存在而 `conn_state=0`，所有字段 `m_valid=0`。MOIP 同样无法在模拟器验证（guest 以 `-nic none` 运行，10200 无监听）。字段有效性与刷新率仍须实车测量。
