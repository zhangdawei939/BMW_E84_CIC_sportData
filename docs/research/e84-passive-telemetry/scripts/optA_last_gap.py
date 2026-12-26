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
            elif 0x8040000 <= val < 0x918b980:
                o = elf.v2o(val)
                if o is not None:
                    end = elf.data.find(b"\x00", o, o + 80)
                    if end > o and all(32 <= b < 127 for b in elf.data[o:end]):
                        txt = elf.data[o:end].decode("ascii")
                        extra += f'  "{txt}"'
        mg = re.search(r"mov\.l\s+@\(r0,r12\),r(\d+)", line)
        if mg and last_r0 is not None:
            gaddr = (hmi_got + last_r0) & 0xffffffff
            if gaddr in hmi_rela:
                rt, nm, sv, radd = hmi_rela[gaddr]
                extra += f"  [GOT {hex(gaddr)}: {nm} sv={hex(sv)} add={radd}]"
            else:
                extra += f"  [GOT {hex(gaddr)}]"
        mc = re.search(r"\b(?:bsr|bra)\s+0x([0-9a-f]+)", line)
        if mc:
            t = int(mc.group(1), 16)
            if t in hmi_syms:
                extra += f"  <{hmi_syms[t][0]}>"
        out.append(line + extra)

def dis_ndr(out, title, s, e):
    out.append(f"\n=== NDR {title} ({hex(s)}..{hex(e)}) ===")
    for line in ndr.disasm(s, e).splitlines():
        extra = ""
        m0 = re.search(r"mov\.l\s+0x([0-9a-f]+),r(\d+)\s*;\s*=(0x[0-9a-f]+)", line)
        if m0:
            val = int(m0.group(3), 16)
            if 0x8040000 <= val < 0x80c0000:
                o = ndr.v2o(val)
                if o is not None:
                    end = ndr.data.find(b"\x00", o, o + 80)
                    if end > o and end - o >= 3 and all(32 <= b < 127 for b in ndr.data[o:end]):
                        txt = ndr.data[o:end].decode("ascii")
                        extra += f'  "{txt}"'
        out.append(line + extra)

def dump_vtable(e_obj, va, count, label, sym_map=None):
    lines = [f"\n--- VTABLE {label} @ {hex(va)} ---"]
    o = e_obj.v2o(va)
    if o is None:
        lines.append("  (unmapped)")
        return lines
    for i in range(count):
        val = struct.unpack_from("<I", e_obj.data, o + i * 4)[0]
        nm = ""
        if sym_map and val in sym_map:
            nm = f"  <{sym_map[val][0]}>"
        lines.append(f"  [+{i*4:02x} / idx {i:2d}] = {hex(val)}{nm}")
    return lines

out = []

# 1. Key HMI symbols matching CPxyBase / CSvcProxyManager / CParkingBrakeProvider / CPDCRuekoController / CPDCController
out.append("=== HMI SYMBOLS ===")
pats = ("CPxyVehicle", "CPxyBase", "CSvcProxyManager", "CSvcFactory", "CParkingBrakeProvider", "CPDCRueko", "CPDCController", "CGearBox", "CReverseGear", "CGearIndicator", "CEngineStatus", "CSvcFunctionProxy")
for nm in sorted(hmi_byname.keys()):
    if any(p in nm for p in pats) and not ("_TSimpleProperty" in nm and "Vehicle" in nm and not any(k in nm for k in ("Gear", "EngineSpeed", "Steering"))):
        sv, ssz = hmi_byname[nm]
        if any(k in nm for k in ("FACTORY", "CLASSINFO", "Instance", "getProxy", "create", "find", "register", "Manager", "ParkingBrake", "PDCRueko", "PDCController", "Notification", "GearBox", "ReverseGear", "GearIndicator", "EngineStatus", "m_Factory")):
            out.append(f"  {hex(sv)} ({ssz:4d}): {nm}")

