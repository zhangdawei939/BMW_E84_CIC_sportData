#include "f1_font.h"
#include "hal_cic.h"
#include <string.h>

typedef struct { char ch; uint8_t r[7]; } g5x7_t;

static const g5x7_t k_g5x7[] = {
    {'0',{0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}}, {'1',{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}},
    {'2',{0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}}, {'3',{0x1F,0x02,0x04,0x06,0x01,0x11,0x0E}},
    {'4',{0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}}, {'5',{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}},
    {'6',{0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}}, {'7',{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}},
    {'8',{0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}}, {'9',{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}},
    {'A',{0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}}, {'B',{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}},
    {'C',{0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}}, {'D',{0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}},
    {'E',{0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}}, {'F',{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}},
    {'G',{0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}}, {'H',{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}},
    {'I',{0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}}, {'J',{0x07,0x02,0x02,0x02,0x12,0x12,0x0C}},
    {'K',{0x11,0x12,0x14,0x18,0x14,0x12,0x11}}, {'L',{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}},
    {'M',{0x11,0x1B,0x15,0x15,0x11,0x11,0x11}}, {'N',{0x11,0x19,0x15,0x13,0x11,0x11,0x11}},
    {'O',{0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}}, {'P',{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}},
    {'Q',{0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}}, {'R',{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}},
    {'S',{0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}}, {'T',{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}},
    {'U',{0x11,0x11,0x11,0x11,0x11,0x11,0x0E}}, {'V',{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}},
    {'W',{0x11,0x11,0x11,0x15,0x15,0x1B,0x11}}, {'X',{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}},
    {'Y',{0x11,0x11,0x0A,0x04,0x04,0x04,0x04}}, {'Z',{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}},
    {'m',{0x00,0x00,0x1A,0x15,0x15,0x15,0x15}}, {'o',{0x0C,0x12,0x12,0x0C,0x00,0x00,0x00}},
    {'-',{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}}, {'+',{0x00,0x04,0x04,0x1F,0x04,0x04,0x00}},
    {'.',{0x00,0x00,0x00,0x00,0x00,0x0C,0x0C}}, {':',{0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00}},
    {'%',{0x19,0x1A,0x04,0x08,0x16,0x13,0x00}}, {'/',{0x01,0x01,0x02,0x04,0x08,0x10,0x10}},
    {' ',{0x00,0x00,0x00,0x00,0x00,0x00,0x00}}
};

static const uint8_t *find_g(char c) {
    size_t i;
    if (c >= 'a' && c <= 'z' && c != 'm' && c != 'o') c = (char)(c - 'a' + 'A');
    for (i = 0; i < sizeof(k_g5x7) / sizeof(k_g5x7[0]); i++) {
        if (k_g5x7[i].ch == c) return k_g5x7[i].r;
    }
    return NULL;
}

int32_t f1_text_width(const char *s, int32_t scale) {
    int32_t n;
    if (!s || scale <= 0) return 0;
    n = (int32_t)strlen(s);
    return n > 0 ? n * (6 * scale) - scale : 0;
}

void f1_draw_text(int32_t x, int32_t y, const char *s, int32_t scale, uint32_t argb) {
    int32_t cx = x;
    if (!s || scale <= 0) return;
    while (*s) {
        const uint8_t *r = find_g(*s);
        if (r) {
            int32_t row, col;
            for (row = 0; row < 7; row++) {
                for (col = 0; col < 5; col++) {
                    if (r[row] & (1u << (4 - col))) {
                        cic_gfx_fill_rect(cx + col * scale, y + row * scale, scale, scale, argb);
                    }
                }
            }
        }
        cx += 6 * scale;
        s++;
    }
}

void f1_draw_text_right(int32_t rx, int32_t y, const char *s, int32_t scale, uint32_t argb) {
    f1_draw_text(rx - f1_text_width(s, scale), y, s, scale, argb);
}

void f1_draw_text_center(int32_t cx, int32_t y, const char *s, int32_t scale, uint32_t argb) {
    f1_draw_text(cx - f1_text_width(s, scale) / 2, y, s, scale, argb);
}

