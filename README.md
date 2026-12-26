# BMW E84 CIC 运动仪表

`instrument/` 为仪表源码、9 套热插拔 `.so` 主题插件与宿主测试。`deploy/usb_pack/` 为 `main`（PRD）分支可直接拷入 FAT32 U 盘的 SH-4 QNX 6.3.2 预编译部署包（含 `SHA256SUMS` 与 U 盘操作手册）。`integration/` 保存已验证的 QNX 联调脚本及虚拟存储补丁。

## 分支约定
- **`main`（PRD 主分支）**：生产基线，默认真实总线 fail-closed（关闭 `--sim-demo`，`bus_mode = passive_kcan`），包含可直接拷入 U 盘的 `deploy/usb_pack/`。
- **`DEV`（活跃开发分支）**：从 `main` 拉出，默认启用 `--sim-demo` 模拟数据导入与 `hybrid_uds`，用于日常开发与模拟器联调。

## 文档导航
- [U 盘部署与操作手册（PRD）](docs/USB_DEPLOY_MANUAL.md)
- [从零开始的 E84 CIC 交接手册](docs/HANDOFF.md)
- [前后端分离与热插拔主题架构](docs/architecture.md)
- [本地依赖与大文件获取](docs/artifacts.md)

宿主验证可从 `instrument/` 运行 `LC_ALL=C make verify-all test-plugins`。
