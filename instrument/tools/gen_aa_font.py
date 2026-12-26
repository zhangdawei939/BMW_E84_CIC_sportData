#!/usr/bin/env python3
"""Offline generator for the shared 9-face anti-aliased automotive font atlas (199 KB RO)."""
import math
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

FONT_ITALIC = "/usr/share/fonts/opentype/urw-base35/NimbusSans-BoldItalic.otf"
FONT_BOLD   = "/usr/share/fonts/opentype/urw-base35/NimbusSans-Bold.otf"
ASCII_ALL = "".join(chr(c) for c in range(32, 127))
HERO_CHARS = " 0123456789MDSPRN-+."
FACES = [
    ("AAF_96I", FONT_ITALIC, 92, HERO_CHARS, 0.90),
    ("AAF_72I", FONT_ITALIC, 72, HERO_CHARS, 0.90),
    ("AAF_52I", FONT_ITALIC, 52, HERO_CHARS, 0.90),
    ("AAF_42I", FONT_ITALIC, 42, HERO_CHARS, 0.90),
    ("AAF_30B", FONT_BOLD,   30, ASCII_ALL,  0.88),
    ("AAF_24B", FONT_BOLD,   24, ASCII_ALL,  0.86),
    ("AAF_16B", FONT_BOLD,   16, ASCII_ALL,  0.82),
    ("AAF_13B", FONT_BOLD,   13, ASCII_ALL,  0.80),
    ("AAF_11B", FONT_BOLD,   11, ASCII_ALL,  0.78),
]

def render_glyph(font, ch, gamma):
    uch = "\u00b0" if ch == "~" else ("\u00b7" if ch == "`" else ch)
    if ch == " ":
        return 0, 0, 0, 0, max(3, int(round(font.getlength(" ")))), b""
    pad = 24
    ascent, descent = font.getmetrics()
    cw = max(64, int(math.ceil(font.getlength(uch))) + pad * 2 + 24)
    ch_h = ascent + descent + pad * 2 + 16
    img = Image.new("L", (cw, ch_h), 0)
    ImageDraw.Draw(img).text((pad, pad), uch, fill=255, font=font)
    bbox = img.getbbox()
    adv = max(2, int(round(font.getlength(uch))))
    if not bbox:
        return 0, 0, 0, 0, adv, b""
    x0, y0, x1, y1 = bbox
    raw = bytearray(img.crop(bbox).tobytes())
    for i, v in enumerate(raw):
        if v == 0:
            continue
        nv = int(round(((v / 255.0) ** gamma) * 255.0))
        raw[i] = 255 if nv > 250 else (0 if nv < 8 else nv)
    return x1 - x0, y1 - y0, x0 - pad, y0 - pad, adv, bytes(raw)

