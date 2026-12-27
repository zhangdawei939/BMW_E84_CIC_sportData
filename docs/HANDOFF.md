# BMW E84 CIC SportData 交接手册

适用对象是第一次接手项目、需要从空白 Ubuntu 或 Windows 11 WSL2 环境开始的维护者。所有设备操作均限于离线模拟器。完成宿主测试、上游模拟器冒烟测试、E84 原厂菜单和 E84 快照联调是四个独立的验收结果，请分别记录。

## 1. 先确认交付范围

| 阶段 | 输入 | 通过标准 |
| --- | --- | --- |
| A. 宿主测试 | 本仓库和 Ubuntu 工具链 | Bash 安装、审计、回滚测试通过 |
| B. 上游冒烟 | 上游仓库、工具链和示例输入 | F13 示例出菜单并捕获截图 |
| C. E84 原厂菜单 | 车主授权的 E84 dump、本地 profile 和兼容组件 | 1280×480 原厂菜单截图，串口记录 HmiMain 启动 |
| D. E84 集成 | 本地 E84 验收工作包、严格审计的 SH‑4 ELF、只读基线和写时复制快照 | 原厂与仪表同 guest，iDrive、模拟 PDC、看门狗、部署与回滚全部有运行证据 |

公开仓库足够执行 A。B 可从零搭建，但需要自行获得授权 SDK。C 另需车主授权的 E84 文件。D 的脚本已公开，原厂 IFS、工具链工作区和运行配套文件由项目维护者通过授权渠道交接。只有公开仓库和通用 SDK 的情况下，可以先完成 A 和 B，不能声称已经复现 C 或 D。此前完成的 E84 验收使用原厂 QNX 6.3.2 运行时、社区 SH‑4 GCC 13.5.0、QEMU 11.1.4 和模拟 HAL。

## 2. 安装宿主环境

Windows 11 用户先在管理员 PowerShell 执行 `wsl --install -d Ubuntu`，重启后进入 Ubuntu。原生 Ubuntu 用户直接在终端继续。源码、容器工作区和磁盘快照都放在 Linux 文件系统。Windows 盘符挂载位置仅作为输入来源。GUI 需要 WSLg，若 `DISPLAY` 或 X11 socket 不可用，可用 headless。

```bash
sudo apt-get update
sudo apt-get install -y git curl ca-certificates rsync ripgrep build-essential   ninja-build pkg-config libglib2.0-dev libpixman-1-dev libpng-dev flex bison   libslirp-dev libgtk-3-dev python3-venv python3-pip p7zip-full tar patch qemu-utils
printf 'DISPLAY=%s\n' "${DISPLAY:-}"
ls /tmp/.X11-unix 2>/dev/null || true
mkdir -p "$HOME/e84-lab"
cd "$HOME/e84-lab"
git clone https://github.com/zhangdawei939/BMW_E84_CIC_sportData.git sportdata
```

执行 Docker SDK 路径时，确保 Ubuntu 可访问 Docker Engine，或已打开 Docker Desktop 对该 WSL 发行版的集成。用 `docker ps` 确认守护进程可用。记录 `uname -a`、`gcc --version`、`python3 --version`、`docker version` 和两份仓库的 `git rev-parse HEAD`。

## 3. 阶段 A：验证宿主源码

```bash
cd "$HOME/e84-lab/sportdata/instrument"
LC_ALL=C make rollback-test
LC_ALL=C make smoke
LC_ALL=C make test
```

单独运行宿主仪表样例可执行 `make vm`。若样例因本机显示或 fixture 路径退出，先检查 Makefile 和项目 README 中的运行目录。回滚测试的通过标志是 `ALL SHELL DEPLOYMENT, TRANSACTIONAL ROLLBACK & AUDIT TESTS PASSED!`。宿主回滚套件有专门的 `--allow-host-sim` 用例，实际 QNX ELF 审计禁止使用该参数。

## 4. 阶段 B：构建上游 F13 冒烟环境

```bash
cd "$HOME/e84-lab"
git clone https://github.com/DotRhAM/bmw-cic-emulator.git bmw-cic-emulator
cd bmw-cic-emulator
git checkout 4461d4fd546266db95a0226d46f5c3391d752e3a
git submodule update --init --recursive
```

通过获授权的渠道取得 QNX Momentics 6.3.2 Linux ISO。先验证 ISO，再提取 JAR，两个校验任一失败都停止：

