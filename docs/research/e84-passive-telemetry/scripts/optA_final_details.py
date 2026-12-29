#!/usr/bin/env python3
import os, re, struct, sys
SCRATCH = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf

HMI_PATH = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
NDR_PATH = os.path.join(SCRATCH, "extracted/main_ifs/usr/bin/ndr")
ROOT_PATH = os.path.join(SCRATCH, "extracted/boot_ifs/usr/HBproject/CicHighAsnRoot")

elf = Sh4Elf(HMI_PATH)
ndr = Sh4Elf(NDR_PATH)
root = Sh4Elf(ROOT_PATH)

# Map dynsym names for HmiMain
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
pltgot = tags[3]
nsyms = struct.unpack_from("<II", elf.data, elf.v2o(tags[4]))[1]
syms = {}
sym_by_name = {}
for i in range(nsyms):
    sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", elf.data, symtab + i * syment)
    nm = ""
    if sno < 0xfb8eb and strtab + sno < len(elf.data):
        end = elf.data.find(b"\x00", strtab + sno, strtab + sno + 300)
        if end > strtab + sno:
            nm = elf.data[strtab + sno:end].decode("latin1", "replace")
    if nm and sv:
        syms[sv] = (nm, ssz)
        sym_by_name[nm] = (sv, ssz)

got_rela = {}
ro = elf.v2o(tags[7])
for off in range(ro, ro + tags[8], tags[9]):
    r_off, r_info, r_add = struct.unpack_from("<IIi", elf.data, off)
    si = r_info >> 8
    sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", elf.data, symtab + si * syment)
    nm = ""
    if sno < 0xfb8eb and strtab + sno < len(elf.data):
        end = elf.data.find(b"\x00", strtab + sno, strtab + sno + 300)
        if end > strtab + sno:
            nm = elf.data[strtab + sno:end].decode("latin1", "replace")
    got_rela[r_off] = (r_info & 0xff, nm, sv, r_add)

def dis_hmi(out, title, s, e):
    out.append(f"\n=== {title} ({hex(s)}..{hex(e)}) ===")
    prev_r0 = None
    for line in elf.disasm(s, e).splitlines():
        extra = ""
        m0 = re.search(r"mov\.l\s+0x([0-9a-f]+),r(\d+)\s*;\s*=(0x[0-9a-f]+)", line)
        if m0 and int(m0.group(2)) == 0:
            prev_r0 = int(m0.group(3), 16)
        mg = re.search(r"mov\.l\s+@\(r0,r12\),r(\d+)", line)
        if mg and prev_r0 is not None:
            gva = (pltgot + prev_r0) & 0xffffffff
            ri = got_rela.get(gva)
            if ri:
                extra = f"  [GOT+{hex(prev_r0)} {ri[1]} sv={hex(ri[2])}]"
        out.append(line + extra)

hlines = []
# 1. Lookup CPxyVehicle factory, CSvcProxyManager, singleton getter
dis_hmi(hlines, "CPxyVehicleFactory::create (0x8cd2a9c..0x8cd2b90)", 0x8cd2a9c, 0x8cd2b90)
dis_hmi(hlines, "Factory reg 0x8d24504..0x8d24590", 0x8d24504, 0x8d24590)
dis_hmi(hlines, "0x8e0923c..0x8e09288 (CCdsProperty helpers)", 0x8e0923c, 0x8e09288)
dis_hmi(hlines, "0x8d225e0..0x8d22670", 0x8d225e0, 0x8d22670)
dis_hmi(hlines, "0x8d262fc..0x8d26380", 0x8d262fc, 0x8d26380)
dis_hmi(hlines, "0x8d18094..0x8d18120 (sendMsg)", 0x8d18094, 0x8d18120)
dis_hmi(hlines, "CSvcProxyManager / factory find", 0x8d34900, 0x8d34a20) if False else None

# Also find all CSvcProxyManager symbols & CPxyVehicle callers
hlines.append("\n=== CSvcProxyManager / Factory syms ===")
for sv, (nm, ssz) in sorted(syms.items()):
    if any(k in nm for k in ("CSvcProxyManager", "getProxy", "createProxy", "CPxyVehicle")):
        if any(x in nm for x in ("Manager", "FACTORY", "create", "Create", "getProxy", "GetProxy", "Instance", "Singleton")):
            hlines.append(f"  {hex(sv)} sz={ssz} {nm}")

# Check all 4 CGearBox event handlers + 2 extra CGearBox::Get callers!
for nm in (
    "_ZN21CParkingBrakeProvider15onStatusGearBoxEP17CSvcFunctionProxy",
    "_ZN19CPDCRuekoController9onGearBoxEP17CSvcFunctionProxy",
    "_ZN17CPagingController15onStatusGearBoxEP17CSvcFunctionProxy",
    "_ZN14CPDCController9onGearBoxEP17CSvcFunctionProxy",
):
    if nm in sym_by_name:
        sv, ssz = sym_by_name[nm]
        dis_hmi(hlines, f"GearBox handler {nm}", sv, sv + min(ssz, 0x180))
    else:
        hlines.append(f"NOT FOUND: {nm}")

