#!/usr/bin/env python3
"""Build and ELF-audit plugins/e84f1/app.so for CIC Plugin Framework (type=app, SH-4 QNX).

Uses free sh4-linux-gnu-gcc with CFW's exact APP_CFLAGS / APP_LDFLAGS, computes the exact
CICFW_LVGL_CONTRACT from cic-plugin-framework's lvgl.lock.json + src/lvgl/lv_conf.h, and
runs the same binary contract checks as cic-plugin-framework/sdk/cfw.py:check_app().
"""
from __future__ import annotations

import hashlib
import json
import pathlib
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent
CFW_REPO = pathlib.Path("/tmp/cic_oss_repos/cic-plugin-framework")
SRC = ROOT / "src" / "app.c"
OUT_SO = ROOT / "plugins" / "e84f1" / "app.so"
BUILD_DIR = ROOT / "build"

APP_CFLAGS = [
    "-m4", "-ml", "-Wa,-isa=sh4", "-std=gnu99", "-Os", "-fPIC",
    "-ffreestanding", "-fno-stack-protector", "-fno-asynchronous-unwind-tables",
    "-Wall", "-Wextra", "-nostdinc", "-DLV_CONF_INCLUDE_SIMPLE",
]

APP_LDFLAGS = [
    "-m4", "-ml", "-nostdlib", "-shared",
    "-Wl,-soname,app.so",
    "-Wl,--hash-style=sysv",
    "-Wl,-z,norelro",
    "-Wl,-z,max-page-size=0x1000",
    "-Wl,-z,noseparate-code",
    "-Wl,--build-id=none",
    "-Wl,-s",
]

# Guaranteed CFW isolated-app host symbols (from cicfw/app.h, cicfw/ui.h, sdk/include-app/libc)
ALLOWED_SYMBOLS = {
    "cfw_log", "cfw_time_ms", "cfw_unix_time", "cfw_app_id", "cfw_exit",
    "cfw_job", "cfw_job_cancelled", "cfw_sleep_ms", "cfw_lock", "cfw_unlock",
    "cfw_car_query", "cfw_car_ready", "cfw_car_identify_all",
    "cicfw_ui_menu", "cicfw_ui_selected", "cicfw_ui_tabs", "cicfw_ui_tab",
    "cicfw_ui_card", "cicfw_ui_card_set", "cicfw_ui_gauge", "cicfw_ui_gauge_set",
    "cicfw_ui_status", "cicfw_ui_confirm", "cicfw_ui_dialog_open",
    "cicfw_ui_set_secondary", "cicfw_ui_key", "cicfw_ui_screen", "cicfw_ui_content",
    "snprintf", "sprintf", "vsnprintf", "sscanf",
    "memcpy", "memmove", "memset", "memchr", "memcmp",
    "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat", "strncat",
}


def gcc_builtin_include(cc: str) -> str:
    return subprocess.check_output([cc, "-print-file-name=include"], text=True).strip()


def compute_lvgl_contract() -> str:
    lock = json.loads((CFW_REPO / "tools" / "lvgl.lock.json").read_text(encoding="utf-8"))
    lv_conf = (CFW_REPO / "src" / "lvgl" / "lv_conf.h").read_bytes().replace(b"\r\n", b"\n")
    digest = hashlib.sha256(lock["commit"].encode("ascii") + lv_conf).hexdigest()
    return f"cfw-lvgl8-1:{digest}"