static void draw_hero_ch(int32_t x, int32_t y, char ch, int32_t w, int32_t h, int32_t s, uint32_t argb) {
    int32_t mid = y + (h - s) / 2;
    int32_t bot = y + h - s;
    int32_t rgt = x + w - s;
    int32_t hh  = (h + s) / 2;
    uint8_t seg = 0u;
    switch (ch) {
        case '0': seg = 0x3Fu; break; case '1': seg = 0x06u; break;
        case '2': seg = 0x5Bu; break; case '3': seg = 0x4Fu; break;
        case '4': seg = 0x66u; break; case '5': seg = 0x6Du; break;
        case '6': seg = 0x7Du; break; case '7': seg = 0x07u; break;
        case '8': seg = 0x7Fu; break; case '9': seg = 0x6Fu; break;
        case '-': seg = 0x40u; break; case 'P': seg = 0x73u; break;
        case 'S': seg = 0x6Du; break;
        case '.':
            cic_gfx_fill_rect(x, bot, s, s, argb);
            return;
        case 'D':
            cic_gfx_fill_rect(x, y, s, h, argb);
            cic_gfx_fill_rect(x, y, w - s / 2, s, argb);
            cic_gfx_fill_rect(x, bot, w - s / 2, s, argb);
            cic_gfx_fill_rect(rgt, y + s / 2, s, h - s, argb);
            return;
        case 'N':
            cic_gfx_fill_rect(x, y, s, h, argb);
            cic_gfx_fill_rect(rgt, y, s, h, argb);
            {
                int32_t i, st = h - s;
                for (i = 0; i <= st; i++) {
                    cic_gfx_fill_rect(x + (i * (w - s)) / (st > 0 ? st : 1), y + i, s, s, argb);
                }
            }
            return;
        case 'R':
            cic_gfx_fill_rect(x, y, s, h, argb);
            cic_gfx_fill_rect(x, y, w - s / 2, s, argb);
            cic_gfx_fill_rect(x, mid, w - s / 2, s, argb);
            cic_gfx_fill_rect(rgt, y, s, hh, argb);
            {
                int32_t i, lh = h - (mid - y) - s;
                for (i = 0; i <= lh; i++) {
                    cic_gfx_fill_rect(x + w / 3 + (i * (w - w / 3 - s)) / (lh > 0 ? lh : 1), mid + s + i, s, s, argb);
                }
            }
            return;
        case 'M':
            cic_gfx_fill_rect(x, y, s, h, argb);
            cic_gfx_fill_rect(rgt, y, s, h, argb);
            {
                int32_t i, vh = h / 2;
                for (i = 0; i <= vh; i++) {
                    cic_gfx_fill_rect(x + (i * (w / 2 - s / 2)) / (vh > 0 ? vh : 1), y + i, s, s, argb);
                    cic_gfx_fill_rect(rgt - (i * (w / 2 - s / 2)) / (vh > 0 ? vh : 1), y + i, s, s, argb);
                }
            }
            return;
        default: return;
    }
    if (seg & 0x01u) cic_gfx_fill_rect(x, y, w, s, argb);
    if (seg & 0x02u) cic_gfx_fill_rect(rgt, y, s, hh, argb);
    if (seg & 0x04u) cic_gfx_fill_rect(rgt, mid, s, h - (mid - y), argb);
    if (seg & 0x08u) cic_gfx_fill_rect(x, bot, w, s, argb);
    if (seg & 0x10u) cic_gfx_fill_rect(x, mid, s, h - (mid - y), argb);
    if (seg & 0x20u) cic_gfx_fill_rect(x, y, s, hh, argb);
    if (seg & 0x40u) cic_gfx_fill_rect(x, mid, w, s, argb);
}

int32_t f1_hero_width(const char *s, int32_t gw, int32_t gap) {
    int32_t total = 0;
    bool first = true;
    if (!s) return 0;
    while (*s) {
        int32_t w = (*s == '.') ? (gw / 3) : gw;
        if (!first) total += gap;
        total += w;
        first = false;
        s++;
    }
    return total;
}

void f1_draw_hero(int32_t x, int32_t y, const char *s,
                  int32_t gw, int32_t gh, int32_t stroke, int32_t gap, uint32_t argb) {
    int32_t cx = x;
    if (!s) return;
    while (*s) {
        int32_t w = (*s == '.') ? (gw / 3) : gw;
        if (*s != ' ') draw_hero_ch(cx, y, *s, w, gh, stroke, argb);
        cx += w + gap;
        s++;
    }
}
