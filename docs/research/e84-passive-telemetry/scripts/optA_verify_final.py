#!/usr/bin/env python3
import os, re, struct, sys

SCRATCH = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf

HMI_PATH = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
NDR_PATH = os.path.join(SCRATCH, "extracted/main_ifs/usr/bin/ndr")

elf = Sh4Elf(HMI_PATH)
ndr = Sh4Elf(NDR_PATH)

def load_dynsym(e_obj):
    tags = {}
    po, pv, pfs = e_obj.dyn
    for off in range(po, po + pfs, 8):
        k, v = struct.unpack_from("<II", e_obj.data, off)
        if k == 0:
            break
        tags[k] = v
    strtab = e_obj.v2o(tags[5])
    symtab = e_obj.v2o(tags[6])
    syment = tags[11]
    pltgot = tags.get(3, 0)
    nsyms = struct.unpack_from("<II", e_obj.data, e_obj.v2o(tags[4]))[1]
    syms = {}
    sym_by_name = {}
    for i in range(nsyms):
        sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", e_obj.data, symtab + i * syment)
        nm = ""
        if sno < 0x200000 and strtab + sno < len(e_obj.data):
            end = e_obj.data.find(b"\x00", strtab + sno, strtab + sno + 300)
            if end > strtab + sno:
                nm = e_obj.data[strtab + sno:end].decode("latin1", "replace")
        if nm and sv:
            syms[sv] = (nm, ssz)
            sym_by_name[nm] = (sv, ssz)
    got_rela = {}
    if 7 in tags and 8 in tags and 9 in tags:
        ro = e_obj.v2o(tags[7])
        for off in range(ro, ro + tags[8], tags[9]):
            r_off, r_info, r_add = struct.unpack_from("<IIi", e_obj.data, off)
            si = r_info >> 8
            sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", e_obj.data, symtab + si * syment)
            nm = ""
            if sno < 0x200000 and strtab + sno < len(e_obj.data):
                end = e_obj.data.find(b"\x00", strtab + sno, strtab + sno + 300)
                if end > strtab + sno:
                    nm = e_obj.data[strtab + sno:end].decode("latin1", "replace")
            got_rela[r_off] = (r_info & 0xff, nm, sv, r_add)
    return pltgot, syms, sym_by_name, got_rela

hmi_got, hmi_syms, hmi_byname, hmi_rela = load_dynsym(elf)

def dis_hmi(out, title, s, e):
    out.append(f"\n=== HMI {title} ({hex(s)}..{hex(e)}) ===")
    last_r0 = None
    for line in elf.disasm(s, e).splitlines():
        extra = ""
        m0 = re.search(r"mov\.l\s+0x([0-9a-f]+),r(\d+)\s*;\s*=(0x[0-9a-f]+)", line)
        if m0:
            val = int(m0.group(3), 16)
            reg = int(m0.group(2))
            if reg == 0:
                last_r0 = val
            if val in hmi_syms:
                extra += f"  <{hmi_syms[val][0]}>"
        mg = re.search(r"mov\.l\s+@\(r0,r12\),r(\d+)", line)
        if mg and last_r0 is not None:
            gaddr = (hmi_got + last_r0) & 0xffffffff
            if gaddr in hmi_rela:
                rt, nm, sv, radd = hmi_rela[gaddr]
                extra += f"  [GOT {hex(gaddr)}: {nm} sv={hex(sv)}]"
        mc = re.search(r"\b(?:bsr|bra)\s+0x([0-9a-f]+)", line)
        if mc:
            t = int(mc.group(1), 16)
            if t in hmi_syms:
                extra += f"  <{hmi_syms[t][0]}>"
        out.append(line + extra)

def dis_ndr(out, title, s, e):
    out.append(f"\n=== NDR {title} ({hex(s)}..{hex(e)}) ===")
    for line in ndr.disasm(s, e).splitlines():
        out.append(line)

out = []