def audit_elf(path: pathlib.Path) -> None:
    data = path.read_bytes()
    if data[:4] != b"\x7fELF":
        raise SystemExit("FAIL: Not an ELF file")
    ei_class, ei_data = data[4], data[5]
    if ei_class != 1 or ei_data != 1:
        raise SystemExit(f"FAIL: Expected ELF32 LE, got class={ei_class} data={ei_data}")
    e_type, e_machine = struct.unpack_from("<HH", data, 16)
    if e_type != 3 or e_machine != 42:
        raise SystemExit(f"FAIL: Expected ET_DYN(3)/EM_SH(42), got type={e_type} machine={e_machine}")

    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum = struct.unpack_from("<HH", data, 46)
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_align, sh_entsize = (
            struct.unpack_from("<IIIIIIIIII", data, off)
        )
        sections.append((sh_type, sh_offset, sh_size, sh_link, sh_entsize))

    has_sysv_hash = any(s[0] == 5 for s in sections)
    if not has_sysv_hash:
        raise SystemExit("FAIL: Missing SysV .hash section (required by QNX 6.3.2)")

    needed = []
    for sh_type, sh_offset, sh_size, sh_link, sh_entsize in sections:
        if sh_type == 6:  # SHT_DYNAMIC
            strtab = sections[sh_link]
            str_bytes = data[strtab[1]:strtab[1] + strtab[2]]
            step = sh_entsize or 8
            for pos in range(sh_offset, sh_offset + sh_size, step):
                d_tag, d_val = struct.unpack_from("<iI", data, pos)
                if d_tag == 0:
                    break
                if d_tag == 1:  # DT_NEEDED
                    end = str_bytes.find(b"\x00", d_val)
                    needed.append(str_bytes[d_val:end].decode("ascii", "replace"))
    if needed:
        raise SystemExit(f"FAIL: DT_NEEDED must be empty, found {needed}")

    exports = set()
    undefined = set()
    for sh_type, sh_offset, sh_size, sh_link, sh_entsize in sections:
        if sh_type == 11:  # SHT_DYNSYM
            strtab = sections[sh_link]
            str_bytes = data[strtab[1]:strtab[1] + strtab[2]]
            step = sh_entsize or 16
            for pos in range(sh_offset, sh_offset + sh_size, step):
                st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from("<IIIBBH", data, pos)
                if st_name == 0:
                    continue
                end = str_bytes.find(b"\x00", st_name)
                name = str_bytes[st_name:end].decode("ascii", "replace")
                bind = st_info >> 4
                if st_shndx == 0:
                    undefined.add(name)
                elif bind in (1, 2):  # STB_GLOBAL / STB_WEAK
                    exports.add(name)

    if exports != {"cfw_app_query"}:
        raise SystemExit(f"FAIL: Sole export must be cfw_app_query, got {sorted(exports)}")

    bad_undef = sorted(undefined - ALLOWED_SYMBOLS)
    if bad_undef:
        raise SystemExit(f"FAIL: Disallowed undefined symbols: {bad_undef}")

    print(f"PASS: {path.name} ({len(data)} bytes)")
    print("  ELF32 LE EM_SH ET_DYN | SysV .hash: YES | DT_NEEDED: []")
    print(f"  Exports  : {sorted(exports)}")
    print(f"  Imports  : {sorted(undefined)}")


def main() -> int:
    cc = "sh4-linux-gnu-gcc"
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    OUT_SO.parent.mkdir(parents=True, exist_ok=True)

    # 1) Exact CICFW_LVGL_CONTRACT header matching official CFW builds
    contract = compute_lvgl_contract()
    cicfw_gen_dir = BUILD_DIR / "stub_inc" / "cicfw"
    cicfw_gen_dir.mkdir(parents=True, exist_ok=True)
    (cicfw_gen_dir / "lvgl_config.h").write_text(
        "#ifndef CICFW_LVGL_CONFIG_H\n#define CICFW_LVGL_CONFIG_H\n"
        f'#define CICFW_LVGL_CONTRACT "{contract}"\n#endif\n',
        encoding="ascii",
    )
    print(f"Contract : cfw-ui-1:{contract}")

    # 2) Minimal lvgl/lvgl.h stub (ui.h only references opaque lv_obj_t *)
    lvgl_stub_dir = BUILD_DIR / "stub_inc" / "lvgl"
    lvgl_stub_dir.mkdir(parents=True, exist_ok=True)
    (lvgl_stub_dir / "lvgl.h").write_text(
        "#ifndef CFW_LVGL_STUB_H\n#define CFW_LVGL_STUB_H\ntypedef struct _lv_obj_t lv_obj_t;\n#endif\n",
        encoding="ascii",
    )

    version_map = BUILD_DIR / "app.map"
    version_map.write_text("{ global: cfw_app_query; local: *; };\n", encoding="ascii")

    obj = BUILD_DIR / "app.o"
    compile_cmd = [
        cc,
        *APP_CFLAGS,
        "-isystem", str(CFW_REPO / "sdk" / "include-app" / "libc"),
        "-isystem", gcc_builtin_include(cc),
        f"-I{CFW_REPO / 'include'}",
        f"-I{BUILD_DIR / 'stub_inc'}",
        "-c", str(SRC),
        "-o", str(obj),
    ]
    print("+", " ".join(compile_cmd))
    subprocess.run(compile_cmd, check=True)

    link_cmd = [
        cc,
        *APP_LDFLAGS,
        f"-Wl,--version-script,{version_map}",
        str(obj),
        "-lgcc",
        "-o", str(OUT_SO),
    ]
    print("+", " ".join(link_cmd))
    subprocess.run(link_cmd, check=True)

    audit_elf(OUT_SO)
    return 0


if __name__ == "__main__":
    sys.exit(main())
