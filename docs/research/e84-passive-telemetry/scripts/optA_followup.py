#!/usr/bin/env python3
import os, re, struct, sys
SCRATCH = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf

HMI_PATH = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
NDR_PATH = os.path.join(SCRATCH, "extracted/main_ifs/usr/bin/ndr")
OUT_HMI = os.path.join(SCRATCH, "optA_hmi_api2.txt")
OUT_NDR = os.path.join(SCRATCH, "optA_ndr_api2.txt")

elf = Sh4Elf(HMI_PATH)

# Parse DT_RELA (7=DT_RELA, 8=DT_RELASZ, 9=DT_RELAENT)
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
syms = []
for i in range(nsyms):
    sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", elf.data, symtab + i * syment)
    nm = ""
    if sno < 0xfb8eb and strtab + sno < len(elf.data):
        end = elf.data.find(b"\x00", strtab + sno, strtab + sno + 300)
        if end > strtab + sno:
            nm = elf.data[strtab + sno:end].decode("latin1", "replace")
    syms.append((sv, ssz, info, shn, nm))

got_rela = {}
if 7 in tags and 8 in tags:
    ro = elf.v2o(tags[7])
    rent = tags.get(9, 12)
    for off in range(ro, ro + tags[8], rent):
        r_off, r_info, r_add = struct.unpack_from("<IIi", elf.data, off)
        si = r_info >> 8
        rt = r_info & 0xff
        nm = syms[si][4] if si < len(syms) else ""
        sv = syms[si][0] if si < len(syms) else 0
        got_rela[r_off] = (rt, nm, sv, r_add)

lines = []
def p(s=""):
    lines.append(str(s))

p("=== KEY GOT SLOTS (via DT_RELA) ===")
for off in (0xb38, 0x7ab4, 0x112e0, 0x3418, 0x9d58, 0x6ea8, 0xc190, 0x9850, 0x14f0, 0x9dec, 0x11558, 0xd3e4, 0x2458, 0x8d88, 0x63c0, 0x132a0, 0xf634, 0xfd38):
    gva = pltgot + off
    info = got_rela.get(gva)
    vo = elf.v2o(gva)
    raw = struct.unpack_from("<I", elf.data, vo)[0] if vo is not None else None
    p(f"  GOT+{hex(off)} ({hex(gva)}): raw={hex(raw) if raw is not None else '?'} rela={info}")

p("\n=== SEARCH REFS TO 0x92fbc0c (CPxyVehicle::FACTORY) IN DATA/CODE ===")
for nm, val in [("FACTORY", 0x92fbc0c), ("InstID_CHAMP2", 0x92fbc14)]:
    refs = elf.find_u32_refs(val, exec_only=False)
    p(f"  {nm} ({hex(val)}): {len(refs)} word hits")
    for lva, ins in refs[:15]:
        p(f"    at {hex(lva)} ins={[(hex(a),r) for a,r in ins]}")

p("\n=== CHECK DT_RELA TAGS ===")
p(f"  tags keys: {sorted(tags.keys())}")
if 7 in tags:
    p(f"  DT_RELA={hex(tags[7])} SZ={hex(tags[8])} ENT={tags.get(9)}")

def dis_hmi(title, s, e):
    p(f"\n=== {title} ({hex(s)}..{hex(e)}) ===")
    txt = elf.disasm(s, e)
    prev_r0 = None
    for line in txt.splitlines():
        extra = ""
        m0 = re.search(r"mov\.l\s+0x([0-9a-f]+),r(\d+)\s*;\s*=(0x[0-9a-f]+)", line)
        if m0 and int(m0.group(2)) == 0:
            prev_r0 = int(m0.group(3), 16)
        mg = re.search(r"mov\.l\s+@\(r0,r12\),r(\d+)", line)
        if mg and prev_r0 is not None:
            gva = (pltgot + prev_r0) & 0xffffffff
            ri = got_rela.get(gva)
            if ri:
                extra = f"  [GOT+{hex(prev_r0)} rt={ri[0]} {ri[1]} sv={hex(ri[2])} add={hex(ri[3])}]"
            else:
                vo = elf.v2o(gva)
                rv = struct.unpack_from("<I", elf.data, vo)[0] if vo is not None else 0
                extra = f"  [GOT+{hex(prev_r0)} raw={hex(rv)}]"
        p(line + extra)