# 1. Exact float/double constants in HmiMain CCdsProperty converters
out.append("=== HMI FLOAT/DOUBLE CONSTANTS ===")
def dump_f64(addr, label):
    o = elf.v2o(addr)
    raw = elf.data[o:o+8]
    # SH-4 little-endian GCC stores double words swapped (big-endian word order for pairs of 32-bit floats? Wait check!)
    v_le = struct.unpack("<d", raw)[0]
    v_sw = struct.unpack("<d", raw[4:8] + raw[0:4])[0]
    out.append(f"  {label} @ {hex(addr)}: raw={raw.hex()} le={v_le!r} word_swapped={v_sw!r}")

def dump_f32(addr, label):
    o = elf.v2o(addr)
    raw = elf.data[o:o+4]
    v = struct.unpack("<f", raw)[0]
    out.append(f"  {label} @ {hex(addr)}: raw={raw.hex()} f32={v!r}")

# Check mova targets in AccelPedal (0x8e27274), Accel (0x8e270ee), Steering (0x8e298e8)
dis_hmi(out, "Accel 0x8e270c0..0x8e27170", 0x8e270c0, 0x8e27170)
dis_hmi(out, "Steering 0x8e298c0..0x8e29960", 0x8e298c0, 0x8e29960)
dump_f64(0x8e27274, "AccelPedal_0xcb9_const")
dump_f32(0x8e27274, "AccelPedal_0xcb9_f32_0")
dump_f32(0x8e27278, "AccelPedal_0xcb9_f32_1")

# Also check TirePressure/TireTemp/WheelSpeed/BrakePressure/CarSpeed2 converters
dis_hmi(out, "CarSpeed2 0x8cd6b54 & 0x8e276d0..0x8e27720", 0x8e276d0, 0x8e27720)
dis_hmi(out, "CActualTorque_0xccb::Get 0x8ce1c00..0x8ce1c50", 0x8ce1c00, 0x8ce1c50)
dis_hmi(out, "CMaxTorque_0xccc::Get 0x8ce1d6c..0x8ce1dc0", 0x8ce1d6c, 0x8ce1dc0)

# 2. Check CSvcFactory::m_CreatedProxies & 0x8d24448 / 0x8d24470 & CPxyVehicle singleton lookup!
dis_hmi(out, "CSvcFactory list head 0x8d24448..0x8d24504", 0x8d24448, 0x8d24504)
dis_hmi(out, "CPxyVehicle subobj @ +0xa3c lookup in 0x8cd0d84", 0x8cd0d84, 0x8cd0dc0)
# Find what's at +0xa3c (2620) in CPxyVehicle::ctor (search text near 0x8cd0d84..0x8cd2a9c for 0xa3c!)
rx_off = elf.v2o(0x8cd0d84)
rx_end = elf.v2o(0x8cd2a9c)
pat_a3c = struct.pack("<H", 0x0a3c)
hits_a3c = []
pos = rx_off
while True:
    idx = elf.data.find(pat_a3c, pos, rx_end)
    if idx == -1:
        break
    hits_a3c.append(hex(0x8cd0d84 + (idx - rx_off)))
    pos = idx + 2
out.append(f"\n=== 0x0a3c in CPxyVehicle::ctor: {hits_a3c} ===")
# Disassemble CPxyVehicle::ctor around +0xa3c and also check cpxy_vehicle_map.txt for 0xa3c!
# Also find where CSvcFactory::m_CreatedProxies (0x92fc550) is accessed!
for nm in ("_ZN11CSvcFactory16m_CreatedProxiesE",):
    if nm in hmi_byname:
        out.append(f"  {nm} = {hex(hmi_byname[nm][0])} sz={hmi_byname[nm][1]}")
# Find GOT slot 0x9284404 -> offset from pltgot (0x9273164) = 0x112a0
got_off = 0x9284404 - hmi_got
out.append(f"  m_CreatedProxies GOT offset = {hex(got_off)}")
pat_goff = struct.pack("<I", got_off)
ghits = []
p = elf.v2o(0x8d00000)
pend = elf.v2o(0x8d60000)
while len(ghits) < 15:
    idx = elf.data.find(pat_goff, p, pend)
    if idx == -1:
        break
    ghits.append(hex(0x8d00000 + idx - elf.v2o(0x8d00000)))
    p = idx + 4