# 2. HmiMain target functions
dis_hmi(out, "0x82961d4 (near CParkingBrakeProvider)", 0x82961d4, 0x8296270)
dis_hmi(out, "0x8cd33ec (GearBox==3 paired check)", 0x8cd33ec, 0x8cd3450)
dis_hmi(out, "0x8d24504 (factory register) & 0x8d2457c & 0x8d24670", 0x8d24504, 0x8d24720)
dis_hmi(out, "0x8d26b54 (CSvcFunctionProxy vtable[13] reqNotif) & vtable[14]", 0x8d26b54, 0x8d26cf0)
dis_hmi(out, "0x8d2ac44 (12-bit/4-bit signed helper?)", 0x8d2ac44, 0x8d2acb0)
dis_hmi(out, "0x8cd63f0..0x8cd64f4 (0x505 getters/parse)", 0x8cd63f0, 0x8cd6560)
dis_hmi(out, "0x8cd7700..0x8cd7800", 0x8cd7700, 0x8cd7800)
dis_hmi(out, "0x8ce02b4 (0xc7b?)", 0x8ce02b4, 0x8ce0340)
dis_hmi(out, "0x8ce10d0..0x8ce118c (0xc7a/0xcb8?)", 0x8ce10d0, 0x8ce1190)
dis_hmi(out, "0x8ce1c50..0x8ce1d20 (0xccb torque)", 0x8ce1c50, 0x8ce1d20)
dis_hmi(out, "0x8ce2a64", 0x8ce2a64, 0x8ce2ae0)
dis_hmi(out, "0x8cd40c4 (CGearBox::Get) & 0x8cd4188 (parse)", 0x8cd40c4, 0x8cd41d0)
dis_hmi(out, "0x8cd44a0 (CEngineStatus::Get) & 0x8cd45c4 (CReverseGear::Get)", 0x8cd44a0, 0x8cd46b0)
dis_hmi(out, "0x8cd2b44 (CPxyVehicleFactory::create)", 0x8cd2b44, 0x8cd2bb0)

# Find xrefs to _ZN11CPxyVehicle7FACTORYE (0x92fbc0c) and m_FactoryInstID_CHAMP2 (0x92fbc14)
out.append("\n=== HMI GOT RELA FOR CPxyVehicle FACTORY / CSvcProxyManager ===")
for gaddr, (rt, nm, sv, radd) in sorted(hmi_rela.items()):
    if any(k in nm for k in ("CPxyVehicle7FACTORY", "m_FactoryInstID", "CSvcProxyManager", "CPxyBase", "g_iNumberOfActive", "CSvcFactory")):
        out.append(f"  GOT {hex(gaddr)}: rt={rt} {nm} sv={hex(sv)} add={radd}")

# Search callers of 0x8d24504 / references to 0x92fbc0c in text (literal pool scan)
out.append("\n=== HMI LITERAL POOL XREFS TO 0x92fbc0c / 0x92fbc14 / 0x8d24504 ===")
for target, label in [(0x92fbc0c, "FACTORY"), (0x92fbc14, "InstID_CHAMP2"), (0x8d24504, "fn_8d24504"), (0x8d2457c, "fn_8d2457c"), (0x8d24670, "fn_8d24670"), (0x8cd33ec, "fn_8cd33ec")]:
    pat = struct.pack("<I", target)
    pos = 0
    hits = []
    rx_off = elf.v2o(0x8040000)
    rx_end = rx_off + 0x114a980
    while True:
        idx = elf.data.find(pat, max(pos, rx_off), rx_end)
        if idx == -1:
            break
        hits.append(hex(0x8040000 + (idx - rx_off)))
        pos = idx + 4
        if len(hits) >= 20:
            break
    out.append(f"  {label} ({hex(target)}): {hits}")

