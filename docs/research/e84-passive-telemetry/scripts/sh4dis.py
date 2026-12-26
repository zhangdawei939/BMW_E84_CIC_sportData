#!/usr/bin/env python3
"""Fast SH-4 ELF xref finder and annotated disassembler using oci-root objdump."""
import os
import re
import struct
import subprocess
import sys

OCI = os.environ.get("E84_OCI_ROOT", "oci-root")
LD = OCI + "/lib64/ld-linux-x86-64.so.2"
LD_PATH = f"{OCI}/lib/x86_64-linux-gnu:{OCI}/usr/lib/x86_64-linux-gnu:{OCI}/opt/qnx6-sh4/lib"
OBJDUMP = OCI + "/opt/qnx6-sh4/bin/sh-unknown-nto-qnx6.3.0-objdump"


class Sh4Elf:
    def __init__(self, path):
        self.path = path
        self.data = open(path, "rb").read()
        (self.e_type, self.e_machine, _, self.e_entry, e_phoff, _, _,
         _, e_phentsize, e_phnum) = struct.unpack_from("<HHIIIIIHHH", self.data, 16)
        self.loads = []
        self.dyn = None
        for i in range(e_phnum):
            pt, po, pv, pp, pfs, pms, pf, pa = struct.unpack_from(
                "<IIIIIIII", self.data, e_phoff + i * e_phentsize)
            if pt == 1:
                self.loads.append((po, pv, pfs, pms, pf))
            elif pt == 2:
                self.dyn = (po, pv, pfs)
        self.stubs = {}
        self.names = {}
        self._load_dynsym()

    def v2o(self, va):
        for po, pv, pfs, pms, pf in self.loads:
            if pv <= va < pv + pfs:
                return po + (va - pv)
        return None

    def o2v(self, off):
        for po, pv, pfs, pms, pf in self.loads:
            if po <= off < po + pfs:
                return pv + (off - po)
        return None

    def _load_dynsym(self):
        if not self.dyn:
            return
        tags = {}
        po, pv, pfs = self.dyn
        for off in range(po, po + pfs, 8):
            k, v = struct.unpack_from("<II", self.data, off)
            if k == 0:
                break
            tags[k] = v
        if 5 not in tags or 6 not in tags or 11 not in tags:
            return
        strtab = self.v2o(tags[5])
        symtab = self.v2o(tags[6])
        syment = tags[11]
        if strtab is None or symtab is None:
            return
        nsyms = max(0, (strtab - symtab) // syment) if strtab > symtab else 0
        # Better: use DT_HASH (4) if present
        if 4 in tags:
            ho = self.v2o(tags[4])
            if ho is not None:
                _, nchain = struct.unpack_from("<II", self.data, ho)
                nsyms = nchain
        syms = []
        for i in range(nsyms):
            sv, ssz, info, oth, shn = struct.unpack_from("<IIBBH", self.data, symtab + i * syment)
            sname_off = struct.unpack_from("<I", self.data, symtab + i * syment)[0]
            # Wait: st_name is first uint32, st_value is second!
            sname_off, sv, ssz, info, oth, shn = struct.unpack_from(
                "<IIIBBH", self.data, symtab + i * syment)
            end = self.data.find(b"\x00", strtab + sname_off, strtab + sname_off + 200)
            nm = self.data[strtab + sname_off:end].decode("latin1", "replace") if end > strtab + sname_off else ""
            syms.append((sv, ssz, info, shn, nm))
            if nm and shn != 0 and sv:
                self.names.setdefault(sv, nm)
        if 23 in tags and 2 in tags:
            jmprel = self.v2o(tags[23])
            pltrelsz = tags[2]
            if jmprel is not None:
                for off in range(jmprel, jmprel + pltrelsz, 12):
                    _o, rinfo, _a = struct.unpack_from("<III", self.data, off)
                    si = rinfo >> 8
                    if si < len(syms) and syms[si][0]:
                        self.stubs[syms[si][0]] = syms[si][4]

    def cstr(self, va, maxlen=120):
        o = self.v2o(va)
        if o is None:
            return None
        end = self.data.find(b"\x00", o, o + maxlen)
        if end <= o:
            return None
        b = self.data[o:end]
        if len(b) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in b):
            return b.decode("ascii")
        return None

    def find_u32_refs(self, val, exec_only=True):
        """Find all aligned 32-bit literal pool entries holding `val`, and SH-4 mov.l PC-rel insns referencing them."""
        pat = struct.pack("<I", val)
        results = []
        for po, pv, pfs, pms, pf in self.loads:
            if exec_only and not (pf & 1):
                continue
            seg = self.data[po:po + pfs]
            start = 0
            while True:
                idx = seg.find(pat, start)
                if idx == -1:
                    break
                if idx % 4 == 0:
                    lit_va = pv + idx
                    # Scan backward up to 0x400 bytes (mov.l @(disp*4, PC) max disp = 255*4 = 0x3fc)
                    lo = max(0, idx - 0x400)
                    insns = []
                    for io in range(lo, idx, 2):
                        insn = struct.unpack_from("<H", seg, io)[0]
                        if (insn & 0xF000) == 0xD000:
                            disp = insn & 0xFF
                            reg = (insn >> 8) & 0xF
                            iva = pv + io
                            target = (iva & ~3) + 4 + disp * 4
                            if target == lit_va:
                                insns.append((iva, reg))
                    results.append((lit_va, insns))
                start = idx + 1
        return results

    def disasm(self, start_va, end_va):
        so = self.v2o(start_va)
        eo = self.v2o(end_va - 1)
        if so is None or eo is None:
            raise ValueError(f"range {hex(start_va)}..{hex(end_va)} not mapped")
        blob = self.data[so:eo + 1]
        tmp = f"/tmp/sh4slice_{os.getpid()}.bin"
        with open(tmp, "wb") as f:
            f.write(blob)
        try:
            out = subprocess.check_output([
                LD, "--library-path", LD_PATH, OBJDUMP,
                "-D", "-b", "binary", "-m", "sh4", "-EL",
                f"--adjust-vma={hex(start_va)}", tmp
            ], text=True, stderr=subprocess.DEVNULL)
        finally:
            try:
                os.unlink(tmp)
            except OSError:
                pass
        lines = []
        reg_val = {}
        for line in out.splitlines():
            m = re.match(r"^\s*([0-9a-f]+):\s+([0-9a-f ]+?)\s{2,}(.+)$", line)
            if not m:
                continue
            addr = int(m.group(1), 16)
            raw_hex = m.group(2).strip()
            insn = m.group(3).strip()
            note = ""
            # Annotate mov.l literal pool load: objdump 2.42 shows "mov.l\t0xXXXXXXXX,rN" or "! XXXXXXXX"
            m_lit = re.search(r"!\s*([0-9a-f]+)", insn)
            m_movl = re.match(r"mov\.l\s+0x([0-9a-f]+),r(\d+)", insn)
            m_movw = re.match(r"mov\.w\s+0x([0-9a-f]+),r(\d+)", insn)
            m_dst = re.search(r",\s*r(\d+)", insn)
            if (m_movl or (insn.startswith("mov.l") and m_lit)) and m_dst:
                lva = int(m_movl.group(1), 16) if m_movl else int(m_lit.group(1), 16)
                r = int(m_dst.group(1))
                lo = self.v2o(lva)
                if lo is not None and lo + 4 <= len(self.data):
                    val = struct.unpack_from("<I", self.data, lo)[0]
                    reg_val[r] = (val, addr)
                    if val in self.stubs:
                        note = f"  ; ={self.stubs[val]}"
                    elif val in self.names:
                        note = f"  ; ={self.names[val]}"
                    else:
                        s = self.cstr(val)
                        if s is not None:
                            note = f"  ; {s!r}"
                        else:
                            note = f"  ; ={hex(val)}"
            elif (m_movw or (insn.startswith("mov.w") and m_lit)) and m_dst:
                lva = int(m_movw.group(1), 16) if m_movw else int(m_lit.group(1), 16)
                lo = self.v2o(lva)
                if lo is not None and lo + 2 <= len(self.data):
                    val = struct.unpack_from("<h", self.data, lo)[0]
                    note = f"  ; ={val} ({hex(val & 0xffff)})"
            elif insn.startswith("bsrf"):
                mr = re.search(r"r(\d+)", insn)
                if mr and int(mr.group(1)) in reg_val:
                    v, _ = reg_val[int(mr.group(1))]
                    t = (addr + 4 + v) & 0xffffffff
                    note = f"  => CALL {self.stubs.get(t) or self.names.get(t) or hex(t)}"
            elif insn.startswith("jsr"):
                mr = re.search(r"@r(\d+)", insn)
                if mr and int(mr.group(1)) in reg_val:
                    v, _ = reg_val[int(mr.group(1))]
                    note = f"  => CALL {self.stubs.get(v) or self.names.get(v) or hex(v)}"
            else:
                mb = re.search(r"\b(bra|bsr|bt|bf|bt/s|bf/s)\s+(0x[0-9a-f]+)", insn)
                if mb:
                    t = int(mb.group(2), 16)
                    if t in self.stubs or t in self.names:
                        note = f"  => {self.stubs.get(t) or self.names.get(t)}"
            lines.append(f"{addr:08x}: {raw_hex:10s} {insn}{note}")
        return "\n".join(lines)


