# 本地依赖与大文件获取

克隆模拟器并检出验证过的版本 `4461d4fd546266db95a0226d46f5c3391d752e3a`。按上游构建说明下载 QEMU 源码和系统依赖。 [DotRhAM 模拟器](https://github.com/DotRhAM/bmw-cic-emulator/tree/4461d4fd546266db95a0226d46f5c3391d752e3a)

实车数据由车主从自己的 U 盘提供。确认 `CICDUMP/_DONE.txt` 结尾为 `CICDUMP complete`，然后将整份数据复制到本机工作区，原件保留只读。按上游 WSL 导入指南生成本地 profile。QNX 官方 SDK 从授权渠道取得，也可沿用本次验证的社区 SH‑4 GCC 工作区。 [导入指南](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/docs/windows-wsl.md)

Git 保存代码、配置、文档和轻量脚本。适合分发的自有构建产物可作为私有 Release 附件发布，并附 SHA‑256。原厂固件、SDK、含固件的 IFS 与快照、完整串口日志和构建缓存留在本地。原厂文件从用户自己的备份导入，镜像通过本地工作区及联调脚本重新生成。联调脚本使用之前验收的目录布局，单独克隆此目录只能运行宿主源码和测试。