```bash
cd "$HOME/e84-lab/bmw-cic-emulator"
ISO=/absolute/path/to/6.3.2-linux-200709062316.iso
printf '%s  %s\n' 6b667a8dacff27faf95de9eff5341266b5b4d151333d0777247b7517b0e6d038 "$ISO" | sha256sum -c -
mkdir -p third_party/downloads/sdk-import
7z x "$ISO" qnx_linux_setup.jar -o"$PWD/third_party/downloads/sdk-import"
JAR="$PWD/third_party/downloads/sdk-import/qnx_linux_setup.jar"
printf '%s  %s\n' 9b0de18479d53c9aaa00dc297a9a902261ea99775057a6bee6e4c9fe45c3efa0 "$JAR" | sha256sum -c -
python3 third_party/qnx632-openssh/extract_qnx632.py "$JAR" third_party/downloads/qnx632-sdk
docker build --platform linux/386 -t bmw-cic-sh4-sdk:qnx632 sdk/
python3 -m venv .venv
.venv/bin/pip install -e .
.venv/bin/cic qemu build
.venv/bin/cic image build
.venv/bin/cic run lab --headless --fresh
```

在第二个终端检查状态、截屏、退出。冷启动可能几分钟。

```bash
cd "$HOME/e84-lab/bmw-cic-emulator"
.venv/bin/cic ctl --unit lab status
.venv/bin/cic ctl --unit lab shot menu
.venv/bin/cic ctl --unit lab quit
```

截图应能看到 F13 示例菜单，分辨率为 1280×480。上游 F13 镜像冒烟不同于本项目无网卡 E84 验收。详见 [上游 WSL 构建文档](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/docs/windows-wsl.md)。

## 5. 阶段 C：验收本车 E84 数据与菜单

1. 维护者提供车主授权的 `CICDUMP` 和已知正确的原始哈希清单。将 U 盘内容复制到私有工作区，例如 `~/e84-lab/private/CICDUMP`。核对 `_DONE.txt` 的结尾是 `CICDUMP complete`。
2. 检查分区的实际大小并与清单比对。以下命令只读取源文件，用于核对大小和生成本次副本指纹；自行计算的指纹不能独立证明备份来源。
3. 建立本地模板。按上游 Larger EFS dumps 流程调整 `needs.txt` 中所有发生变化的字节数，并设置 `profile.json` 的 `flash.windows.efs.size` 为 `67108864`。已验收 E84 的 `fs0p3.img` 是 46,661,632 字节。按模板需求从本车 dump 准备 `EFS_RO` 文件，不能套用别的车型的编码、MTP 状态或持久化数据。
4. 使用 Python importer 指定模板。CLI 的 `firmware import` 不接受 `--template`。import 后逐项核对本地 profile 输出和镜像构建结果。

```bash
DUMP="$HOME/e84-lab/private/CICDUMP"
tail -n 1 "$DUMP/_DONE.txt"
stat -c '%n %s' "$DUMP"/flash/fs0p{1,2,3,5,6}.img
(cd "$DUMP" && sha256sum flash/fs0p{0,1,2,3,4,5,6,7}.img) > "$HOME/e84-lab/private/e84-input.sha256"
cd "$HOME/e84-lab/bmw-cic-emulator"
E84_PREPARED_DUMP=/absolute/path/to/prepared-e84 \
E84_TEMPLATE=e84-local-template \
.venv/bin/python - <<'PY'
import os
from emulator.cic import firmware
firmware.import_dump(os.environ['E84_PREPARED_DUMP'], 'e84', template=os.environ['E84_TEMPLATE'])
PY
.venv/bin/cic image build --profile e84
```

本次完成的 E84 guest 采用独立的本地镜像组装方式，读取原厂 startup、procnto、libgf、libffb 和 HmiMain，仅模拟必要的编码、显示适配和 MTP 服务。上游 import 成功只说明输入通过处理。验收本车菜单要在本地 E84 guest 中保存 HmiMain 串口日志和 QMP 画面。仅使用隔离运行命令，在 QEMU 参数中核对 `-nic none`。

## 6. 阶段 D：接收并验证 E84 工作包

公开仓库没有重分发 E84 运行工作包。请维护者提供以下原始输入或可重建的本地副本，以及匹配的 SHA‑256：