# 3. NDR CIDNode & CProcessCh5_hfs vtable
dis_ndr(out, "CIDNode::getDataPtr 0x804a530", 0x804a530, 0x804a580)
dis_ndr(out, "CIDNode::getDataLen 0x804a878", 0x804a878, 0x804a8c0)
out.extend(dump_vtable(ndr, 0x80a96f0, 20, "CProcessCh5_hfs"))
o_vt = ndr.v2o(0x80a96f0)
if o_vt is not None:
    fn52 = struct.unpack_from("<I", ndr.data, o_vt + 52)[0]
    fn48 = struct.unpack_from("<I", ndr.data, o_vt + 48)[0]
    fn56 = struct.unpack_from("<I", ndr.data, o_vt + 56)[0]
    out.append(f"  vtable[+48]={hex(fn48)} vtable[+52]={hex(fn52)} vtable[+56]={hex(fn56)}")
    for fn, lbl in [(fn48, "vt+48"), (fn52, "vt+52"), (fn56, "vt+56")]:
        if 0x8048000 <= fn < 0x80b8000:
            dis_ndr(out, f"CProcessCh5_hfs::{lbl}", fn, fn + 0x160)

# Dump HFS handler functions referenced in ndr_hfs_handlers.asm (find struct writes to r8+0x190, r9+0x100, r9+0x144, r8+0x1a4, r8+0x1ac)
dis_ndr(out, "0x8062490..0x8062620 (hfs_10_3dacc scaling & publish)", 0x8062490, 0x8062620)
out.append("\n=== NDR hfs_10_3dacc float/double pool ===")
for addr, fmt in [(0x80625e4, "<f"), (0x80625e8, "<f"), (0x80625ec, "<d"), (0x80625f4, "<d")]:
    o = ndr.v2o(addr)
    if o is not None:
        v = struct.unpack_from(fmt, ndr.data, o)[0]
        raw = ndr.data[o:o + struct.calcsize(fmt)].hex()
        out.append(f"  {hex(addr)} ({fmt}): {v!r} raw={raw}")

# Search in NDR for exact references to CIDNode / notify / wheel/gyro/rev/temp structs
out.append("\n=== NDR vtable scan for CProcessCh5_hfs subclasses ===")
for nm in [b"hfs_01_gyro", b"hfs_02_wheel", b"hfs_03_rev", b"hfs_0f_temp", b"hfs_10_3dacc"]:
    p = ndr.data.find(nm)
    out.append(f"  string {nm.decode()} at file_off={hex(p) if p >= 0 else None}")

# Search ndr code for offsets 0x190, 0x1a4, 0x1ac, 0x100, 0x144? Better: read ndr_hfs_handlers.asm separately!

# 4. Also check where CPDCController & CParkingBrakeProvider obtain CPxyVehicle*
out.append("\n=== HMI CPxyVehicle* holder search ===")
# Find CPxyVehicle::CPxyVehicle (0x8cd0d84) and CSvcProxyManager strings
for nm in [b"CPxyVehicle", b"CSvcProxyManager", b"CPDCController", b"CParkingBrakeProvider", b"CPDCRuekoController"]:
    p = 0
    hits = []
    rx_off = elf.v2o(0x8040000)
    rx_end = rx_off + 0x114a980
    while len(hits) < 6:
        idx = elf.data.find(nm, max(p, rx_off), rx_end)
        if idx == -1:
            break
        s0 = elf.data.rfind(b"\x00", rx_off, idx) + 1
        s1 = elf.data.find(b"\x00", idx, idx + 80)
        if s1 > s0:
            s = elf.data[s0:s1].decode("latin1", "replace")
            if all(32 <= ord(c) < 127 for c in s):
                hits.append(f"{hex(0x8040000 + s0 - rx_off)}:{s}")
        p = idx + len(nm)
    out.append(f"  {nm.decode()}: {hits}")

out_path = os.path.join(SCRATCH, "optA_last_gap.txt")
with open(out_path, "w") as f:
    f.write("\n".join(out) + "\n")
print(f"Wrote {len(out)} lines to {out_path}")
