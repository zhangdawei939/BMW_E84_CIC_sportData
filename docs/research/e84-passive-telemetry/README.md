# E84 CIC 被动遥测逆向结论与探针规格（Build 72）

## 结论（一句话）

**本地插件的 `CCdsProperty` 读取通道在本车 Build 72 上不可用（`0x4e66`/`0x4e67` 编码门禁），但已经从原厂固件反汇编出两条无需 MOIP 主动轮询、无需抢读 `/dev/ipc/ioc/ch4` 的直通被动/订阅接口：**

1. **`HmiMain` 进程内直订 `CPxyVehicle`（`FBlock 0x05`）**：绕开 `CCdsProperty` 编码门禁，被动遍历 `CSvcFactory::m_CreatedProxies`（`0x092fc550`）取单例，通过两个 4 寄存器包装函数订阅/退订（调用原厂 `MOST Notification.Set`）。
2. **`/dev/ndr/name` 与 `/dev/ndr/id`（`ndr` / `ch5` 惯导资源管理器）**：纯 POSIX `open(..., O_RDONLY | O_NONBLOCK)` + `read()` + `select()/poll()`，无自定义 `devctl`，直接读二进制传感器结构（陀螺仪 12 B、四轮脉冲 20 B、倒挡 8 B、温度 10 B、3D 加速度 20 B）。

**能否直接认定高频全通？还不能。** 离线静态分析已把 ABI、偏移、结构体大小和缩放系数钉死，但 **哪些 `FktID` 实车 V850 真正推送、更新频率是多少、以及 `CGearBox` 除 `0x02=R` 外的枚举语义**，必须上车跑一次只读探针确认。

---

## 目录说明

- `e84_telemetry_probe_spec.h`：可直接编译的 C99 探针接口规格头文件（已通过宿主 `gcc -std=c99 -Wall -Wextra -Wpedantic -Werror` 独立模式与 `-DE84_PROBE_WITH_POSIX` 检查，且结构体大小校验通过）。
- `scripts/`：SH-4 反汇编与分析脚本（已将本机绝对路径改为 `E84_HMIMAIN_ELF` / `E84_OCI_ROOT` 环境变量）。
- `evidence/`：关键反汇编片段与字段提取记录（不含原厂固件镜像、不含 `extracted/`、不含 `optA_ndr_client.txt` 噪声转储）。

> 目标固件：`CicHighAsn` `B1203-490-1143A Build 72 / Rev 66393`（QNX 6.3.2 SH-4 LE）；`HmiMain.elf` SHA-256 `0b767b6842e976bfb17f54328293d969b11a22ffab9855546896cebc77964a1d`。

---

## 已验证关键结果

### 1. `CPxyVehicle`（`FBlock 0x05`）订阅 ABI（`PROVEN`）

- 非 PIE 固定基址（`ET_EXEC`）：RX `0x08040000`（`0x0114a980`），RW `0x0918b980`，`DT_PLTGOT=0x09273164`。
- 被动单例查找：遍历 `*(E84ProxyListNode **)0x092fc550`（`+0x00=next`, `+0x08=proxy`），匹配 `fblock_id`（`+0x3a == 0x05`）与 `inst_id`（`+0x3b == 0x00`），连接态 `+0x58 == 2`。
- 关键 SH-4 调用约定坑：底层 `0x08d26888` 期望 `r4=sub+0x50, r5=obs, r6=obs, r7=忽略, stack[0..1]={pmf_pfn, pmf_delta}`；**请统一改用 4 寄存器包装函数**：
  - 订阅：`0x08e26030(subobj, ctx, (uintptr_t)cb, 0)`
  - 退订：`0x08e0923c(subobj, ctx, (uintptr_t)cb, 0)`
  - 回调（偶地址 `pfn` + `delta=0`）：`void cb(void *ctx, void *subobj)`

### 2. `CGearBox`（`0x228`）枚举证据

| 原始值 | 含义 | 证据等级 | 依据 |
| --- | --- | --- | --- |
| `0x02` | **R（倒挡）** | `PROVEN` | `CicHighAsnRoot` `'RGear active'`、两个 PDC 控制器、V2 实车录包 `5732:02` |
| `0x03` | P（驻车） | `INFERRED` | `CParkingBrakeProvider`（`0x0829621a..0x0829624c`）判 `(CHandBrakeLight_0x210 & 3) == 2 \|\| CGearBox == 3`；V2 结束于 `34384:03` |
| `0x01` | 保持态 / N? | `INFERRED` | PDC 早返回保持；V2 `5672:01`、`33534:01` |
| `0x05` | 前进 / D? | `INFERRED` | PDC 取消分支；V2 `19473:05` |

