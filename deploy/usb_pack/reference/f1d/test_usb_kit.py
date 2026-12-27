#!/usr/bin/env python3
"""Automated verification suite for e84_cic_f1_v2 USB installer/uninstaller kit."""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

KIT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(KIT_DIR))
from encdec_sh import transform  # noqa: E402

FORBIDDEN_CMD_PATTERNS = [
    (r"\bmkdir\s+-p\b", "mkdir -p (fails on CIC /fs and /mnt)"),
    (r"(^|[;&|]\s*)(cat|grep|sed|awk|head|tail|tr|cmp|expr|rmdir)\b", "non-CIC command"),
]


def test_encdec_roundtrip() -> None:
    sample = b"#!/bin/ksh\necho BMW_E84_F1D_TEST\n"
    enc = transform(sample)
    assert enc != sample, "transform did not obfuscate"
    assert transform(enc) == sample, "round-trip decode mismatch"
    # Verify byte-for-byte parity with upstream bmw-cic-sport-data/tools/encdec_sh.py if present
    ref = Path("/tmp/cic_oss_repos/bmw-cic-sport-data/tools/encdec_sh.py")
    if ref.is_file():
        with tempfile.TemporaryDirectory() as td:
            in_p = Path(td) / "in.bin"
            out_p = Path(td) / "out.bin"
            in_p.write_bytes(sample)
            subprocess.run([sys.executable, str(ref), str(in_p), str(out_p)], check=True)
            assert out_p.read_bytes() == enc, "mismatch vs upstream encdec_sh.py"
    print("[PASS] encdec_sh.py 0x001BE3AC round-trip & upstream byte parity")


def test_host_helper(helper_bin: Path) -> None:
    r = subprocess.run([str(helper_bin), "ping"], capture_output=True, text=True, check=True)
    assert r.stdout.strip() == "F1D_HELPER_OK"

    with tempfile.TemporaryDirectory() as td:
        a = Path(td) / "a.bin"
        b = Path(td) / "b.bin"
        c = Path(td) / "c.bin"
        empty = Path(td) / "empty.bin"
        hmi = Path(td) / "hmi.bin"
        a.write_bytes(b"BMW_E84_N20_TEST_PAYLOAD" * 300)
        b.write_bytes(b"BMW_E84_N20_TEST_PAYLOAD" * 300)
        c.write_bytes(b"BMW_E84_N20_DIFF_PAYLOAD" * 300)
        empty.write_bytes(b"")
        hmi.write_bytes(b"\x00\x01CIC_L6_1203_Release B1203-490-1143A Build 72 - Rev:66393\x00")

        assert subprocess.run([str(helper_bin), "verify", str(a), str(b)]).returncode == 0
        assert subprocess.run([str(helper_bin), "verify", str(a), str(c)]).returncode == 1
        assert subprocess.run([str(helper_bin), "verify", str(empty), str(empty)]).returncode == 1
        assert subprocess.run([str(helper_bin), "verify", str(a), str(Path(td) / "missing")]).returncode == 1

        hb = subprocess.run([str(helper_bin), "hmi-build", str(hmi)], capture_output=True, text=True, check=True)
        assert hb.stdout.strip() == "B1203-490-1143A-Build72", f"unexpected hmi-build: {hb.stdout!r}"

        rb = subprocess.run([str(helper_bin), "sysreboot", "2"], capture_output=True, text=True, check=True)
        assert "HOST_DRY_RUN_SYSREBOOT" in rb.stdout
    print("[PASS] f1d_helper host tests (ping, verify, hmi-build, sysreboot dry-run)")


def test_scripts_lint_and_decode(pkg_dir: Path) -> None:
    plain_dir = pkg_dir / "plaintext_scripts"
    for name in ("install_copie_scr.plain.sh", "install.sh", "uninstall_copie_scr.plain.sh", "uninstall.sh"):
        p = plain_dir / name
        assert p.is_file(), f"missing {p}"
        text = p.read_text(encoding="utf-8")
        assert "\r\n" not in text, f"CRLF found in {name}"
        subprocess.run(["sh", "-n", str(p)], check=True)
        for lineno, line in enumerate(text.splitlines(), 1):
            stripped = line.strip()
            if not stripped or stripped.startswith("#"):
                continue
            for pat, reason in FORBIDDEN_CMD_PATTERNS:
                if re.search(pat, stripped):
                    raise AssertionError(f"{name}:{lineno} violates CIC shell rule ({reason}): {stripped}")

    # Verify encoded copie_scr.sh decodes back to exact plaintext
    inst_enc = (pkg_dir / "usb_install" / "copie_scr.sh").read_bytes()
    inst_plain = (plain_dir / "install_copie_scr.plain.sh").read_bytes()
    assert transform(inst_enc) == inst_plain, "install copie_scr.sh decode mismatch"

    uninst_enc = (pkg_dir / "usb_uninstall" / "copie_scr.sh").read_bytes()
    uninst_plain = (plain_dir / "uninstall_copie_scr.plain.sh").read_bytes()
    assert transform(uninst_enc) == uninst_plain, "uninstall copie_scr.sh decode mismatch"
    print("[PASS] CIC ksh syntax, zero-forbidden-commands lint, and copie_scr.sh decode parity")


def main() -> None:
    test_encdec_roundtrip()
    test_host_helper(KIT_DIR / "out" / "helper" / "f1d_helper_host")
    test_scripts_lint_and_decode(KIT_DIR / "out" / "usb_packages")
    print("ALL USB KIT CHECKS PASSED.")


if __name__ == "__main__":
    main()
