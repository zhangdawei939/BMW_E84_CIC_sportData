"""Build only the passive validation package; leave the audited v1 archive intact."""

import hashlib
from pathlib import Path
import stat
import sys
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

source = Path(__file__).resolve().parent
build, archive = map(Path, sys.argv[1:3])
mode = sys.argv[3] if len(sys.argv) > 3 else "v2"

PACKAGES = {
    "v2": (
        "E84-FULL-PROBE-V2.TAG",
        ("E84-FULL-PROBE-V2.TAG", "README.md", "e84_probe_usb_entry.ksh", "e84_passive_probe.ksh"),
        ("e84_probe_run", "e84_ndr_probe", "e84_probe_ui"),
    ),
    "v3": (
        "E84-FULL-PROBE-V3.TAG",
        ("E84-FULL-PROBE-V3.TAG", "README.md", "e84_field_probe_usb_entry.ksh"),
        ("e84_probe_run", "e84_field_probe"),
    ),
}
if mode not in PACKAGES:
    raise SystemExit(f"unknown package mode: {mode}")

tag, sources, binaries = PACKAGES[mode]
files = {name: (source / name).read_bytes() for name in sources}
for name in binaries:
    files[name] = (build / name).read_bytes()
manifest = "".join(f"{hashlib.sha256(data).hexdigest()}  {name}\n" for name, data in files.items())


def add(zip_file, name, data, mode=0o644):
    entry = ZipInfo(name)
    entry.create_system = 3
    entry.external_attr = (stat.S_IFREG | mode) << 16
    zip_file.writestr(entry, data, compress_type=ZIP_DEFLATED)


with ZipFile(archive, "w") as zip_file:
    add(zip_file, tag, files[tag])
    for name, data in files.items():
        mode = 0o755 if name.startswith("e84_") else 0o644
        add(zip_file, f"e84-passive-probe/{name}", data, mode)
    add(zip_file, "e84-passive-probe/SHA256SUMS", manifest)
with ZipFile(archive) as zip_file:
    if zip_file.testzip() is not None:
        raise RuntimeError("Invalid ZIP CRC")
print(f"{hashlib.sha256(archive.read_bytes()).hexdigest()}  {archive}")