### 3. 已钉死的缩放系数（`PROVEN`）

- `0x500 CAccelerationVehicle`：12 位有符号（`> 0x7ff ? \| 0xf000`）× `0.025` m/s²
- `0x620 CSteeringAngleDriver`：`raw * 0.04395 - 1440.11` deg；角速度 `raw * 0.08789 - 2879.9` deg/s（`0xffff` 无效）
- `0x621 CCarSpeed2`：`raw >> 6`（`1/64` km/h）
- `0xcb8 CEngineTemperature`：`u8 - 48` °C（`b0` 水温 `PROVEN`；`b1` 油温 `INFERRED`）
- `0xcb9 CAngleAcceleratorPedal`：`raw * 0.39063` %
- `0xcbe CEngineSpeed`：`raw >> 2` RPM
- `0xccb` / `0xccc` 扭矩：`parse()` 校验有符号 `i16`，`CCdsProperty` 使用逻辑右移 `shlr`（`>> 1`）；负扭矩符号待实车确认

### 4. `/dev/ndr/name` 与 `/dev/ndr/id`（`PROVEN`）

- 传感器路径与 ID（来自 `etc/hfs.cfg`）：
  - `0x00021000` `/dev/ndr/name/sensor/Gyro/InternalGyro`（`12 B`）
  - `0x00021005` `/dev/ndr/name/sensor/WheelCounter/AllWheels`（`20 B`；同时发出 `0x21001..0x21004`）
  - `0x00021006` `/dev/ndr/name/sensor/ReverseGear`（`8 B`）
  - `0x00021008` `/dev/ndr/name/sensor/Temperature`（`10 B`，`temp_deg_c` 位于 `+6`，packed）
  - `0x00021009` `/dev/ndr/name/sensor/Accelerometer/Internal3Daccelerometer`（`20 B`）
- `ch5_hfs` tag 跳转表（`0x08062acc`）：`0x01=gyro`、`0x02=wheel`、`0x03=rev`、`0x05=0x08062750`、`0x0c=0x08061d10`、`0x0e=0x08061c74`、`0x0f=temp`、`0x10=3dacc`。
- `ch4`：`0xFADE` 同步标记与 TX `[seq, 0x80]` 前缀 `PROVEN`；RX 完整帧头/校验仍 `UNKNOWN`，禁止与 `CicHighAsnRoot` 并发抢读 `/dev/ipc/ioc/ch4`。

---

## 上车只读验证清单（待办）

1. 确认哪些 `CPxyVehicle` `FktID` 会把 `e84_subobj_is_valid()` 置 `1` 及实际推送频率（重点：`0x500`、`0x505`/`0x620`、`0x621..0x624`、`0x712`、`0xcb8`、`0xcb9`、`0xcbe`、`0xccb`、`0xccc`、`0xcce`、`0xccf`）。
2. 依次切换 `P / R / N / D / S / M`，记录原始 `0x228`、`0x22c`、`0xcc2`、`0x210` 锁定 `0x01`/`0x03`/`0x05`。
3. 核验 `0x712`、`0x622..0x624`、`0xc02`/`0xc09` 的 LSB、`0xcb8` `b1` 是否为机油温度，以及 `0xccb`/`0xccc` 收油门反拖时的符号行为。
4. 非阻塞读取 `/dev/ndr/name/sensor/*`，核验刷新率、四轮顺序（FL/FR/RL/RR）及陀螺仪/加速度计正负方向。

---

## 本次归档边界

- 未包含原厂固件镜像与提取二进制（`extracted/`、`ifs_out/`、`*.ifs`）。
- 未修改本仓库已有代码、部署包及工作区原有 44 项未提交改动。
- 未生成或封装 `copie_scr.sh` 触发脚本。
- 宿主已验证 `gcc -std=c99` 语法与结构体尺寸；未安装 `sh4-unknown-nto-qnx6.3.2-gcc`，未跑 SH-4 目标机编译。