dis_hmi(hlines, "CGearBox::Get caller 0x8296210..0x82962a0", 0x8296210, 0x82962a0)
dis_hmi(hlines, "CGearBox::Get caller 0x85375e0..0x8537680", 0x85375e0, 0x8537680)
# Check who calls 0x8cd2a9c or references _ZN11CPxyVehicle7FACTORYE vtable 0x9239440
vt_off = elf.v2o(0x9239440)
if vt_off:
    hlines.append("\n=== _ZTVN11CPxyVehicle18CPxyVehicleFactoryE (0x9239440) ===")
    for i in range(12):
        w = struct.unpack_from("<I", elf.data, vt_off + i * 4)[0]
        hlines.append(f"  [{i}] +{hex(i*4)}: {hex(w)} {syms.get(w, ('',0))[0]}")

# Check CSvcProxyManager::getServiceProxy? Let's disassemble 0x8d24504 callee or find who creates CPxyVehicle
# Check callers of 0x8d24504 & 0x8cd0d84 & CPDCController ctor refs to CPxyVehicle
pdc_syms = [(sv, ssz, nm) for sv, (nm, ssz) in syms.items() if "CPDCController" in nm and ("C1" in nm or "C2" in nm or "init" in nm.lower() or "start" in nm.lower() or "sub" in nm.lower() or "connect" in nm.lower())]
hlines.append("\n=== CPDCController interesting syms ===")
for sv, ssz, nm in pdc_syms[:20]:
    hlines.append(f"  {hex(sv)} sz={ssz} {nm}")

# Check GOT slots of _ZN11CPxyVehicle7FACTORYE / CCdsProperty / CSvcBase::getProxy
# Search for CParkingBrakeProvider::onStatusGearBox refs & CSvcProxyManager singleton
with open(os.path.join(SCRATCH, "optA_hmi_details.txt"), "w") as f:
    f.write("\n".join(hlines) + "\n")
print(f"Wrote {len(hlines)} lines to optA_hmi_details.txt")

# === PART 2: ndr exact handlers + hfs_10_3dacc + hfs_0f_temp + CicHighAsnRoot client ===
nlines = []
def dis_ndr(title, s, e):
    nlines.append(f"\n=== ndr {title} ({hex(s)}..{hex(e)}) ===")
    nlines.append(ndr.disasm(s, e))

for title, s, e in [
    ("open_name", 0x8095c44, 0x8095d80),
    ("open_id", 0x8095e80, 0x8095ef4),
    ("read_name", 0x80960e8, 0x80962a0),
    ("io_write", 0x809659c, 0x80966a0),
    ("io_devctl", 0x8096848, 0x809697c),
    ("io_notify", 0x809697c, 0x8096a00),
    ("nameTree_read (0x80974fc)", 0x80974fc, 0x8097600),
    ("hfs_10_3dacc math (0x80621e0..0x8062424)", 0x80621e0, 0x8062424),
    ("hfs_0f_temp (0x8061aa0..0x8061c40)", 0x8061aa0, 0x8061c40),
]:
    dis_ndr(title, s, e)

# Also check CicHighAsnRoot /dev/ndr/notify & /dev/ndr/cmd xrefs
nlines.append("\n=== CicHighAsnRoot /dev/ndr client ===")
for va, label in [(0x83da39c, "/dev/ndr/notify"), (0x83da3ac, "/dev/ndr/cmd")]:
    refs = root.find_u32_refs(va)
    nlines.append(f"STR {hex(va)} {label}: {refs}")
    for lv, ins in refs:
        for iva, r in ins:
            nlines.append(f"\n--- Root around {hex(iva)} ---")
            nlines.append(root.disasm(max(0x8040000, iva - 0x20), iva + 0x90))

# Dump ndr IEEE-754 double constants referenced in hfs_10_3dacc
nlines.append("\n=== ndr double/float constants ===")
for va in (0x80625e4, 0x80625ec, 0x80625f4, 0x8062728, 0x8062730):
    o = ndr.v2o(va)
    f32 = struct.unpack_from("<f", ndr.data, o)[0]
    f64 = struct.unpack_from("<d", ndr.data, o)[0]
    u64 = struct.unpack_from("<Q", ndr.data, o)[0]
    nlines.append(f"  {hex(va)}: f32={f32:.8g} f64={f64:.10g} u64={hex(u64)}")

with open(os.path.join(SCRATCH, "optA_ndr_details.txt"), "w") as f:
    f.write("\n".join(nlines) + "\n")
print(f"Wrote {len(nlines)} lines to optA_ndr_details.txt")