def main():
    root = Path(__file__).resolve().parent.parent
    inc_dir = root / "include"
    src_dir = root / "src"
    all_alpha = bytearray()
    face_defs, glyph_defs = [], []
    for name, fpath, px_size, charset, gamma in FACES:
        font = ImageFont.truetype(fpath, px_size)
        ascent, descent = font.getmetrics()
        _, cap_h, _, cap_yoff, _, _ = render_glyph(font, "0", gamma)
        raw_glyphs = {ch: render_glyph(font, ch, gamma) for ch in charset}
        tab_adv = max(raw_glyphs[ch][4] for ch in charset if "0" <= ch <= "9")
        lut = [-1] * 128
        for ch in charset:
            if ord(ch) >= 128:
                continue
            w, h, xoff, yoff, adv, data = raw_glyphs[ch]
            if "0" <= ch <= "9" and tab_adv > adv:
                xoff += (tab_adv - adv) // 2
                adv = tab_adv
            off = len(all_alpha)
            all_alpha.extend(data)
            lut[ord(ch)] = len(glyph_defs)
            glyph_defs.append((off, w, h, xoff, yoff - cap_yoff, adv))
        face_defs.append({"name": name, "cap_h": cap_h, "line_h": ascent + descent, "lut": lut})

    h_lines = ["#ifndef E84_F1_AA_FONT_H", "#define E84_F1_AA_FONT_H", "#include <stdint.h>", "typedef enum {"]
    for i, fd in enumerate(face_defs):
        h_lines.append(f"    {fd['name']} = {i},")
    h_lines += [
        f"    AAF_COUNT = {len(face_defs)}",
        "} aaf_id_t;",
        "typedef struct { uint32_t offset; uint8_t w, h; int8_t xoff, yoff; uint8_t adv; } aaf_glyph_t;",
        "typedef struct { uint8_t cap_h, line_h; int16_t lut[128]; } aaf_face_t;",
        "int32_t aaf_measure_w(aaf_id_t fid, const char *s);",
        "int32_t aaf_cap_h(aaf_id_t fid);",
        "void aaf_mid_left(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t x, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);",
        "void aaf_mid_center(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t cx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);",
        "void aaf_mid_right(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t rx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);",
        "#endif",
    ]
    (inc_dir / "f1_aa_font.h").write_text("\n".join(h_lines) + "\n")

    c_lines = ['#include "f1_aa_font.h"', "#include <stddef.h>", f"static const aaf_glyph_t g_aaf_glyphs[{len(glyph_defs)}] = {{"]
    for g in glyph_defs:
        c_lines.append(f"    {{{g[0]}u, {g[1]}u, {g[2]}u, {g[3]}, {g[4]}, {g[5]}u}},")
    c_lines += ["};", "static const aaf_face_t g_aaf_faces[AAF_COUNT] = {"]
    for fd in face_defs:
        c_lines.append(f"    {{{fd['cap_h']}u, {fd['line_h']}u, {{{','.join(str(v) for v in fd['lut'])}}}}},")
    c_lines += ["};", f"static const uint8_t g_aaf_alpha[{len(all_alpha)}] = {{"]
    for i in range(0, len(all_alpha), 24):
        c_lines.append("    " + ",".join(str(b) for b in all_alpha[i:i+24]) + ",")
    c_lines += [
        "};",
        "int32_t aaf_cap_h(aaf_id_t fid) { return ((unsigned)fid < (unsigned)AAF_COUNT) ? (int32_t)g_aaf_faces[fid].cap_h : 0; }",
        "int32_t aaf_measure_w(aaf_id_t fid, const char *s) {",
        "    if (!s || (unsigned)fid >= (unsigned)AAF_COUNT) return 0;",
        "    const aaf_face_t *f = &g_aaf_faces[fid]; int32_t w = 0;",
        "    while (*s) { unsigned char c = (unsigned char)*s++; if (c < 128u && f->lut[c] >= 0) w += (int32_t)g_aaf_glyphs[f->lut[c]].adv; }",
        "    return w;",
        "}",
        "static void aaf_draw_top(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t x, int32_t y, aaf_id_t fid, const char *s, uint32_t fg_nat) {",
        "    if (!fb || !s || (unsigned)fid >= (unsigned)AAF_COUNT) return;",
        "    const aaf_face_t *f = &g_aaf_faces[fid];",
        "    const uint32_t fg_rb = (fg_nat >> 8) & 0x00FF00FFu, fg_g = (fg_nat >> 16) & 0xFFu;",
        "    int32_t pen_x = x;",
        "    while (*s) {",
        "        unsigned char c = (unsigned char)*s++; if (c >= 128u) continue;",
        "        int16_t gi = f->lut[c]; if (gi < 0) continue;",
        "        const aaf_glyph_t *g = &g_aaf_glyphs[gi];",
        "        if (g->w && g->h) {",
        "            int32_t gx0 = pen_x + (int32_t)g->xoff, gy0 = y + (int32_t)g->yoff;",
        "            int32_t r0 = (gy0 < 0) ? -gy0 : 0, r1 = (gy0 + (int32_t)g->h > fb_h) ? (fb_h - gy0) : (int32_t)g->h;",
        "            int32_t c0 = (gx0 < 0) ? -gx0 : 0, c1 = (gx0 + (int32_t)g->w > fb_w) ? (fb_w - gx0) : (int32_t)g->w;",
        "            const uint8_t *sb = g_aaf_alpha + g->offset;",
        "            for (int32_t row = r0; row < r1; ++row) {",
        "                uint32_t *dst = fb + (size_t)(gy0 + row) * (size_t)stride + gx0;",
        "                const uint8_t *src = sb + (size_t)row * (size_t)g->w;",
        "                for (int32_t col = c0; col < c1; ++col) {",
        "                    uint32_t a = src[col]; if (a == 0u) continue;",
        "                    if (a >= 252u) dst[col] = fg_nat;",
        "                    else {",
        "                        uint32_t bg = dst[col], ia = 255u - a;",
        "                        uint32_t d_rb = (bg >> 8) & 0x00FF00FFu, d_g = (bg >> 16) & 0xFFu;",
        "                        uint32_t o_rb = ((fg_rb * a + d_rb * ia + 0x00800080u) >> 8) & 0x00FF00FFu;",
        "                        uint32_t o_g  = ((fg_g  * a + d_g  * ia + 0x80u) >> 8) & 0xFFu;",
        "                        dst[col] = (o_rb << 8) | (o_g << 16) | 0xFFu;",
        "                    }",
        "                }",
        "            }",
        "        }",
        "        pen_x += (int32_t)g->adv;",
        "    }",
        "}",
        "void aaf_mid_left(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t x, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat) { aaf_draw_top(fb, stride, fb_w, fb_h, x, cy - aaf_cap_h(fid) / 2, fid, s, fg_nat); }",
        "void aaf_mid_center(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t cx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat) { aaf_draw_top(fb, stride, fb_w, fb_h, cx - aaf_measure_w(fid, s) / 2, cy - aaf_cap_h(fid) / 2, fid, s, fg_nat); }",
        "void aaf_mid_right(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t rx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat) { aaf_draw_top(fb, stride, fb_w, fb_h, rx - aaf_measure_w(fid, s), cy - aaf_cap_h(fid) / 2, fid, s, fg_nat); }",
    ]
    (src_dir / "f1_aa_font.c").write_text("\n".join(c_lines) + "\n")
    print(f"Generated {len(glyph_defs)} glyphs across {len(face_defs)} faces ({len(all_alpha)/1024:.1f} KB)")

if __name__ == "__main__":
    main()
