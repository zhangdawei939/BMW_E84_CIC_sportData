# F1D 安装套件参考源码

来自用户提供的 `e84_cic_f1_v2_usb_kit.zip`。本目录原样归档套件中的全部源码、构建/审计/测试脚本及两阶段明文脚本，用于对照统一安装底座的设计。这里不是发行包，也未接入 PRD 构建。

## 文件清单
- **辅助程序与构建/审计**：`f1d_helper.c`、`qnx_crt1_sh4.S`、`build_f1d_helper.py`、`verify_sh4_elf.py`
- **打包与测试**：`make_f1d_usb.py`、`test_usb_kit.py`、`encdec_sh.py`
- **两阶段明文脚本**：`install_copie_scr.plain.sh`、`install.sh`、`uninstall_copie_scr.plain.sh`、`uninstall.sh`
- **原始压缩包归档**：`e84_cic_f1_v2_usb_kit.zip`（含原 `out/` 下的 `f1d_helper_sh4` 与两个内层 ZIP）

## 边界说明
- 原脚本的文件归属与 PRD 不同（`Plugins/F1D` 与 `/mnt/hbdebug/e84_dash`），卸载会递归删除 `/mnt/hbdebug/e84_dash`。仅作审阅参考，不要在车机上运行。
- `encdec_sh.py` 与 `*_copie_scr.plain.sh` 仅原样留档，未接入 PRD 发行构建，也不代表已验证本车 Build 72 热插拔或无 HMI 恢复入口。
- `e84_cic_f1_v2_usb_kit.zip` 内层 `e84_f1d_usb_install.zip` 的两个 `.so` 均为 49 字节占位文本，禁止直接解包到 U 盘插车机。
- `f1d_helper.c` 的 `cmd_verify` 存在未区分 EOF 与读错误的已知问题；若后续复用，需先修复并补故障测试。
