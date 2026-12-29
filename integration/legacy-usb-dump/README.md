# E84 原 U 盘采集脚本归档

`copie_scr.sh` 是此前在 E84 CIC 上运行的固件采集入口原件，按 U 盘字节原样保留。它用于生成 `CICDUMP/`，方便离线分析与模拟器导入。文件原先位于 FAT32 U 盘根目录。本目录仅用于归档，启动车况自动采集时请使用独立的 IOC 采集包。

原件 SHA-256 为 `43ed0ab4e721c60dc347515c2f42033a2e5321ef60c0cfdb6a83900e93aa8d9b`。

此脚本基于上游 USB dump 工具的加固版本，沿用 PolyForm Noncommercial License 1.0.0。固件镜像、车辆信息和采集日志应保存在本机备份。[上游源码](https://github.com/DotRhAM/bmw-cic-emulator/blob/4461d4fd546266db95a0226d46f5c3391d752e3a/car/usb/dump.sh) · [许可证](https://polyformproject.org/licenses/noncommercial/1.0.0/)
