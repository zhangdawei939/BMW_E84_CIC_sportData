#!/usr/bin/env python3
"""Build f1d_helper for QNX 6.3.2 SH-4 (real CIC target) and host (dry-run tests)."""
import argparse
import shutil
import subprocess
import sys
from pathlib import Path

KIT_DIR = Path(__file__).resolve().parent
OUT_DIR = KIT_DIR / "out" / "helper"

QNX_LIBC_STUB_C = """
void _init_libc(void) {}
void exit(int c) { (void)c; for (;;) {} }
int write(int fd, const void *b, unsigned long n) { (void)fd; (void)b; (void)n; return 0; }
void *fopen(const char *p, const char *m) { (void)p; (void)m; return 0; }
unsigned long fread(void *p, unsigned long s, unsigned long n, void *f) { (void)p; (void)s; (void)n; (void)f; return 0; }
int fclose(void *f) { (void)f; return 0; }
void sync(void) {}
unsigned int sleep(unsigned int s) { return s; }
int sysmgr_reboot(void) { return 0; }
void *memcpy(void *d, const void *s, unsigned long n) { (void)s; (void)n; return d; }
void *memset(void *d, int c, unsigned long n) { (void)c; (void)n; return d; }
"""


def run(cmd: list[str]) -> None:
    print("+", " ".join(cmd))
    subprocess.run(cmd, check=True)


def build_host(out_dir: Path) -> Path:
    cc = shutil.which("cc") or shutil.which("gcc")
    if not cc:
        raise SystemExit("Host C compiler not found")
    out_bin = out_dir / "f1d_helper_host"
    run([cc, "-O2", "-Wall", "-Wextra", str(KIT_DIR / "f1d_helper.c"), "-o", str(out_bin)])
    return out_bin


def build_sh4(out_dir: Path) -> Path:
    sh4_gcc = shutil.which("sh4-linux-gnu-gcc")
    sh4_ld = shutil.which("sh4-linux-gnu-ld")
    sh4_strip = shutil.which("sh4-linux-gnu-strip")
    if not sh4_gcc or not sh4_ld:
        raise SystemExit("sh4-linux-gnu-gcc / sh4-linux-gnu-ld not found")

    work = out_dir / "sh4_work"
    work.mkdir(parents=True, exist_ok=True)

    # 1. Build minimal QNX libc.so.2 link stub (SONAME=libc.so.2)
    stub_c = work / "libc_stub.c"
    stub_o = work / "libc_stub.o"
    stub_so = work / "libc.so.2"
    stub_c.write_text(QNX_LIBC_STUB_C, encoding="utf-8")
    run([
        sh4_gcc, "-ml", "-m4", "-fPIC", "-Os", "-fno-stack-protector",
        "-c", str(stub_c), "-o", str(stub_o),
    ])
    run([
        sh4_ld, "-EL", "-shared", "-soname", "libc.so.2",
        "-z", "max-page-size=0x1000", "-z", "common-page-size=0x1000",
        "--hash-style=sysv", "-z", "noexecstack",
        str(stub_o), "-o", str(stub_so),
    ])

    # 2. Assemble QNX 6.3.2 SH-4 CRT0 (_start)
    crt_o = work / "qnx_crt1_sh4.o"
    run([sh4_gcc, "-ml", "-m4", "-c", str(KIT_DIR / "qnx_crt1_sh4.S"), "-o", str(crt_o)])

    # 3. Compile f1d_helper.c for QNX 6.3.2 SH-4 (zero libgcc helpers, no stack protector, no PIE)
    helper_o = work / "f1d_helper.o"
    run([
        sh4_gcc, "-D__QNXNTO__", "-ml", "-m4", "-Os",
        "-Wall", "-Wextra",
        "-fno-pic", "-fno-pie", "-fno-stack-protector",
        "-fno-builtin", "-fno-asynchronous-unwind-tables",
        "-c", str(KIT_DIR / "f1d_helper.c"), "-o", str(helper_o),
    ])

    # 4. Link QNX 6.3.2 SH-4 ET_EXEC with 4KB page alignment, SysV .hash, PT_INTERP=/usr/lib/ldqnx.so.2
    out_bin = out_dir / "f1d_helper_sh4"
    run([
        sh4_ld, "-EL",
        "-Ttext=0x08048000",
        "-z", "max-page-size=0x1000", "-z", "common-page-size=0x1000",
        "-dynamic-linker", "/usr/lib/ldqnx.so.2",
        "-e", "_start",
        "-z", "defs", "-z", "now", "-z", "noexecstack",
        "--hash-style=sysv",
        str(crt_o), str(helper_o), str(stub_so),
        "-o", str(out_bin),
    ])
    if sh4_strip:
        run([sh4_strip, "--strip-all", str(out_bin)])

    # 5. Run strict QNX 6.3.2 SH-4 ELF hygiene audit
    run([sys.executable, str(KIT_DIR / "verify_sh4_elf.py"), "--profile", "helper", str(out_bin)])
    return out_bin


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out-dir", type=Path, default=OUT_DIR)
    ap.add_argument("--host-only", action="store_true")
    ap.add_argument("--sh4-only", action="store_true")
    args = ap.parse_args()
    args.out_dir.mkdir(parents=True, exist_ok=True)
    if not args.sh4_only:
        build_host(args.out_dir)
    if not args.host_only:
        build_sh4(args.out_dir)


if __name__ == "__main__":
    main()
