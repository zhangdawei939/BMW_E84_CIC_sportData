# BMW E84 CIC 仪表

`instrument/` 是仪表源码和宿主测试。`integration/` 保存已验证的 QNX 联调脚本及虚拟存储补丁，复现时需要已有的本地模拟器工作区。

- [从零开始的交接手册](docs/HANDOFF.md)
- [前后端边界](docs/architecture.md)
- [本地依赖与大文件获取](docs/artifacts.md)

宿主验证可从 `instrument/` 运行 `LC_ALL=C make rollback-test`。
