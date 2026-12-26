#!/usr/bin/env python3
import os, re, struct, sys
SCRATCH = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf

HMI_PATH = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
OUT = os.path.join(SCRATCH, "optA_cpxy_api.txt")

elf = Sh4Elf(HMI_PATH)
lines = []
def p(s=""):
    lines.append(str(s))

# 1. ELF Header & segments & DT_PLTGOT & DT_NEEDED
p("=== ELF HEADER & SEGMENTS ===")
p(f"e_type={elf.e_type} (2=ET_EXEC, 3=ET_DYN), e_machine={elf.e_machine}, e_entry={hex(elf.e_entry)}")
for i, (po, pv, pfs, pms, pf) in enumerate(elf.loads):
    p(f"  PT_LOAD[{i}]: file={hex(po)} va={hex(pv)} filesz={hex(pfs)} memsz={hex(pms)} flags={hex(pf)}")

tags = {}
needed = []
po, pv, pfs = elf.dyn
for off in range(po, po + pfs, 8):
    k, v = struct.unpack_from("<II", elf.data, off)
    if k == 0:
        break
    if k == 1:
        needed.append(v)
    else:
        tags[k] = v
strtab = elf.v2o(tags[5]) if 5 in tags else None
pltgot = tags.get(3, 0)
p(f"DT_PLTGOT = {hex(pltgot)}")
if strtab:
    p("DT_NEEDED: " + ", ".join(elf.data[strtab+o:elf.data.find(b'\x00', strtab+o)].decode('latin1') for o in needed))

# Map GOT entries to symbol names via DT_REL / DT_JMPREL / DT_SYMTAB
symtab = elf.v2o(tags[6])
syment = tags[11]
nsyms = struct.unpack_from("<II", elf.data, elf.v2o(tags[4]))[1] if 4 in tags else 0
syms = []
for i in range(nsyms):
    sno, sv, ssz, info, oth, shn = struct.unpack_from("<IIIBBH", elf.data, symtab + i * syment)
    nm = ""
    if sno < 0xfb8eb and strtab + sno < len(elf.data):
        end = elf.data.find(b"\x00", strtab + sno, strtab + sno + 300)
        if end > strtab + sno:
            nm = elf.data[strtab + sno:end].decode("latin1", "replace")
    syms.append((sv, ssz, info, shn, nm))

got_sym = {}
got_val = {}
if 17 in tags and 18 in tags:  # DT_REL, DT_RELSZ
    ro = elf.v2o(tags[17])
    for off in range(ro, ro + tags[18], 8):
        r_off, r_info = struct.unpack_from("<II", elf.data, off)
        si = r_info >> 8
        rt = r_info & 0xff
        if si < len(syms) and syms[si][4]:
            got_sym[r_off] = f"{syms[si][4]} (rt={rt}, sv={hex(syms[si][0])})"
        if pltgot <= r_off < pltgot + 0x20000:
            vo = elf.v2o(r_off)
            if vo is not None:
                got_val[r_off] = struct.unpack_from("<I", elf.data, vo)[0]

# Helper: dump key symbols matching CPxyVehicle or CServiceProxy or CCdsProperty
p("\n=== KEY DYNSYMS (CPxyVehicle / FACTORY / m_FactoryInstID / CSvcFunctionProxy / CCdsProperty) ===")
for sv, ssz, info, shn, nm in syms:
    if any(k in nm for k in ("CPxyVehicle", "m_FactoryInstID", "CServiceProxy", "CSvcFunctionProxy",
                             "CFactory", "CCdsProperty", "CBaseVehicle", "getVehicle", "VehicleProxy",
                             "CDataProxy", "CCdsManager", "CVehicleData", "HmiMain")):
        if len(nm) < 160 and ("CPxyVehicle" in nm or "m_FactoryInstID" in nm or "CCdsManager" in nm or
                              "CSvcFunctionProxy" in nm or "CServiceProxy" in nm):
            if any(x in nm for x in ("FACTORY", "InstID", "Singleton", "Instance", "s_", "g_", "C2Ev", "C1Ev", "get", "Get", "add", "Add", "rem", "Rem", "set", "Set", "Notif", "Listener", "Handler", "CCdsManager")):
                p(f"  {hex(sv)} sz={ssz} shn={shn} {nm}")

def dis_annotated(title, s, e):
    p(f"\n=== {title} ({hex(s)}..{hex(e)}) ===")
    txt = elf.disasm(s, e)
    # Also annotate mov.l @(disp,pc),r0 -> mov.l @(r0,r12),rX using pltgot
    prev_r0 = None
    prev_rN = {}
    for line in txt.splitlines():
        extra = ""
        m0 = re.search(r"mov\.l\s+0x([0-9a-f]+),r(\d+)\s*;\s*=(0x[0-9a-f]+)", line)
        if m0:
            rn = int(m0.group(2))
            v = int(m0.group(3), 16)
            if rn == 0:
                prev_r0 = v
            prev_rN[rn] = v
        # Check mov.l @(r0,r12),rX
        mg = re.search(r"mov\.l\s+@\(r0,r12\),r(\d+)", line)
        if mg and prev_r0 is not None:
            gva = (pltgot + prev_r0) & 0xffffffff
            gvo = elf.v2o(gva)
            gv = struct.unpack_from("<I", elf.data, gvo)[0] if gvo is not None and gvo + 4 <= len(elf.data) else None
            gs = got_sym.get(gva, "")
            if not gs and gv is not None:
                gs = elf.names.get(gv, elf.stubs.get(gv, ""))
            extra = f"  [GOT {hex(gva)} (+{hex(prev_r0)}) => {hex(gv) if gv is not None else '?'} {gs}]"
            prev_rN[int(mg.group(1))] = gv
        # Check mov.l @(disp,r12),rX
        mg2 = re.search(r"mov\.l\s+@\((\d+),r12\),r(\d+)", line)
        if mg2:
            disp = int(mg2.group(1))
            gva = (pltgot + disp) & 0xffffffff
            gvo = elf.v2o(gva)
            gv = struct.unpack_from("<I", elf.data, gvo)[0] if gvo is not None and gvo + 4 <= len(elf.data) else None
            gs = got_sym.get(gva, "")
            extra = f"  [GOT {hex(gva)} (+{hex(disp)}) => {hex(gv) if gv is not None else '?'} {gs}]"
        p(line + extra)

