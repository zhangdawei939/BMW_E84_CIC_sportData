#!/bin/sh
# Build CFW 0.12.0 e84-shift-log app.so (pure BMW list logger, fpchg == 0, zero DT_NEEDED).
# Requires qnx6-sh4-gcc 13.5.0 inside bwrap (Debian 12 sh4-linux-gnu-gcc 12.2 miscompiles -Os -fPIC).
set -eu
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
OCI_ROOT="${QNX_OCI_ROOT:-/home/zdw/ubuntu-cic-simulation.adOinx/community-sh4.IFSzCO/oci-root}"
OUT_DIR="${OUT_DIR:-/tmp/e84_shift_log_build}"
mkdir -p "$OUT_DIR"
cp "$SCRIPT_DIR/app.c" "$SCRIPT_DIR/app.ver" "$SCRIPT_DIR/plugin.ini" "$OUT_DIR/"

bwrap --ro-bind "$OCI_ROOT" / \
  --bind "$OUT_DIR" /tmp \
  --proc /proc --dev /dev \
  /bin/sh -c '
    set -eu
    CC=/opt/qnx6-sh4/bin/qnx6-sh4-gcc
    CF="-m4 -ml -O2 -Wall -Wextra -Werror -std=gnu99 -fPIC -ffreestanding -fno-stack-protector"
    $CC $CF -c /tmp/app.c -o /tmp/app.o
    $CC -m4 -ml -nostdlib -shared -Wl,-soname,app.so -Wl,--hash-style=sysv -Wl,--version-script,/tmp/app.ver \
      /tmp/app.o -lgcc -o /tmp/app.so
  '
FPCHG=$(bwrap --ro-bind "$OCI_ROOT" / --bind "$OUT_DIR" /tmp --proc /proc --dev /dev \
  /opt/qnx6-sh4/bin/qnx6-sh4-objdump -d /tmp/app.so | grep -c '\bfpchg\b' || true)
echo "Built: $OUT_DIR/app.so ($(stat -c '%s' "$OUT_DIR/app.so") B) fpchg=$FPCHG"
test "$FPCHG" -eq 0
sha256sum "$OUT_DIR/app.so" "$OUT_DIR/plugin.ini"
