#!/usr/bin/env python3
"""Summarize exact Get() member offsets and parse() field decoding for all target CPxyVehicle classes."""
import os, re
SCRATCH = os.path.dirname(os.path.abspath(__file__))
txt = open(os.path.join(SCRATCH, "optA_getters_enums.txt")).read()

sections = re.split(r"(?m)^=== ", txt)
out = []
for sec in sections[1:]:
    hdr = sec.splitlines()[0]
    if not any(hdr.startswith(p) for p in ("0x", "bf helpers")):
        continue
    out.append(f"\n### {hdr}")
    lines = sec.splitlines()[1:]
    # Keep compact view: function starts (mov.l r8/r12/r14,@-r15), add #off, mov.b/w/l loads/stores into r9/r8/r5, CALLs, bf mask/shifts, shar/shlr
    for i, ln in enumerate(lines):
        if any(k in ln for k in (
            "CALL 0x8d2", "CALL 0x8ce", "mov.b\t@r", "mov.w\t@r", "mov.l\t@(", "mov.b\tr", "mov.w\tr",
            "mov.l\tr1,@r9", "mov.l\tr1,@r8", "mov.w\tr1,@r9", "mov.b\tr1,@r9",
            "mov.l\tr2,@r9", "mov.w\tr2,@r9", "mov.b\tr2,@r9",
            "add\t#124,", "add\t#125,", "add\t#126,", "add\t#127,", "add\t#128,",
            "add\t#64,", "add\t#60,", "add\t#56,", "add\t#58,", "add\t#59,",
            "and\t#", "shlr", "shll", "shar", "extu.", "exts.", "cmp/eq", "cmp/hi",
            "mov\t#", "mov.w\t0x", "mov.l\t0x", "rts",
        )):
            # Skip noisy prologue/epilogue r12 setup and mov.l r1,@-r15
            if any(x in ln for x in ("@-r15", "@r15+", "r12", "r14")):
                continue
            if "mov.l\t0x" in ln and "r1 " in ln and "=> CALL" not in ln:
                continue
            if "mov.w\t0x" in ln and "r13" in ln:
                continue
            # Also drop literal pool garbage after rts
            out.append("  " + ln)
        elif re.match(r"^[0-9a-f]{8}: [0-9a-f ]+ (e6 2f|86 2f|c6 2f)", ln):
            pass

# Better: extract ONLY exact Get() and parse() instructions directly from raw file with proper function boundaries
from collections import OrderedDict
import struct, sys
sys.path.insert(0, SCRATCH)
from sh4dis import Sh4Elf
HMI = os.environ.get("E84_HMIMAIN_ELF", "HmiMain.elf")
elf = Sh4Elf(HMI)

# Parse exact member offsets from Get() and parse() for each class
# Each class starts at CPxyVehicle + off. Its Get() checks 0x8d267d0(this), then reads *(this + 0x7c + field_off)!
def summarize_parse_and_get(name, start, end):
    res = [f"\n=== {name} ({hex(start)}..{hex(end)}) ==="]
    in_fn = False
    for ln in elf.disasm(start, end).splitlines():
        if "sts.l\tpr,@-r15" in ln:
            res.append("  -- FUNC --")
        if any(k in ln for k in (
            "CALL 0x8d267d0", "CALL 0x8d2a", "CALL 0x8ce", "CALL 0x8d7f",
            "add\t#124,", "add\t#125,", "add\t#126,", "add\t#127,", "add\t#128,",
            "add\t#64,", "add\t#132,", "add\t#136,", "add\t#140,", "add\t#144,",
            "mov.b\t@", "mov.w\t@", "mov.l\t@(", "mov.b\tr", "mov.w\tr", "mov.l\tr",
            "shlr", "shll", "shar", "and\t#", "or\t#", "extu.", "exts.", "mov\t#", "rts", "cmp/eq\t#12,",
            "mov.w\t0x"
        )):
            if any(x in ln for x in ("@-r15", "@r15+", "r12", "r14")):
                continue
            if "mov.l\t@(20," in ln or "mov.l\t@(24," in ln or "mov.l\t@(28," in ln or "mov.l\t@(32," in ln:
                continue
            if re.search(r"mov\.l\s+r[0-7],@\(r", ln):
                continue
            if re.search(r"mov\.w\s+0x[0-9a-f]+,r\d+\s*;\s*=[0-9]{4,}", ln):
                # keep only if small or hex relevant (bit masks/offsets)
                if "(-" in ln or "0x" in ln:
                    res.append("  " + ln)
                continue
            res.append("  " + ln)
    return "\n".join(res)

