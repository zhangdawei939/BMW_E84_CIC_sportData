#!/bin/sh
# Build CFW 0.12.0 e84-sport v3.0.0 app.so (8 approved 1:1 C99 themes, fpchg == 0, zero DT_NEEDED).
# Requires qnx6-sh4-gcc 13.5.0 inside bwrap (Debian 12 sh4-linux-gnu-gcc 12.2 miscompiles -Os -fPIC).
set -eu
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
INST_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
OCI_ROOT="${QNX_OCI_ROOT:-/home/zdw/ubuntu-cic-simulation.adOinx/community-sh4.IFSzCO/oci-root}"
OUT_DIR="${OUT_DIR:-/tmp/e84_sport_v3_build}"
mkdir -p "$OUT_DIR"
cp "$SCRIPT_DIR/app_e84_sport_v3.c" "$SCRIPT_DIR/e84_math.c" \
   "$SCRIPT_DIR/f1_host_gfx_fast.c" "$SCRIPT_DIR/theme_08_fast.c" "$SCRIPT_DIR/app.ver" "$OUT_DIR/"

bwrap --ro-bind "$OCI_ROOT" / \
  --ro-bind "$INST_DIR" /mnt \
  --bind "$OUT_DIR" /tmp \
  --proc /proc --dev /dev \
  /bin/sh -c '
    set -eu
    CC=/opt/qnx6-sh4/bin/qnx6-sh4-gcc
    CF="-m4 -ml -O2 -std=gnu99 -fPIC -ffreestanding -fno-stack-protector -I/mnt/include"
    $CC $CF -c /tmp/e84_math.c -o /tmp/e84_math.o
    $CC $CF -c /mnt/src/f1_aa_font.c -o /tmp/f1_aa_font.o
    $CC $CF -c /tmp/f1_host_gfx_fast.c -o /tmp/f1_host_gfx_fast.o
    $CC $CF -c /tmp/app_e84_sport_v3.c -o /tmp/app_e84_sport_v3.o
    $CC $CF -De84_theme_entry_v1=theme_entry_01 -c /mnt/themes/theme_01_bmw_id7.c -o /tmp/t01.o
    $CC $CF -De84_theme_entry_v1=theme_entry_04 -c /mnt/themes/theme_04_amg_super.c -o /tmp/t04.o
    $CC $CF -De84_theme_entry_v1=theme_entry_06 -c /mnt/themes/theme_06_gt3_noon.c -o /tmp/t06.o
    $CC $CF -De84_theme_entry_v1=theme_entry_07 -c /mnt/themes/theme_07_audi_runway.c -o /tmp/t07.o
    $CC $CF -De84_theme_entry_v1=theme_entry_08 -c /tmp/theme_08_fast.c -o /tmp/t08.o
    $CC $CF -De84_theme_entry_v1=theme_entry_09 -c /mnt/themes/theme_09_mclaren.c -o /tmp/t09.o
    $CC $CF -De84_theme_entry_v1=theme_entry_10 -c /mnt/themes/theme_10_gtr_mfd.c -o /tmp/t10.o
    $CC $CF -De84_theme_entry_v1=theme_entry_16 -c /mnt/themes/theme_16_bmw_live.c -o /tmp/t16.o
    $CC -m4 -ml -nostdlib -shared -Wl,-soname,app.so -Wl,--hash-style=sysv -Wl,--version-script,/tmp/app.ver \
      /tmp/app_e84_sport_v3.o /tmp/e84_math.o /tmp/f1_aa_font.o /tmp/f1_host_gfx_fast.o \
      /tmp/t01.o /tmp/t04.o /tmp/t06.o /tmp/t07.o /tmp/t08.o /tmp/t09.o /tmp/t10.o /tmp/t16.o \
      -lgcc -o /tmp/app.so
  '
FPCHG=$(bwrap --ro-bind "$OCI_ROOT" / --bind "$OUT_DIR" /tmp --proc /proc --dev /dev \
  /opt/qnx6-sh4/bin/qnx6-sh4-objdump -d /tmp/app.so | grep -c '\bfpchg\b' || true)
echo "Built: $OUT_DIR/app.so ($(stat -c '%s' "$OUT_DIR/app.so") B) fpchg=$FPCHG"
test "$FPCHG" -eq 0
sha256sum "$OUT_DIR/app.so"