| 项目 | 位置或核对点 |
| --- | --- |
| 有匹配版本的上游模拟器 | Linux 工作区根目录下的 `bmw-cic-emulator/`，已创建 `.venv` |
| E84 只读原始分区 | `baseline/CICDUMP/flash/` |
| E84 解包与镜像模板 | `prepared/`、运行目录上一级的 `minimal-e84/tree/` 和启动前缀；以构建脚本读到的路径为准 |
| 显示、编码和输入组件 | 与已验收镜像匹配的 `devg-qsm501.so`、本地编码、MTP 和串口桥及配置 |
| QNX 仪表构建资料 | 社区 SH‑4 GCC 13.5.0 的工具链来源／版本、运行时适配源码和精确编译命令，以及 `e84_f1_native_core` |
| 专用 QEMU | `qemu-system-sh4-cfi`，对应 `integration/qemu-test-nor.diff`；额外 CFI NOR 在提供第二个 pflash 时启用 |
| 只读 FFS3 快照基线 | `files-baseline.qcow2` 和它的完整 backing chain。复制后若路径变化，先确认链上的每个文件，再重新绑定副本 |
| 验收日志与辅助工具 | 截图、串口、QMP、`SHA256SUMS`、工具链版本、独立 FFS3 文件核对记录 |

把本仓库 `integration/` 里的脚本放在交接工作包对应的验收目录。脚本从该目录向上两级寻找 `bmw-cic-emulator`，并拒绝使用验收目录外的工作盘。若只有上游原版 QEMU，不能把它改名当作专用 CFI 二进制。若只有宿主测试二进制，也不能将其作为 QNX 仪表。先用独立命令严格审计：

```bash
SPORTDATA="$HOME/e84-lab/sportdata"
CAMPAIGN=/absolute/path/to/local/e84-campaign
LC_ALL=C bash "$SPORTDATA/instrument/deploy/audit_sh4_elf.sh" "$CAMPAIGN/e84_f1_native_core"
LC_ALL=C readelf -hSWd "$CAMPAIGN/e84_f1_native_core" | grep -E 'Class:|Machine:|\.hash'
```

应为 ELF32、小端 SuperH、包含 SysV `.hash`，且审计通过。原版 QNX SDK 的编译器与社区 GCC 是不同构建路径，复现时以工作包的编译器、sysroot 和参数为准。

## 7. 运行可恢复的部署、输入、PDC 和看门狗实验

先停止同一工作盘上的 QEMU，再检查 backing chain。下面每个阶段都会启动新的进程，因此阶段间的锁文件和安装结果必须从盘上读回。

```bash
cd "$CAMPAIGN"
base="$PWD/files-baseline.qcow2"
work="$PWD/handoff-work.qcow2"
restored="$PWD/handoff-restored.qcow2"
test ! -e "$work" && test ! -e "$restored"
qemu-img info --backing-chain "$base"
sha256sum "$base" > handoff-baseline.sha256
qemu-img create -f qcow2 -F qcow2 -b "$base" "$work"
for phase in install drive crash trip rollback verify; do
  bash run-phase.sh "$phase" "$work" || exit 1
done
cp verify-guest.log handoff-rollback-reboot.log
qemu-img create -f qcow2 -F qcow2 -b "$base" "$restored"
bash run-phase.sh verify "$restored"
qemu-img compare -f qcow2 -F qcow2 "$base" "$restored"
sha256sum -c handoff-baseline.sha256
```

| 阶段 | 必须检查 |
| --- | --- |
| install | 安装清单生成，原厂 PIM 内容核对通过 |
| drive | 从 FFS3 的安装目录执行仪表，原厂 HMI 与仪表都可显示；宿主旋钮经 SCIF 进入 guest；PDC 生效时显示权交回原厂 HMI，清除后仪表恢复 |
| crash | 在 guest 内杀掉仪表进程，返回 137；盘上 `boot_try.lock` 仍为 `1` |
| trip | 新进程读到上一次锁，写入 `disabled.flag`，拒绝启动并返回 2 |
| rollback | 熔断标志仍有效，执行两次回滚。移除清单管理的仪表文件并保留原厂文件 |
| verify | 从回滚后的工作盘重新启动通过；随后从干净恢复层重新启动也通过 |

每个阶段检查 `*-guest.log` 的 `E84-CAMPAIGN DONE`，并保存 `*-invocation.json`、`*-qmp.jsonl` 和关键帧。保留两次 verify 的独立日志，后一次会覆盖标准文件名。在 drive 阶段，`pdc-yield.ppm`、`pdc-stock-rotate.ppm`、`resume.ppm` 和 `stock-after-exit.ppm` 用来确认画面与显示权变化。宿主脚本测试、静态 ELF 检查和 guest 运行证据须分别标记。