def main():
    cmd = sys.argv[1]
    elf = Sh4Elf(sys.argv[2])
    if cmd == "dis":
        print(elf.disasm(int(sys.argv[3], 16), int(sys.argv[4], 16)))
    elif cmd == "strxref":
        needle = sys.argv[3].encode("latin1")
        start = 0
        hits = 0
        while hits < 20:
            idx = elf.data.find(needle, start)
            if idx == -1:
                break
            va = elf.o2v(idx)
            if va is not None:
                # Find enclosing cstring start
                cs = elf.data.rfind(b"\x00", max(0, idx - 200), idx) + 1
                ce = elf.data.find(b"\x00", idx, idx + 200)
                cva = elf.o2v(cs)
                s = elf.data[cs:ce].decode("latin1", "replace") if ce != -1 else "?"
                refs = elf.find_u32_refs(cva)
                print(f"STR {hex(cva)}: {s!r}")
                for lit_va, insns in refs:
                    ilist = ", ".join(f"{hex(iva)}(r{r})" for iva, r in insns)
                    print(f"  LIT {hex(lit_va)} <- [{ilist}]")
                hits += 1
            start = idx + 1
    elif cmd == "valxref":
        val = int(sys.argv[3], 16)
        refs = elf.find_u32_refs(val)
        for lit_va, insns in refs:
            ilist = ", ".join(f"{hex(iva)}(r{r})" for iva, r in insns)
            print(f"LIT {hex(lit_va)} <- [{ilist}]")


if __name__ == "__main__":
    main()