out.append(f"  refs to m_CreatedProxies GOT off {hex(got_off)} in 0x8d00000..0x8d60000: {ghits}")
for gh in ghits[:6]:
    va = int(gh, 16)
    dis_hmi(out, f"near m_CreatedProxies ref {gh}", va - 0x40, va + 0x20)

# Find CPDCController::ctor or where *(CPDCController+56) is set (and CParkingBrakeProvider+0x60)
out.append("\n=== Check 0x8d24708 (nearby factory lookup function?) ===")
dis_hmi(out, "0x8d24708..0x8d24800", 0x8d24708, 0x8d24800)

# Check CSvcProxyManager lookup helpers (search strings or symbols around 0x8d24000..0x8d25000)
# Look at GOT refs to _ZN11CPxyVehicle7FACTORYE (GOT 0x9273c9c, off = 0xb38)
f_off = 0x9273c9c - hmi_got
out.append(f"\n=== _ZN11CPxyVehicle7FACTORYE GOT off = {hex(f_off)} ===")

# Check CSvcFactory::m_CreatedProxies usage and find global lookup fn for (FBlockID, InstID) -> CPxyBase*
# Search for CPxyBase ctor / register in 0x8d25000..0x8d25b00? First read 0x8d24448 and 0x8d24708!

# 3. NDR remaining halves of hfs_01_gyro, hfs_02_wheel, hfs_03_rev, hfs_10_3dacc + hfs_0f_temp publish
dis_ndr(out, "hfs_01_gyro tail (0x806298c..0x8062a78)", 0x806298c, 0x8062a78)
dis_ndr(out, "hfs_02_wheel mid+tail (0x8061f8e..0x80620a0)", 0x8061f8e, 0x80620a0)
dis_ndr(out, "hfs_02_wheel tail2 (0x80620c8..0x80621b8)", 0x80620c8, 0x80621b8)
dis_ndr(out, "hfs_03_rev tail (0x8061e40..0x8061e88)", 0x8061e40, 0x8061e88)
dis_ndr(out, "hfs_10_3dacc axes Y/Z + publish (0x80622d0..0x80623c0)", 0x80622d0, 0x80623c0)

# Check hfs_10_3dacc float/double pool (0x80623e4..0x8062414)
out.append("\n=== NDR hfs_10_3dacc pool @ 0x80623e4 ===")
for addr, fmt in [(0x80623e4, "<f"), (0x80623e8, "<d"), (0x80625e4, "<f"), (0x80625ec, "<d"), (0x80625f4, "<d")]:
    o = ndr.v2o(addr)
    raw = ndr.data[o:o+struct.calcsize(fmt)]
    if fmt == "<d":
        v_le = struct.unpack("<d", raw)[0]
        v_sw = struct.unpack("<d", raw[4:8]+raw[0:4])[0]
        out.append(f"  {hex(addr)} ({fmt}): raw={raw.hex()} le={v_le!r} word_sw={v_sw!r}")
    else:
        v = struct.unpack(fmt, raw)[0]
        out.append(f"  {hex(addr)} ({fmt}): raw={raw.hex()} val={v!r}")

# Check CIDNode vtable (0x80a56b4) or 0x80a5244 to confirm exact vt[+52] (data copy)
for vta, lbl in [(0x80a56b4, "CIDNode_vt_80a56b4"), (0x80a5244, "vt_80a5244"), (0x80a52c8, "vt_80a52c8")]:
    o = ndr.v2o(vta)
    if o is not None:
        vals = [hex(struct.unpack_from("<I", ndr.data, o + i*4)[0]) for i in range(18)]
        out.append(f"  {lbl} @ {hex(vta)}: {vals}")

# Check read_ID buffer copy in ndr (0x8095ef2..0x8095fb0)
dis_ndr(out, "ndr read_ID reply (0x8095ef2..0x8095fb0)", 0x8095ef2, 0x8095fb0)

# Check hfs_02_wheel vt+52 call in ndr
out_path = os.path.join(SCRATCH, "optA_verify_final.txt")
with open(out_path, "w") as f:
    f.write("\n".join(out) + "\n")
print(f"Wrote {len(out)} lines to {out_path}")