for title, s, e in [
    ("CPxyVehicle FACTORY/lookup (0x8ce5a40..0x8ce5b40)", 0x8ce5a40, 0x8ce5b40),
    ("CPxyVehicle ctor end? check 0x8d17b44", 0x8d17b44, 0x8d17bd0),
    ("CCdsPropertyEngineRPM ctor rest (0x8e092e8..0x8e09360)", 0x8e092e8, 0x8e09360),
    ("CCdsPropertyEngineRPM setProxy? check 0x8de6c40..0x8de6d40", 0x8de6c40, 0x8de6d40),
    ("CSvcFunctionProxy addListener rest (0x8d26904..0x8d26a50)", 0x8d26904, 0x8d26a50),
    ("CSvcFunctionProxy reqNotif rest (0x8d26bf0..0x8d26c88)", 0x8d26bf0, 0x8d26c88),
    ("CSvcFunctionProxy slot[3] (0x8d25a04..0x8d25ad0)", 0x8d25a04, 0x8d25ad0),
    ("CSvcFunctionProxy setValid (0x8d26684..0x8d26710)", 0x8d26684, 0x8d26710),
    ("Observer list add/call (0x8d7a744..0x8d7a898)", 0x8d7a744, 0x8d7a898),
    ("Observer list notify (0x8d7a898..0x8d7a944)", 0x8d7a898, 0x8d7a944),
    ("Observer list count (0x8d7aa88..0x8d7ab20)", 0x8d7aa88, 0x8d7ab20),
    ("Stream readU8/i8/u16/i16 (0x8d7f44a..0x8d7f550)", 0x8d7f44a, 0x8d7f550),
    ("0x8d26cd4 & 0x8d26dbc (Get request helper)", 0x8d26cd4, 0x8d26e10),
    ("0x8b5e82c (called by CGearBox parse)", 0x8b5e82c, 0x8b5e8b0),
]:
    dis_hmi(title, s, e)

# Also check callers of 0x8ce5a6c/0x8ce5a70/etc. (CPxyVehicle factory) and search for "CPxyVehicle" strings/vtables
p("\n=== CALLERS OF CPxyVehicle ctor (0x8cd0d84) & FACTORY fn ===")
for nm, val in [("0x8ce5a68", 0x8ce5a68), ("0x8ce5a80", 0x8ce5a80), ("0x8ce5ac0", 0x8ce5ac0)]:
    pass

# Scan for bsrf relative targets to 0x8cd0d84 and 0x8ce5a6c..0x8ce5af0 in exec
def find_bsrf_callers(target_lo, target_hi):
    hits = []
    po, pv, pfs, pms, pf = elf.loads[0]
    seg = elf.data[po:po+pfs]
    for io in range(0, len(seg) - 4, 4):
        v = struct.unpack_from("<i", seg, io)[0]
        if -0x4000000 <= v <= 0x4000000:
            lva = pv + io
            # quick check: is there a mov.l PC-rel -> bsrf nearby?
            pass
    # Faster: find exact mov.l lit -> bsrf target in 0x8cd0000..0x9000000 and 0x8200000..0x8650000
    for rlo, rhi in [(0x8cd0000, 0x8f00000), (0x8200000, 0x8650000)]:
        so = elf.v2o(rlo)
        eo = elf.v2o(rhi)
        s = elf.data[so:eo]
        for off in range(0, len(s) - 6, 2):
            w = struct.unpack_from("<H", s, off)[0]
            if (w & 0xF0FF) == 0x0003:  # bsrf rN
                rn = (w >> 8) & 0xF
                iva = rlo + off
                # look back up to 10 bytes for mov.l @(disp,PC), rN
                for back in range(2, 12, 2):
                    if off - back < 0:
                        break
                    wb = struct.unpack_from("<H", s, off - back)[0]
                    if (wb & 0xFF00) == (0xD000 | (rn << 8)):
                        disp = wb & 0xFF
                        bva = iva - back
                        lit = (bva & ~3) + 4 + disp * 4
                        lo = elf.v2o(lit)
                        if lo is not None and lo + 4 <= len(elf.data):
                            val = struct.unpack_from("<i", elf.data, lo)[0]
                            tgt = (iva + 4 + val) & 0xffffffff
                            if target_lo <= tgt <= target_hi:
                                hits.append((iva, tgt))
                        break
    return hits