回滚后的文件树和刚创建的干净恢复盘是两项不同的检查。用独立只读 FFS3 解析器将回滚盘、恢复盘和只读基线分别导出并比较路径、模式和内容哈希。不要用 QCOW2 容器文件的字节差异代替文件树差异，写时复制和闪存回收都会改变内部布局。已验收的一组结果是 56 个原厂文件内容一致，八个原始 flash 分区 SHA‑256 全部通过。 [只读 FFS3 解析器](https://github.com/NetherlandsForensicInstitute/qnxmount)

## 8. 开发交接与常见故障

| 现象 | 处理 |
| --- | --- |
| WSLg 没有窗口 | 先用 `--headless`，确认 QMP 截图。需要 GTK 时安装 GTK 开发包并重编 QEMU |
| Docker 构建连接失败 | 检查 Docker 守护进程或 WSL 集成。镜像需要支持 linux/386 |
| EFS 太大或 profile 字节数不匹配 | 用 dump 实测字节数更新本地模板。确认已启用补丁 0039 与 64 MiB 窗口。旧构建缓存改名保留后重编 |
| E84 菜单黑屏 | 先检查 layermanager 注册、E84 资源库选择、MTP 两端连接和合成上电状态，再查显示层。禁止以 F13 截图代替 E84 证据 |
| 旋钮无响应 | 分别检查宿主串口事件、guest `/dev/ser2`、MTP 控制器注册和当前显示权；PDC 时应由原厂 HMI 响应 |
| FFS3 已挂载但写入返回只读 | 确认第二个 pflash 是独立工作层，核对 256 KiB CFI 扇区几何和挂载点；仅对验收副本运行 `mount -uw /mnt/logistics` |
| 原厂 ATA 驱动退出 | 已知其依赖 Harman FPGA。本次已验收的文件系统走第二个 CFI NOR，不依赖该 ATA 驱动 |

## 9. 双进程分离与主题插件 `.so` 扩展

- 后端守护进程 `e84_telemetry_d` 唯一写入 `/dev/shmem/e84_telemetry_v2`（SeqLock），前端 `e84_dash_ui` 以 `PROT_READ` 只读映射并动态 `dlopen` `themes/*.so`（详见 [architecture.md](architecture.md)）。PRD 当前等待真实 HAL 接入，见 [U 盘手册](USB_DEPLOY_MANUAL.md)。
- 仅新增或更新单个前端主题时，无需重编或重启后端：
  ```bash
  LC_ALL=C bash instrument/deploy/audit_sh4_elf.sh --require-fpchg path/to/new_theme.so
  ```
- QNX PRD 构建：`make -C instrument qnx-prd QNX_NATIVE_DIR=/path/to/native-adapter`，使用已验收工作包中的 `qnx_backend.c`、`lmgr.c`、`pixels.c` 及同目录链接库。构建后的两个二进制在 `instrument/build/qnx-prd/`；发布前逐文件审计并更新 U 盘校验清单。
- 宿主全量验证：`LC_ALL=C make -C instrument verify-all test-plugins`。
- SH-4 实机交叉编译务必保持 `fpchg == 0`；`audit_sh4_elf.sh` 已内置 `LC_ALL=C` 与 `qnx6-sh4-objdump` 的 `fpchg` 强门禁。
| 看门狗拒绝启动 | 先保存 `boot_try.lock` 与 `disabled.flag`。通过回滚或创建干净工作层恢复，避免先手工清标志破坏证据 |
| Git 大文件或敏感数据 | 发布前检查暂存清单和文件大小。原厂 dump、SDK、含固件的 IFS、快照、完整串口日志留在本地。自有可分发附件附 SHA‑256 |

更换前端时从 `telemetry_snapshot_t` 读取。后端复用采集调度、解码、超时和有效性判断。切换到 Web UI 时定义显式字段契约并区分模拟、真实及过期值。现有 C 结构不直接当作网络协议。 [前后端边界](architecture.md) · [大文件与依赖](artifacts.md)

交接前交付一份包含提交 SHA、工具链版本、输入哈希、操作命令、每阶段退出码、关键截图及未完成项的记录。有任何运行输入缺失时，明确标记无法复现的阶段，保留已通过阶段的证据。
