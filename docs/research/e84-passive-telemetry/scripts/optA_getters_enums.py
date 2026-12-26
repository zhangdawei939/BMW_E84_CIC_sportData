#!/usr/bin/env python3
import os, re, struct, sys
SCRATCH = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf

HMI_PATH = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
ROOT_PATH = os.path.join(SCRATCH, "extracted/boot_ifs/usr/HBproject/CicHighAsnRoot")
OUT = os.path.join(SCRATCH, "optA_getters_enums.txt")

elf = Sh4Elf(HMI_PATH)
root = Sh4Elf(ROOT_PATH)
lines = []
def p(s=""):
    lines.append(str(s))

# 1. Stream readers (endianness & signedness)
p("=== STREAM READERS (HmiMain.elf) ===")
for nm, s, e in [
    ("stream_readers 0x8d2ab00..0x8d2adf0", 0x8d2ab00, 0x8d2adf0),
    ("stream_helpers 0x8ce4db0..0x8ce4e00", 0x8ce4db0, 0x8ce4e00),
    ("stream_helpers 0x8ce5060..0x8ce50d0", 0x8ce5060, 0x8ce50d0),
]:
    p(f"\n--- {nm} ---")
    p(elf.disasm(s, e))

# 2. Parse cpxy_vehicle_map.txt to locate class vtables/ctors/parse()/Get()s
target_fids = {
    0x221, 0x228, 0x22b, 0x22c, 0x22e, 0x22f,
    0x500, 0x505,
    0x621, 0x622, 0x623, 0x624,
    0x712,
    0xc02, 0xc09,
    0xc73, 0xc7a, 0xc7b,
    0xcb8, 0xcb9, 0xcbe, 0xcc2, 0xccb, 0xccc, 0xcce, 0xccf,
}

# Explicit known Get/parse ranges from summary + dynamic lookup from cpxy_decoders.asm
dec_txt = open(os.path.join(SCRATCH, "cpxy_decoders.asm")).read()
map_txt = open(os.path.join(SCRATCH, "cpxy_vehicle_map.txt")).read()

p("\n=== TARGET FKTIDs FROM cpxy_vehicle_map.txt ===")
fid_info = {}
for line in map_txt.splitlines():
    m = re.search(r"0x([0-9a-fA-F]+)\s+.*?off=(0x[0-9a-fA-F]+)\s+(\S+)", line)
    if not m:
        m = re.search(r"FktID=0x([0-9a-fA-F]+).*?(0x[0-9a-fA-F]+)\s+(\S+)", line)
    if m:
        fid = int(m.group(1), 16)
        if fid in target_fids:
            p("  " + line)
            fid_info[fid] = line

# Helper: find all dynamic symbols belonging to CPxyVehicle::C<Name>
tags = {}
po, pv, pfs = elf.dyn
for off in range(po, po + pfs, 8):
    k, v = struct.unpack_from("<II", elf.data, off)
    if k == 0:
        break
    tags[k] = v
strtab = elf.v2o(tags[5])
symtab = elf.v2o(tags[6])
syment = tags[11]
nsyms = struct.unpack_from("<II", elf.data, elf.v2o(tags[4]))[1]
syms = []
for i in range(nsyms):
    sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", elf.data, symtab + i * syment)
    nm = ""
    if sno < 0xfb8eb and strtab + sno < len(elf.data):
        end = elf.data.find(b"\x00", strtab + sno, strtab + sno + 300)
        if end > strtab + sno:
            nm = elf.data[strtab + sno:end].decode("latin1", "replace")
    if nm and sv:
        syms.append((sv, ssz, nm))

# Find vtable & slot[6] & Get/parse methods by exact class name
def dump_class_syms(cls_list):
    for cls in cls_list:
        hits = [(sv, ssz, nm) for sv, ssz, nm in syms if f"11CPxyVehicle{len(cls)}{cls}" in nm or f"CPxyVehicle{len(cls)}{cls}" in nm]
        if not hits:
            hits = [(sv, ssz, nm) for sv, ssz, nm in syms if cls in nm and "CPxyVehicle" in nm]
        p(f"\n=== CLASS SYMS: {cls} ({len(hits)} hits) ===")
        for sv, ssz, nm in sorted(hits):
            p(f"  {hex(sv)} sz={ssz} {nm}")

# Extract class names from cpxy_vehicle_map.txt lines
class_names = []
for line in map_txt.splitlines():
    for fid in sorted(target_fids):
        if f"0x{fid:03x}" in line.lower() or f"0x{fid:x} " in line.lower():
            m = re.search(r"\b(C[A-Z][A-Za-z0-9_]+)\b", line)
            if m and m.group(1) not in class_names:
                class_names.append(m.group(1))
p("\nMatched class names: " + ", ".join(class_names))