# 2. Check specific GOT offsets mentioned in summary
p("\n=== KNOWN CPxyVehicle GOT SLOTS ===")
for off in (0xb38, 0x7ab4, 0x112e0):
    gva = pltgot + off
    gvo = elf.v2o(gva)
    gv = struct.unpack_from("<I", elf.data, gvo)[0] if gvo is not None else None
    p(f"  GOT+{hex(off)} ({hex(gva)}): val={hex(gv) if gv is not None else '?'} sym={got_sym.get(gva, '')}")

# 3. Search GOT refs to 0xb38 and 0x7ab4
def find_got_refs_in_exec(got_off, limit=25):
    hits = []
    pat = struct.pack("<I", got_off)
    for po, pv, pfs, pms, pf in elf.loads:
        if not (pf & 1):
            continue
        seg = elf.data[po:po+pfs]
        st = 0
        while len(hits) < limit:
            idx = seg.find(pat, st)
            if idx == -1:
                break
            if idx % 4 == 0:
                lva = pv + idx
                for io in range(max(0, idx - 0x400), idx, 2):
                    w = struct.unpack_from("<H", seg, io)[0]
                    if (w & 0xFF00) == 0xD000:  # mov.l @(disp,PC), r0
                        disp = w & 0xFF
                        iva = pv + io
                        if (iva & ~3) + 4 + disp * 4 == lva:
                            for k in (2, 4, 6):
                                if io + k + 2 <= len(seg):
                                    w2 = struct.unpack_from("<H", seg, io + k)[0]
                                    if (w2 & 0xF0FF) == 0x00CE:  # mov.l @(r0,r12), rX
                                        hits.append((iva, (w2 >> 8) & 0xF))
                                        break
            st = idx + 1
    return hits

for nm, off in (("CPxyVehicle::FACTORY", 0xb38), ("m_FactoryInstID_CHAMP2", 0x7ab4)):
    refs = find_got_refs_in_exec(off, 40)
    p(f"\nGOT refs to {nm} (+{hex(off)}): {len(refs)} hits")
    for iva, r in refs:
        p(f"  {hex(iva)} -> r{r}")

# 4. Disassemble getProxy helpers for CCdsProperty*
for title, s, e in [
    ("getProxy EngineRPM", 0x8e09288, 0x8e09300),
    ("getProxy Gear", 0x8e09fa8, 0x8e0a020),
    ("getProxy Steering", 0x8e0fde0, 0x8e0fe50),
    ("getProxy AccelPedal", 0x8e06c20, 0x8e06c80),
    ("getProxy CarSpeed", 0x8e0f8a0, 0x8e0f900),
    ("getProxy Accel", 0x8e06980, 0x8e069e0),
    ("getProxy EngineTemp", 0x8e097c8, 0x8e09830),
    ("getProxy EngineTorque", 0x8e09a68, 0x8e09ad0),
    ("CPxyVehicle ctor start", 0x8cd0d84, 0x8cd0e40),
    ("sub/unsub wrappers 0x8e25e00..0x8e26180", 0x8e25e00, 0x8e26180),
    ("0x8e26480..0x8e266a0", 0x8e26480, 0x8e266a0),
    ("0x8e250c0..0x8e25180", 0x8e250c0, 0x8e25180),
    ("0x8e21d20..0x8e21e40", 0x8e21d20, 0x8e21e40),
    ("0x8d7a940..0x8d7aa80 (add/remove listener)", 0x8d7a940, 0x8d7aa80),
    ("0x8d25c50..0x8d25d10", 0x8d25c50, 0x8d25d10),
    ("0x8d26040..0x8d260c0", 0x8d26040, 0x8d260c0),
    ("0x8d267c0..0x8d26910", 0x8d267c0, 0x8d26910),
    ("0x8d26b00..0x8d26c00", 0x8d26b00, 0x8d26c00),
    ("0x8d26e60..0x8d26fe0", 0x8d26e60, 0x8d26fe0),
    ("0x8d270c0..0x8d27320", 0x8d270c0, 0x8d27320),
    ("0x8d69400..0x8d69700", 0x8d69400, 0x8d69700),
    ("0x8de6c40..0x8de6d20", 0x8de6c40, 0x8de6d20),
]:
    try:
        dis_annotated(title, s, e)
    except Exception as ex:
        p(f"ERR {title}: {ex}")

with open(OUT, "w") as f:
    f.write("\n".join(lines) + "\n")
print(f"Wrote {len(lines)} lines to {OUT}")
