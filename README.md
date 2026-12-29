# BMW E84 CIC 运动仪表

`instrument/` 为仪表源码、9 套热插拔 `.so` 主题插件与宿主测试。`deploy/usb_pack/` 包含 SH-4 QNX 6.3.2 离线验证包、`SHA256SUMS` 与部署手册。免 shell 安装／回滚与实车遥测接入通过验收后才能发布上车包。`integration/` 保存 QNX 联调脚本及虚拟存储补丁。

## 分支约定
- **`main`（PRD 主分支）**：包含 `deploy/usb_pack/`。PRD 构建固定为真车被动模式，禁用 `--sim-demo`；真实 V850/K-CAN 尚未接入时报告 `UNAVAILABLE`，显示权保持在原厂 HMI。
- **`DEV`（活跃开发分支）**：从 `main` 拉出，默认启用 `--sim-demo` 模拟数据导入与 `hybrid_uds`，用于日常开发与模拟器联调。

## 文档导航
- [E84 X1 N20 实车信号 Mapping（CFW / mtp03 已验证）](docs/E84_SIGNAL_MAPPING.md)
- [U 盘部署与操作手册（PRD）](docs/USB_DEPLOY_MANUAL.md)
- [从零开始的 E84 CIC 交接手册](docs/HANDOFF.md)
- [前后端分离与热插拔主题架构](docs/architecture.md)
- [本地依赖与大文件获取](docs/artifacts.md)

宿主验证可从 `instrument/` 运行 `LC_ALL=C make verify-all test-plugins`。