# Run focused summaries for every target class
ranges = [
    ("0x221 CCarSpeed", 0x8cd38be, 0x8cd39ec),
    ("0x228 CGearBox", 0x8cd40c4, 0x8cd41e4),
    ("0x228 bf 0x8ce2a64", 0x8ce2a64, 0x8ce2aa8),
    ("0x22b CEngineStatus", 0x8cd44a0, 0x8cd45a0),
    ("0x22b bf 0x8ce2b30", 0x8ce2b30, 0x8ce2b70),
    ("0x22c CReverseGear", 0x8cd45c4, 0x8cd46b0),
    ("0x22c bf 0x8ce2b74", 0x8ce2b74, 0x8ce2bb4),
    ("0x22e COilDipstick", 0x8cd49e0, 0x8cd4bf0),
    ("0x22f COilDipstick2", 0x8cd4c00, 0x8cd4e20),
    ("0x500 CAccelerationVehicle", 0x8cd5f60, 0x8cd6130),
    ("0x505 CSteeringWheelAngle", 0x8cd6300, 0x8cd6590),
    ("0x621 CCarSpeed2", 0x8cd6b40, 0x8cd6c50),
    ("0x622 CLongitudinalAccel", 0x8cd6c50, 0x8cd6d30),
    ("0x623 CLateralAccel", 0x8cd6d30, 0x8cd6df0),
    ("0x624 CYawVelocity", 0x8cd6df0, 0x8cd6eb0),
    ("0x712 CWheelSpeed", 0x8cd7600, 0x8cd7910),
    ("0xc02 CTyrePressure", 0x8cd8580, 0x8cd87d0),
    ("0xc09 CTyreTemperature", 0x8cd8c00, 0x8cd8e30),
    ("0xc73 CVehicleDynamic", 0x8cdd360, 0x8cdd580),
    ("0xc7a CVehicleDynamicEngineScaling", 0x8cddc80, 0x8cddfd0),
    ("0xc7b CVehicleDynamicEngine", 0x8cddfe0, 0x8cde160),
    ("0xcb8 CEngineTemperature", 0x8ce01d0, 0x8ce0380),
    ("0xcb9 CAngleAcceleratorPedal", 0x8ce0390, 0x8ce04f0),
    ("0xcbe CEngineSpeed", 0x8ce0c40, 0x8ce0d90),
    ("0xcc2 CGearIndicator", 0x8ce1080, 0x8ce1200),
    ("0xccb CActualValueTorque", 0x8ce1ba0, 0x8ce1d20),
    ("0xccc CActualValueMaxTorque", 0x8ce1d30, 0x8ce1e90),
    ("0xcce CBrakePressure", 0x8ce1fe0, 0x8ce2270),
    ("0xccf CContactBrakepedalDME", 0x8ce2280, 0x8ce23f0),
]

parts = [summarize_parse_and_get(n, s, e) for n, s, e in ranges]
out_path = os.path.join(SCRATCH, "optA_structs_compact.txt")
with open(out_path, "w") as f:
    f.write("\n".join(parts) + "\n")
print(f"Wrote {sum(len(x.splitlines()) for x in parts)} lines to {out_path}")