for nm, lo, hi in [
    ("CPxyVehicle::ctor (0x8cd0d84)", 0x8cd0d84, 0x8cd0d84),
    ("CPxyVehicle factory block (0x8ce5a40..0x8ce5b40)", 0x8ce5a40, 0x8ce5b40),
    ("0x8cd4114 (CGearBox::requestGet)", 0x8cd4114, 0x8cd4114),
    ("0x8cd40c4 (CGearBox::Get)", 0x8cd40c4, 0x8cd40c4),
    ("0x8e09fa8 (CCdsPropertyGear::getProxy)", 0x8e09fa8, 0x8e09fa8),
    ("0x8e09288 (CCdsPropertyEngineRPM::getProxy)", 0x8e09288, 0x8e09288),
]:
    cs = find_bsrf_callers(lo, hi)
    p(f"  callers of {nm}: {[(hex(a), hex(t)) for a,t in cs[:25]]} (total {len(cs)})")

with open(OUT_HMI, "w") as f:
    f.write("\n".join(lines) + "\n")
print(f"Wrote {len(lines)} lines to {OUT_HMI}")

# === PART 2: ndr clean disassembly ===
ndr = Sh4Elf(NDR_PATH)
nlines = []
def np(s=""):
    nlines.append(str(s))

np("=== ndr RESMGR & HFS CLEAN DISASM ===")
def dis_ndr(title, s, e):
    np(f"\n=== {title} ({hex(s)}..{hex(e)}) ===")
    np(ndr.disasm(s, e))

for title, s, e in [
    ("main /dev/ndr/name setup (0x8045c80..0x8045e60)", 0x8045c80, 0x8045e60),
    ("CResMgr attach name/id (0x8094dd0..0x8094f80)", 0x8094dd0, 0x8094f80),
    ("CResMgr::io_read (0x80931d0..0x8093350)", 0x80931d0, 0x8093350),
    ("CResMgr::io_read_ID (0x8095ef0..0x8096090)", 0x8095ef0, 0x8096090),
    ("ndr publish 0x806a420..0x806a5c0", 0x806a420, 0x806a5c0),
    ("ndr 0x8069540..0x8069680", 0x8069540, 0x8069680),
    ("hfs_02_wheel (0x8061ea0..0x8062100)", 0x8061ea0, 0x8062100),
    ("hfs_10_3dacc (0x8062420..0x8062700)", 0x8062420, 0x8062700),
    ("hfs_01_gyro (0x80628e0..0x8062a50)", 0x80628e0, 0x8062a50),
]:
    dis_ndr(title, s, e)

# Dump ndr iofunc/resmgr strings in 0x80b5000..0x80b6200
np("\n=== ndr CResMgr strings ===")
for off in range(ndr.v2o(0x80b5500), ndr.v2o(0x80b6200)):
    pass
s_off = ndr.v2o(0x80b5400)
e_off = ndr.v2o(0x80b6300)
pos = s_off
while pos < e_off:
    end = ndr.data.find(b"\x00", pos, e_off)
    if end == -1:
        break
    b = ndr.data[pos:end]
    if len(b) >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in b):
        txt = b.decode("ascii")
        if any(k in txt for k in ("io_", "devctl", "open", "read", "ndr", "hfs", "sensor", "Error", "error", "DCMD")):
            np(f"  {hex(ndr.o2v(pos))}: {txt!r}")
    pos = end + 1

# Also check hfs_10_3dacc float constants
np("\n=== ndr hfs_10_3dacc float pool (0x80626f0..0x80628e0) ===")
for va in range(0x80626f0, 0x80628e0, 4):
    o = ndr.v2o(va)
    if o is not None:
        u = struct.unpack_from("<I", ndr.data, o)[0]
        f = struct.unpack_from("<f", ndr.data, o)[0]
        if 0x35000000 <= u <= 0x48000000 or 0xb5000000 <= u <= 0xc8000000:
            np(f"  {hex(va)}: u32={hex(u)} f32={f:.8g}")

with open(OUT_NDR, "w") as f:
    f.write("\n".join(nlines) + "\n")
print(f"Wrote {len(nlines)} lines to {OUT_NDR}")
