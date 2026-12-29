#!/usr/bin/env python3
"""Build two offline validation layouts for separate FAT32 volumes."""

import hashlib
from pathlib import Path
import sys
from zipfile import ZIP_DEFLATED, ZipFile


def write_zip(path, files):
    manifest = "".join(
        f"{hashlib.sha256(content).hexdigest()}  {name}\n"
        for name, content in sorted(files.items())
    )
    with ZipFile(path, "w", compression=ZIP_DEFLATED) as archive:
        for name, content in sorted(files.items()):
            archive.writestr(name, content)
        archive.writestr("SHA256SUMS", manifest)


def main(build):
    source = Path(__file__).resolve().parent
    package = source / "e84_dash"
    native = build / "qnx-prd"
    manual = (source / "USB_DEPLOY_MANUAL.md").read_bytes()
    installer = {
        "E84-INSTALL.TAG": b"E84 offline installer validation\n",
        "README.md": manual,
        "run_installer.ksh": (source / "run_installer.ksh").read_bytes(),
    }
    for name in ("install_prd.sh", "rollback_clean.sh", "watchdog_boot_dual.sh", "dash.conf",
                 "E84SportData.manifest", "E84SportData.xml"):
        installer[f"e84_dash/{name}"] = (package / name).read_bytes()
    for name in ("e84_usb_menu", "e84_deploy_lock", "e84_dash_ui", "e84_telemetry_d", "E84SportData.so"):
        installer[f"e84_dash/{name}"] = (native / name).read_bytes()
    for entry in (package / "SHA256SUMS").read_text().splitlines():
        _, name = entry.split(maxsplit=1)
        if name.startswith("themes/"):
            installer[f"e84_dash/{name}"] = (package / name).read_bytes()
    recovery = {
        "E84-RECOVERY.TAG": b"E84 offline recovery validation\n",
        "README.md": manual,
        "run_recovery.ksh": (source / "run_recovery.ksh").read_bytes(),
        "e84_deploy_lock": installer["e84_dash/e84_deploy_lock"],
        "rollback_clean.sh": installer["e84_dash/rollback_clean.sh"],
    }
    write_zip(build / "E84_INSTALL_OFFLINE.zip", installer)
    write_zip(build / "E84_RECOVERY_OFFLINE.zip", recovery)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