# Disassemble key Get() & parse() functions directly (using exact addresses from cpxy_fields_table.txt)
explicit_ranges = [
    ("0x221 CCarSpeed Get/parse", 0x8cd38c0, 0x8cd39d0),
    ("0x228 CGearBox Get/parse", 0x8cd40c0, 0x8cd41f0),
    ("0x228 CGearBox bf helper", 0x8ce2a50, 0x8ce2b10),
    ("0x22b CEngineStatus Get/parse", 0x8cd4490, 0x8cd45b0),
    ("0x22b CEngineStatus bf helper", 0x8ce2b20, 0x8ce2b70),
    ("0x22c CReverseGear Get/parse", 0x8cd45c0, 0x8cd46c0),
    ("0x22c CReverseGear bf helper", 0x8ce2b64, 0x8ce2bc0),
    ("0x22e COilDipstick Get/parse", 0x8cd49e0, 0x8cd4c00),
    ("0x22f COilDipstick2 Get/parse", 0x8cd4c00, 0x8cd4e40),
    ("0x500 CAccelerationVehicle Get/parse", 0x8cd5f40, 0x8cd6130),
    ("0x505 CSteeringWheelAngle Get/parse", 0x8cd6300, 0x8cd65a0),
    ("0x621 CCarSpeed2 Get/parse", 0x8cd6b20, 0x8cd6c60),
    ("0x622..0x624 Long/Lat/Yaw Get/parse", 0x8cd6c60, 0x8cd6ef0),
    ("0x712 CWheelSpeed Get/parse", 0x8cd7600, 0x8cd7920),
    ("0xc02 CTyrePressure Get/parse", 0x8cd8500, 0x8cd87e0),
    ("0xc09 CTyreTemperature Get/parse", 0x8cd8bc0, 0x8cd8e40),
    ("0xc73 CVehicleDynamic Get/parse", 0x8cdd360, 0x8cdd590),
    ("0xc7a CVehicleDynamicEngineScaling Get/parse", 0x8cddc80, 0x8cddfe0),
    ("0xc7b CVehicleDynamicEngine Get/parse", 0x8cddfe0, 0x8cde170),
    ("0xcb8 CEngineTemperature Get/parse", 0x8ce01d0, 0x8ce0390),
    ("0xcb9 CAngleAcceleratorPedal Get/parse", 0x8ce0390, 0x8ce0500),
    ("0xcbe CEngineSpeed Get/parse", 0x8ce0c40, 0x8ce0da0),
    ("0xcc2 CGearIndicator Get/parse", 0x8ce1080, 0x8ce1210),
    ("0xccb CActualValueTorque Get/parse", 0x8ce1ba0, 0x8ce1d30),
    ("0xccc CActualValueMaxTorque Get/parse", 0x8ce1d30, 0x8ce1ea0),
    ("0xcce CBrakePressure Get/parse", 0x8ce1fe0, 0x8ce2280),
    ("0xccf CContactBrakepedalDME Get/parse", 0x8ce2280, 0x8ce2400),
    ("bf helpers 0x8ce3320..0x8ce3380", 0x8ce3320, 0x8ce3380),
    ("bf helpers 0x8ce4db0..0x8ce4ed0", 0x8ce4db0, 0x8ce4ed0),
    ("bf helpers 0x8ce4fe0..0x8ce5040", 0x8ce4fe0, 0x8ce5040),
    ("bf helpers 0x8ce5888..0x8ce58f0", 0x8ce5888, 0x8ce58f0),
    ("bf helpers 0x8ce59e0..0x8ce5a40", 0x8ce59e0, 0x8ce5a40),
]
for title, s, e in explicit_ranges:
    p(f"\n=== {title} ({hex(s)}..{hex(e)}) ===")
    try:
        p(elf.disasm(s, e))
    except Exception as ex:
        p(f"ERR: {ex}")

# Also search HmiMain.elf for CCdsPropertyGear / GearBox scaling/enum consumers
p("\n=== CGearBox / Gear enum consumers in HmiMain.elf ===")
for s, e, title in [
    (0x8e28a40, 0x8e28b20, "HmiMain 0x8e28a40..0x8e28b20"),
    (0x8e214a0, 0x8e21560, "HmiMain 0x8e214a0..0x8e21560"),
    (0x8df0120, 0x8df0220, "HmiMain 0x8df0120..0x8df0220"),
]:
    p(f"\n--- {title} ---")
    try:
        p(elf.disasm(s, e))
    except Exception as ex:
        p(f"ERR: {ex}")

# Search CicHighAsnRoot for CGearBox handling (0x81eb240..0x81eb440, 0x8187ec0..0x81880a0)
p("\n=== CicHighAsnRoot CGearBox handling ===")
for s, e, title in [
    (0x81eb240, 0x81eb440, "Root 0x81eb240..0x81eb440"),
    (0x8187ec0, 0x81880a0, "Root 0x8187ec0..0x81880a0"),
]:
    p(f"\n--- {title} ---")
    try:
        p(root.disasm(s, e))
    except Exception as ex:
        p(f"ERR: {ex}")

# Also check if any string mentions GearP/GearR/GearN/GearD/Neutral/Park/Drive/EGear
p("\n=== GEAR ENUM STRINGS IN HmiMain.elf ===")
seen = set()
for pat in (b"GearBox", b"EGear", b"GEAR_", b"RGear", b"PGear", b"NGear", b"DGear"):
    st = 0
    cnt = 0
    while cnt < 25:
        idx = elf.data.find(pat, st)
        if idx == -1:
            break
        cs = elf.data.rfind(b"\x00", max(0, idx - 80), idx) + 1
        ce = elf.data.find(b"\x00", idx, idx + 120)
        if ce > cs:
            s = elf.data[cs:ce].decode("latin1", "replace")
            if s not in seen and len(s) < 120:
                seen.add(s)
                p(f"  {hex(elf.o2v(cs) or 0)}: {s!r}")
                cnt += 1
        st = idx + len(pat)

with open(OUT, "w") as f:
    f.write("\n".join(lines) + "\n")
print(f"Wrote {len(lines)} lines to {OUT}")
