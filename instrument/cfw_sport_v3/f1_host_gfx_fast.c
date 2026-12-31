#include "f1_host_gfx.h"
#include "f1_aa_font.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define W E84_GFX_W
#define H E84_GFX_H

static e84_theme_buf_t *g_b = NULL;

static inline int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static uint32_t h_blend(uint32_t dst, uint32_t fg, uint32_t a) {
    if (a == 0u) return dst;
    if (a >= 252u) return fg;
    uint32_t ia = 255u - a;
    uint32_t f_rb = fg & 0x00FF00FFu, f_g = (fg >> 8) & 0xFFu;
    uint32_t d_rb = dst & 0x00FF00FFu, d_g = (dst >> 8) & 0xFFu;
    uint32_t o_rb = ((f_rb * a + d_rb * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
    uint32_t o_g  = ((f_g  * a + d_g  * ia + 0x80u) >> 8) & 0xFFu;
    return 0xFF000000u | o_rb | (o_g << 8);
}

static uint32_t h_lerp(uint32_t c0, uint32_t c1, double t) {
    if (t <= 0.0) return c0;
    if (t >= 1.0) return c1;
    int r0 = (int)((c0 >> 16) & 0xFFu), g0 = (int)((c0 >> 8) & 0xFFu), b0 = (int)(c0 & 0xFFu);
    int r1 = (int)((c1 >> 16) & 0xFFu), g1 = (int)((c1 >> 8) & 0xFFu), b1 = (int)(c1 & 0xFFu);
    return E84_NAT(r0 + (int)((r1 - r0) * t), g0 + (int)((g1 - g0) * t), b0 + (int)((b1 - b0) * t));
}

static int32_t h_text_w(e84_font_id_t fid, const char *s) { return aaf_measure_w((aaf_id_t)fid, s); }
static int32_t h_cap_h(e84_font_id_t fid) { return aaf_cap_h((aaf_id_t)fid); }
static void h_text_left(uint32_t *fb, int32_t stride, int32_t x, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg) {
    aaf_mid_left(fb, stride, W, H, x, cy, (aaf_id_t)fid, s, fg);
}
static void h_text_center(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg) {
    aaf_mid_center(fb, stride, W, H, cx, cy, (aaf_id_t)fid, s, fg);
}
static void h_text_right(uint32_t *fb, int32_t stride, int32_t rx, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg) {
    aaf_mid_right(fb, stride, W, H, rx, cy, (aaf_id_t)fid, s, fg);
}

static void h_dirty_push(e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w, int32_t h) {
    int32_t x0, y0, x1, y1;
    if (!dl || w <= 0 || h <= 0) return;
    x0 = clamp_i(x, 0, W); y0 = clamp_i(y, 0, H);
    x1 = clamp_i(x + w, 0, W); y1 = clamp_i(y + h, 0, H);
    if (x1 <= x0 || y1 <= y0) return;
    dl->drawn_px += (uint64_t)(x1 - x0) * (uint64_t)(y1 - y0);
    if (dl->count < E84_MAX_DIRTY) {
        dl->rects[dl->count].x = x0; dl->rects[dl->count].y = y0;
        dl->rects[dl->count].w = x1 - x0; dl->rects[dl->count].h = y1 - y0;
        dl->count++;
    } else {
        e84_rect_t *last = &dl->rects[dl->count - 1];
        int32_t ux0 = last->x < x0 ? last->x : x0, uy0 = last->y < y0 ? last->y : y0;
        int32_t ux1 = (last->x + last->w) > x1 ? (last->x + last->w) : x1;
        int32_t uy1 = (last->y + last->h) > y1 ? (last->y + last->h) : y1;
        last->x = ux0; last->y = uy0; last->w = ux1 - ux0; last->h = uy1 - uy0;
    }
}

static void h_fill_rect(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t col) {
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    for (int32_t py = y0; py < y1; ++py) {
        uint32_t *row = buf + (size_t)py * (size_t)stride;
        for (int32_t px = x0; px < x1; ++px) row[px] = col;
    }
}

static void h_fill_rect_a(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t col, uint32_t a) {
    if (a == 0u) return;
    if (a >= 252u) { h_fill_rect(buf, stride, x, y, w, h, col); return; }
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    uint32_t ia = 255u - a;
    uint32_t f_rb_a = (col & 0x00FF00FFu) * a + 0x00800080u;
    uint32_t f_g_a  = ((col >> 8) & 0xFFu) * a + 0x80u;
    for (int32_t py = y0; py < y1; ++py) {
        uint32_t *row = buf + (size_t)py * (size_t)stride;
        for (int32_t px = x0; px < x1; ++px) {
            uint32_t d = row[px];
            uint32_t o_rb = ((f_rb_a + (d & 0x00FF00FFu) * ia) >> 8) & 0x00FF00FFu;
            uint32_t o_g  = ((f_g_a  + ((d >> 8) & 0xFFu) * ia) >> 8) & 0xFFu;
            row[px] = 0xFF000000u | o_rb | (o_g << 8);
        }
    }
}

static void h_fill_rr(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, int32_t r,
                      uint32_t fill_col, uint32_t fill_a, uint32_t stroke_col, uint32_t stroke_a, int32_t lw) {
    if (w <= 0 || h <= 0) return;
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    if (x1 <= x0 || y1 <= y0) return;
    int32_t r2 = r * r, ir = r - lw, ir2 = ir > 0 ? ir * ir : 0;
    bool has_bdr = (stroke_a > 0u && lw > 0);
    int32_t blw = has_bdr ? lw : 0;
    int32_t mid_y0 = (y + r > y0) ? (y + r) : y0;
    int32_t mid_y1 = (y + h - r < y1) ? (y + h - r) : y1;
    if (mid_y0 > y1) mid_y0 = y1;
    if (mid_y1 < mid_y0) mid_y1 = mid_y0;

    /* Helper lambda-equivalent loops for top/bottom rounded bands */
    for (int band = 0; band < 2; ++band) {
        int32_t by0 = (band == 0) ? y0 : mid_y1;
        int32_t by1 = (band == 0) ? mid_y0 : y1;
        for (int32_t py = by0; py < by1; ++py) {
            uint32_t *row = buf + (size_t)py * (size_t)stride;
            int32_t dy = (py < y + r) ? (y + r - py) : ((py >= y + h - r) ? (py - (y + h - r - 1)) : 0);
            int32_t dy2 = dy * dy;
            for (int32_t px = x0; px < x1; ++px) {
                int32_t dx = (px < x + r) ? (x + r - px) : ((px >= x + w - r) ? (px - (x + w - r - 1)) : 0);
                int32_t d2 = dx * dx + dy2;
                if (dx > 0 && dy > 0 && d2 > r2) continue;
                bool is_bdr = has_bdr &&
                              (px < x + blw || px >= x + w - blw || py < y + blw || py >= y + h - blw ||
                               (dx > 0 && dy > 0 && d2 >= ir2));
                if (is_bdr) row[px] = h_blend(row[px], stroke_col, stroke_a);
                else if (fill_a > 0u) row[px] = h_blend(row[px], fill_col, fill_a);
            }
        }
    }
    /* Fast 3-part middle scanline band (zero corner math, premultiplied blend / direct fill) */
    if (mid_y0 < mid_y1) {
        int32_t ix0 = clamp_i(x + blw, x0, x1);
        int32_t ix1 = clamp_i(x + w - blw, ix0, x1);
        uint32_t f_ia = 255u - fill_a;
        uint32_t f_rb_a = (fill_col & 0x00FF00FFu) * fill_a + 0x00800080u;
        uint32_t f_g_a  = ((fill_col >> 8) & 0xFFu) * fill_a + 0x80u;
        uint32_t s_ia = 255u - stroke_a;
        uint32_t s_rb_a = (stroke_col & 0x00FF00FFu) * stroke_a + 0x00800080u;
        uint32_t s_g_a  = ((stroke_col >> 8) & 0xFFu) * stroke_a + 0x80u;
        for (int32_t py = mid_y0; py < mid_y1; ++py) {
            uint32_t *row = buf + (size_t)py * (size_t)stride;
            if (has_bdr && (py < y + blw || py >= y + h - blw)) {
                if (stroke_a >= 252u) { for (int32_t px = x0; px < x1; ++px) row[px] = stroke_col; }
                else {
                    for (int32_t px = x0; px < x1; ++px) {
                        uint32_t d = row[px];
                        uint32_t o_rb = ((s_rb_a + (d & 0x00FF00FFu) * s_ia) >> 8) & 0x00FF00FFu;
                        uint32_t o_g  = ((s_g_a  + ((d >> 8) & 0xFFu) * s_ia) >> 8) & 0xFFu;
                        row[px] = 0xFF000000u | o_rb | (o_g << 8);
                    }
                }
                continue;
            }
            if (has_bdr) {
                for (int32_t px = x0; px < ix0; ++px) row[px] = h_blend(row[px], stroke_col, stroke_a);
                for (int32_t px = ix1; px < x1; ++px) row[px] = h_blend(row[px], stroke_col, stroke_a);
            }
            if (fill_a >= 252u) {
                for (int32_t px = ix0; px < ix1; ++px) row[px] = fill_col;
            } else if (fill_a > 0u) {
                for (int32_t px = ix0; px < ix1; ++px) {
                    uint32_t d = row[px];
                    uint32_t o_rb = ((f_rb_a + (d & 0x00FF00FFu) * f_ia) >> 8) & 0x00FF00FFu;
                    uint32_t o_g  = ((f_g_a  + ((d >> 8) & 0xFFu) * f_ia) >> 8) & 0xFFu;
                    row[px] = 0xFF000000u | o_rb | (o_g << 8);
                }
            }
        }
    }
}

static void h_restore_box(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!g_b) return;
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    if (x1 <= x0 || y1 <= y0) return;
    size_t nb = (size_t)(x1 - x0) * 4u;
    for (int32_t py = y0; py < y1; ++py)
        memcpy(fb + (size_t)py * (size_t)stride + x0, g_b->bg + (size_t)py * (size_t)W + x0, nb);
    h_dirty_push(dl, x0, y0, x1 - x0, y1 - y0);
}

static void h_repaint_seg_range(uint32_t *fb, int32_t stride, int32_t first, int32_t count,
                                  int32_t x, int32_t y, int32_t w, int32_t h) {
    int32_t bx0 = x, by0 = y, bx1 = x + w, by1 = y + h, end = first + count;
    if (!g_b) return;
    if (first < 0) first = 0;
    if (end > g_b->seg_n) end = g_b->seg_n;
    for (int32_t idx = first; idx < end; ++idx) {
        uint32_t col = g_b->seg_col[idx];
        if (col == 0u) continue;
        const e84_seg_t *s = &g_b->segs[idx];
        if (s->bx + s->bw <= bx0 || s->bx >= bx1 || s->by + s->bh <= by0 || s->by >= by1) continue;
        for (int32_t k = s->s0; k < s->s1; ++k) {
            int32_t py = g_b->spans[k].y;
            if (py < by0 || py >= by1) continue;
            int32_t rx0 = g_b->spans[k].x0 > bx0 ? g_b->spans[k].x0 : bx0;
            int32_t rx1 = g_b->spans[k].x1 < (bx1 - 1) ? g_b->spans[k].x1 : (bx1 - 1);
            if (rx1 < rx0) continue;
            uint32_t *row = fb + (size_t)py * (size_t)stride;
            for (int32_t px = rx0; px <= rx1; ++px) row[px] = col;
        }
    }
}

static void h_repaint_segs_in_box(uint32_t *fb, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!g_b) return;
    h_repaint_seg_range(fb, stride, 0, g_b->seg_n, x, y, w, h);
}

void e84_fast_reset_boost_cache(void);

static void h_reset_buf_state(void) {
    if (!g_b) return;
    g_b->span_n = 0; g_b->seg_n = 0;
    g_b->np_n = 0; g_b->np_step = -1; g_b->np_col = 0u;
    g_b->primed = false;
    g_b->rpm = g_b->speed = g_b->gear_key = g_b->torque = g_b->torque_peak = 0;
    g_b->thr = g_b->brk = g_b->steer_x10 = 0;
    g_b->g_lat_x100 = g_b->g_lon_x100 = 0;
    g_b->g_tot_x100 = g_b->g_max_x100 = -2;
    g_b->clt = g_b->oil = g_b->iat = 0;
    g_b->shift_flash = g_b->red_state = 0;
    memset(&g_b->np_box, 0, sizeof(g_b->np_box));
    e84_fast_reset_boost_cache();
}

static void h_reset_and_blit_bg(uint32_t *canvas, int32_t stride) {
    if (!g_b || !canvas) return;
    if (stride == W) memcpy(canvas, g_b->bg, (size_t)W * (size_t)H * 4u);
    else for (int32_t y = 0; y < H; ++y)
        memcpy(canvas + (size_t)y * (size_t)stride, g_b->bg + (size_t)y * (size_t)W, (size_t)W * 4u);
}

static uint8_t g_vig_lut[1025];
static int g_vig_ready = 0;
static void ensure_vig_lut(void) {
    if (g_vig_ready) return;
    /* d2 ranges 0..467200; index = d2 >> 9 (0..912) */
    for (int i = 0; i <= 1024; ++i) {
        double d = sqrt((double)(i << 9));
        if (d <= 220.0) g_vig_lut[i] = 0;
        else {
            double vf = (d - 220.0) / 520.0;
            if (vf > 1.0) vf = 1.0;
            g_vig_lut[i] = (uint8_t)(vf * 148.0);
        }
    }
    g_vig_ready = 1;
}
static inline uint32_t blend_black(uint32_t dst, uint32_t a) {
    if (a == 0u) return dst;
    uint32_t ia = 255u - a;
    uint32_t d_rb = dst & 0x00FF00FFu, d_g = (dst >> 8) & 0xFFu;
    uint32_t o_rb = ((d_rb * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
    uint32_t o_g  = ((d_g  * ia + 0x80u) >> 8) & 0xFFu;
    return 0xFF000000u | o_rb | (o_g << 8);
}
static void h_bg_backdrop(uint32_t c_top, uint32_t c_bot, bool carbon) {
    if (!g_b) return;
    ensure_vig_lut();
    static uint32_t c_hi = E84_HEX(0x131720);
    static uint32_t c_lo = E84_HEX(0x06080b);
    uint32_t c_hi_sheen = h_blend(c_hi, E84_HEX(0xffffff), 7u);
    int ty = 0;
    for (int y = 0; y < H; ++y) {
        uint32_t base = h_lerp(c_top, c_bot, (double)y / (double)(H - 1));
        uint32_t *row = g_b->bg + (size_t)y * W;
        int dy = y - 240, dy2 = dy * dy;
        if (!carbon) {
            for (int x = 0; x < W; ++x) {
                int dx = x - 640;
                int idx = (dx * dx + dy2) >> 9;
                if (idx > 1024) idx = 1024;
                row[x] = blend_black(base, g_vig_lut[idx]);
            }
        } else {
            uint32_t cb_hi = h_blend(base, (ty == 0 || ty == 1 || ty == 5 || ty == 6) ? c_hi_sheen : c_hi, 166u);
            uint32_t cb_lo = h_blend(base, c_lo, 166u);
            int tx = 0;
            bool ty_lo = (ty < 5);
            for (int x = 0; x < W; ++x) {
                bool hi = ty_lo ? (tx < 5) : (tx >= 5);
                if (++tx == 10) tx = 0;
                int dx = x - 640;
                int idx = (dx * dx + dy2) >> 9;
                if (idx > 1024) idx = 1024;
                row[x] = blend_black(hi ? cb_hi : cb_lo, g_vig_lut[idx]);
            }
            if (++ty == 10) ty = 0;
        }
    }
}

static uint8_t g_sqrt_lut[513];
static int g_sqrt_ready = 0;
static void ensure_sqrt_lut(void) {
    if (g_sqrt_ready) return;
    for (int i = 0; i <= 512; ++i) {
        double f = sqrt((double)i / 512.0);
        int v = (int)(f * 255.0 + 0.5);
        g_sqrt_lut[i] = (uint8_t)(v > 255 ? 255 : v);
    }
    g_sqrt_ready = 1;
}
static void h_bg_glow(double cx, double cy, double r, uint32_t col, double max_alpha) {
    if (!g_b || r <= 0.0) return;
    ensure_sqrt_lut();
    int32_t icx = (int32_t)(cx + 0.5), icy = (int32_t)(cy + 0.5);
    int32_t ir2 = (int32_t)(r * r);
    if (ir2 <= 0) return;
    uint32_t ma = (uint32_t)(max_alpha * 255.0 + 0.5);
    /* Pure 32-bit fixed-point scale (zero uint64_t multiply inside 360k-px inner loop) */
    uint32_t max_sh = (uint32_t)(ir2 >> 4);
    if (max_sh == 0u) max_sh = 1u;
    uint32_t scale = (uint32_t)((512.0 * 4096.0) / (double)max_sh);
    int32_t x0 = clamp_i((int32_t)floor(cx - r), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        int32_t dy = y - icy, dy2 = dy * dy; uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            int32_t dx = x - icx, d2 = dx * dx + dy2;
            if (d2 >= ir2) continue;
            uint32_t idx = (((uint32_t)d2 >> 4) * scale) >> 12;
            if (idx > 512u) idx = 512u;
            uint32_t a = ((255u - g_sqrt_lut[idx]) * ma) >> 8;
            if (a > 1u) row[x] = h_blend(row[x], col, a);
        }
    }
}

static void h_bg_radial_disc(double cx, double cy, double r, uint32_t c_in, uint32_t c_mid, uint32_t c_out) {
    if (!g_b || r <= 0.0) return;
    ensure_sqrt_lut();
    uint32_t pal[256];
    for (int i = 0; i < 256; ++i) {
        double f = (double)i / 255.0;
        pal[i] = (f < 0.75) ? h_lerp(c_in, c_mid, f * (4.0 / 3.0)) : h_lerp(c_mid, c_out, (f - 0.75) * 4.0);
    }
    int32_t icx = (int32_t)(cx + 0.5), icy = (int32_t)(cy + 0.5);
    double r_in = (r > 1.0) ? (r - 0.6) : 0.0, r_in2 = r_in * r_in;
    double r_lim = r + 0.8, r_lim2 = r_lim * r_lim, inv_r = 1.0 / r;
    int32_t ir2 = (int32_t)r_lim2;
    uint32_t scale = (uint32_t)((512.0 * 65536.0) / (r * r));
    int32_t x0 = clamp_i((int32_t)floor(cx - r - 1), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r + 1), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r - 1), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r + 1), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        int32_t dy = y - icy, dy2 = dy * dy; uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            int32_t dx = x - icx, d2 = dx * dx + dy2;
            if (d2 > ir2) continue;
            if ((double)d2 <= r_in2) {
                uint32_t idx = (uint32_t)(((uint64_t)(uint32_t)d2 * scale) >> 16);
                if (idx > 512u) idx = 512u;
                row[x] = pal[g_sqrt_lut[idx]];
            } else {
                double d = sqrt((double)d2), f = d * inv_r;
                uint32_t pi = (uint32_t)(f * 255.0);
                if (pi > 255u) pi = 255u;
                double cov = (r + 0.5) - d;
                if (cov >= 1.0) row[x] = pal[pi];
                else if (cov > 0.0) row[x] = h_blend(row[x], pal[pi], (uint32_t)(cov * 255.0));
            }
        }
    }
}

static void h_bg_metallic_bezel(double cx, double cy, double r, double thick,
                                const double *pos, const uint32_t *cols, int32_t nstops) {
    if (!g_b) return;
    double r_in = r - thick * 0.5, r_out = r + thick * 0.5;
    int32_t icx = (int32_t)llround(cx), icy = (int32_t)llround(cy);
    int32_t ri_i = (int32_t)floor(r_in - 2.5), ro_i = (int32_t)ceil(r_out + 2.5);
    int32_t iri2 = (ri_i > 0) ? (ri_i * ri_i) : 0, iro2 = ro_i * ro_i;
    double r_in_l = r_in - 1.5, r_in_l2 = (r_in_l > 0.0) ? r_in_l * r_in_l : 0.0;
    double r_out_l2 = (r_out + 1.5) * (r_out + 1.5);
    int32_t x0 = clamp_i((int32_t)floor(cx - r_out - 2.0), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r_out + 2.0), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r_out - 2.0), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r_out + 2.0), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        int32_t idy = y - icy, idy2 = idy * idy;
        uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            int32_t idx = x - icx, id2 = idx * idx + idy2;
            if (id2 < iri2 || id2 > iro2) continue;
            double dx = (double)x - cx, dy = (double)y - cy, d2 = dx * dx + dy * dy;
            if (d2 < r_in_l2 || d2 > r_out_l2) continue;
            double d = sqrt(d2);
            double ang = atan2(dy, dx) + M_PI * 0.5;
            if (ang < 0.0) ang += M_PI * 2.0;
            double f = ang / (M_PI * 2.0);
            uint32_t mc = cols[nstops - 1];
            for (int32_t k = 0; k < nstops - 1; ++k) {
                if (f >= pos[k] && f <= pos[k + 1]) {
                    mc = h_lerp(cols[k], cols[k + 1], (pos[k + 1] > pos[k]) ? (f - pos[k]) / (pos[k + 1] - pos[k]) : 0.0);
                    break;
                }
            }
            if (d < r_in + 1.4) mc = h_blend(mc, E84_NAT(0, 0, 0), 190u);
            else if (d > r_out - 1.2) mc = h_blend(mc, E84_HEX(0xffffff), 64u);
            double cov = ((d - (r_in - 0.5)) < ((r_out + 0.5) - d)) ? (d - (r_in - 0.5)) : ((r_out + 0.5) - d);
            if (cov <= 0.0) continue;
            if (cov > 1.0) cov = 1.0;
            row[x] = h_blend(row[x], mc, (uint32_t)(cov * 255.0));
        }
    }
}

static void h_bg_aa_line(double x0, double y0, double x1, double y1, double half_w, uint32_t col, uint32_t alpha) {
    if (!g_b) return;
    double max_d = half_w + 0.6, max_d2 = max_d * max_d;
    int32_t ix0 = clamp_i((int32_t)floor((x0 < x1 ? x0 : x1) - half_w - 2.0), 0, W - 1);
    int32_t ix1 = clamp_i((int32_t)ceil((x0 > x1 ? x0 : x1) + half_w + 2.0), 0, W - 1);
    int32_t iy0 = clamp_i((int32_t)floor((y0 < y1 ? y0 : y1) - half_w - 2.0), 0, H - 1);
    int32_t iy1 = clamp_i((int32_t)ceil((y0 > y1 ? y0 : y1) + half_w + 2.0), 0, H - 1);
    double vx = x1 - x0, vy = y1 - y0, len2 = vx * vx + vy * vy;
    if (len2 < 1e-6) return;
    double inv_len2 = 1.0 / len2;
    for (int32_t y = iy0; y <= iy1; ++y) {
        double ry = (double)y - y0;
        uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = ix0; x <= ix1; ++x) {
            double rx = (double)x - x0;
            double t = (rx * vx + ry * vy) * inv_len2;
            if (t < 0.0) t = 0.0;
            if (t > 1.0) t = 1.0;
            double dx = rx - vx * t, dy = ry - vy * t;
            double dd2 = dx * dx + dy * dy;
            if (dd2 >= max_d2) continue;
            double cov = max_d - sqrt(dd2);
            if (cov > 1.0) cov = 1.0;
            row[x] = h_blend(row[x], col, (uint32_t)(cov * (double)alpha));
        }
    }
}

static void h_bg_aa_arc(double cx, double cy, double r, double a0, double a1, double lw, uint32_t col, uint32_t alpha) {
    if (!g_b) return;
    double r_in = r - lw * 0.5, r_out = r + lw * 0.5, span = a1 - a0;
    double r_in_l = r_in - 1.0, r_in_l2 = (r_in_l > 0.0) ? r_in_l * r_in_l : 0.0;
    double r_out_l = r_out + 1.0, r_out_l2 = r_out_l * r_out_l;
    /* Pure int32_t coarse ring reject skips 98% of bbox without int->double conversions! */
    int32_t icx = (int32_t)llround(cx), icy = (int32_t)llround(cy);
    int32_t ri_i = (int32_t)floor(r_in - 2.0), ro_i = (int32_t)ceil(r_out + 2.0);
    int32_t iri2 = (ri_i > 0) ? (ri_i * ri_i) : 0, iro2 = ro_i * ro_i;
    bool full_circle = (span >= M_PI * 2.0 - 1e-4);
    int32_t x0 = clamp_i((int32_t)floor(cx - r_out - 2), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r_out + 2), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r_out - 2), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r_out + 2), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        int32_t idy = y - icy, idy2 = idy * idy;
        uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            int32_t idx = x - icx, id2 = idx * idx + idy2;
            if (id2 < iri2 || id2 > iro2) continue;
            double dx = (double)x - cx, dy = (double)y - cy, d2 = dx * dx + dy * dy;
            if (d2 < r_in_l2 || d2 > r_out_l2) continue;
            if (!full_circle) {
                double rel = atan2(dy, dx) - a0;
                while (rel < 0.0) rel += M_PI * 2.0;
                while (rel >= M_PI * 2.0) rel -= M_PI * 2.0;
                if (rel > span) continue;
            }
            double d = sqrt(d2);
            double cov = ((d - (r_in - 0.5)) < ((r_out + 0.5) - d)) ? (d - (r_in - 0.5)) : ((r_out + 0.5) - d);
            if (cov <= 0.0) continue;
            if (cov > 1.0) cov = 1.0;
            row[x] = h_blend(row[x], col, (uint32_t)(cov * (double)alpha));
        }
    }
}

static void h_bg_glow_arc(double cx, double cy, double r, double a0, double a1, double lw, uint32_t col) {
    h_bg_aa_arc(cx, cy, r, a0, a1, lw + 10.0, col, 48u);
    h_bg_aa_arc(cx, cy, r, a0, a1, lw + 4.0,  col, 110u);
    h_bg_aa_arc(cx, cy, r, a0, a1, lw,        col, 255u);
}

static void h_bg_ticks(double cx, double cy, double r_out, double a0, double a1,
                       int32_t major, int32_t sub, double red_frac, bool show_nums,
                       uint32_t text_col, uint32_t red_col, double label_inset) {
    int32_t total = major * sub; double span = a1 - a0;
    if (!g_b) return;
    for (int32_t i = 0; i <= total; ++i) {
        double frac = (double)i / (double)total, ang = a0 + frac * span;
        bool is_maj = (i % sub == 0), is_mid = (!is_maj && sub % 2 == 0 && i % (sub / 2) == 0);
        bool in_red = (red_frac >= 0.0 && frac >= red_frac - 0.001);
        double len = is_maj ? 15.0 : (is_mid ? 9.5 : 5.0), hw = is_maj ? 1.2 : (is_mid ? 0.7 : 0.45);
        uint32_t col = in_red ? red_col : (is_maj ? text_col : E84_HEX(0xcbd5e1));
        uint32_t al  = in_red ? 255u : (is_maj ? 255u : 115u);
        h_bg_aa_line(cx + cos(ang) * r_out, cy + sin(ang) * r_out,
                     cx + cos(ang) * (r_out - len), cy + sin(ang) * (r_out - len), hw, col, al);
        if (is_maj && show_nums) {
            char b[16]; snprintf(b, sizeof(b), "%d", (int)(i / sub));
            double lr = r_out - label_inset;
            h_text_center(g_b->bg, W, (int32_t)llround(cx + cos(ang) * lr),
                          (int32_t)llround(cy + sin(ang) * lr), E84_FONT_16B, b, in_red ? red_col : text_col);
        }
    }
}

static void h_bg_poly_fill(const double *px, const double *py, int32_t n, uint32_t col) {
    if (!g_b || n < 3) return;
    double miny = py[0], maxy = py[0];
    for (int32_t i = 1; i < n; ++i) { if (py[i] < miny) miny = py[i]; if (py[i] > maxy) maxy = py[i]; }
    int32_t y0 = clamp_i((int32_t)floor(miny), 0, H - 1), y1 = clamp_i((int32_t)ceil(maxy), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        double sy = (double)y + 0.5, xs[16]; int32_t nx = 0;
        for (int32_t i = 0; i < n; ++i) {
            int32_t j = (i + 1) % n;
            if ((py[i] <= sy && py[j] > sy) || (py[j] <= sy && py[i] > sy))
                if (nx < 16) xs[nx++] = px[i] + (sy - py[i]) / (py[j] - py[i]) * (px[j] - px[i]);
        }
        if (nx >= 2) {
            double lx = xs[0], rx = xs[0];
            for (int32_t k = 1; k < nx; ++k) { if (xs[k] < lx) lx = xs[k]; if (xs[k] > rx) rx = xs[k]; }
            int32_t ix0 = clamp_i((int32_t)ceil(lx - 0.5), 0, W - 1), ix1 = clamp_i((int32_t)floor(rx - 0.5), 0, W - 1);
            uint32_t *row = g_b->bg + (size_t)y * W;
            for (int32_t x = ix0; x <= ix1; ++x) row[x] = col;
        }
    }
}

static void h_bg_m_stripes(double x, double y, double w, double h, double skew) {
    const uint32_t cols[3] = {E84_HEX(0x00a0e9), E84_HEX(0x1d3c8f), E84_HEX(0xe2231a)};
    for (int i = 0; i < 3; ++i) {
        double sx = x + (double)i * (w + 2.5);
        double px[4] = {sx + skew, sx + w + skew, sx + w, sx}, py[4] = {y, y, y + h, y + h};
        h_bg_poly_fill(px, py, 4, cols[i]);
    }
}

static void h_bg_oem_badge(int32_t slot_idx, int32_t slot_total, const char *id_str,
                           const char *short_name, uint32_t accent, bool top_right) {
    if (!g_b) return;
    int32_t pw = 212, ph = 22;
    int32_t px = top_right ? (E84_SAFE_X + E84_SAFE_W - pw - 6) : (W / 2 - pw / 2);
    int32_t py = top_right ? (E84_SAFE_Y + 6) : (E84_SAFE_Y + E84_SAFE_H - ph - 2);
    h_fill_rr(g_b->bg, W, px, py, pw, ph, 11, E84_HEX(0x0a0d12), 205u, E84_HEX(0xffffff), 52u, 1);
    h_bg_aa_arc((double)(px + 14), (double)(py + ph / 2), 4.0, 0.0, M_PI * 2.0, 1.8, accent, 255u);
    char b[64];
    snprintf(b, sizeof(b), "OPT %d/%d ` #%s %s", (int)(slot_idx + 1), (int)slot_total, id_str, short_name);
    h_text_center(g_b->bg, W, px + pw / 2 + 8, py + ph / 2, E84_FONT_11B, b, E84_HEX(0xe2e8f0));
}

/* ---- Cache + real-sample ring buffer state for the 4 redesigned boost widgets ---- */
static uint8_t  g_bhist[48];
static int32_t  g_bhist_cnt = 0;
static uint32_t g_bhist_seq = 0;
static uint32_t g_bhist_drawn_seq = 0;
static int32_t  g_last_map_mbar = 0;
static int32_t  g_last_baro_mbar = 1013;
static int32_t  g_w_boost_val = -2, g_w_boost_pk = -2, g_w_boost_valid = -1, g_w_hud_over = -1;
static int32_t  g_tap_base = -1, g_tap_n = 0;
static uint32_t g_tap_col[30];
static int32_t  g_brow_base = -1, g_brow_n = 0;
static uint32_t g_brow_col[24];
static uint8_t  g_trace_row_a[256];
static int32_t  g_trace_row_gh = 0;

/* ---- Passive 0x500 G-force state & refined design shared widgets ---- */
#define E84_G_TRAIL_MAX 24
static int16_t  g_gf_lon_mg = 0, g_gf_lat_mg = 0;
static int16_t  g_gf_tlon[E84_G_TRAIL_MAX], g_gf_tlat[E84_G_TRAIL_MAX];
static int32_t  g_gf_tcnt = 0;
static uint32_t g_gf_seq = 0, g_gf_drawn_seq = 0xFFFFFFFFu;
static int32_t  g_gf_valid = 0, g_gf_drawn_valid = -1;
static int32_t  g_mcl_base = -1, g_mcl_n = 0;
static int32_t  g_mcl_val = -2, g_mcl_vld = -1;
static int32_t  g_gt3_base = -1, g_gt3_n = 0;
static int32_t  g_gt3_val = -2, g_gt3_vld = -1;
static int32_t  g_bd_val = -2, g_bd_pk = -2, g_bd_vld = -1;
static e84_rect_t g_bd_nbox, g_bd_pbox;

void e84_fast_reset_boost_cache(void) {
    g_w_boost_val = -2;
    g_w_boost_pk = -2;
    g_w_boost_valid = -1;
    g_w_hud_over = -1;
    g_bhist_drawn_seq = 0xFFFFFFFFu;
    g_tap_base = -1; g_tap_n = 0;
    g_brow_base = -1; g_brow_n = 0;
    g_gf_drawn_seq = 0xFFFFFFFFu;
    g_gf_drawn_valid = -1;
    g_mcl_base = -1; g_mcl_n = 0; g_mcl_val = -2; g_mcl_vld = -1;
    g_gt3_base = -1; g_gt3_n = 0; g_gt3_val = -2; g_gt3_vld = -1;
    g_bd_val = -2; g_bd_pk = -2; g_bd_vld = -1;
    memset(&g_bd_nbox, 0, sizeof(g_bd_nbox));
    memset(&g_bd_pbox, 0, sizeof(g_bd_pbox));
}

static void draw_line_int(uint32_t *fb, int32_t stride, int32_t x0, int32_t y0,
                          int32_t x1, int32_t y1, int32_t sz, uint32_t col) {
    int32_t dx = abs(x1 - x0), sx = (x0 < x1) ? 1 : -1;
    int32_t dy = -abs(y1 - y0), sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy;
    int32_t half = sz / 2;
    for (;;) {
        h_fill_rect(fb, stride, x0 - half, y0 - half, sz, sz, col);
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void e84_fast_set_boost_trace(const uint8_t *hist, int32_t cnt, uint32_t seq,
                              int32_t map_mbar, int32_t baro_mbar) {
    if (cnt < 0) cnt = 0;
    if (cnt > 48) cnt = 48;
    if (hist && cnt > 0) memcpy(g_bhist, hist, (size_t)cnt);
    g_bhist_cnt = cnt;
    g_bhist_seq = seq;
    g_last_map_mbar = map_mbar;
    g_last_baro_mbar = baro_mbar;
}

void e84_fast_bg_subtle_grid(int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                             int32_t step, uint32_t col, uint32_t alpha) {
    if (!g_b || step < 8) return;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > W) x1 = W;
    if (y1 > H) y1 = H;
    for (int32_t x = x0; x <= x1; x += step)
        h_fill_rect_a(g_b->bg, W, x, y0, 1, y1 - y0, col, alpha);
    for (int32_t y = y0; y <= y1; y += step)
        h_fill_rect_a(g_b->bg, W, x0, y, x1 - x0, 1, col, alpha);
    /* Crisp tiny crosshairs at grid intersections (matching #17/#18 blueprint look) */
    uint32_t ca = alpha + 55u;
    if (ca > 200u) ca = 200u;
    for (int32_t y = y0 + step; y < y1; y += step * 2) {
        for (int32_t x = x0 + step; x < x1; x += step * 2) {
            h_fill_rect_a(g_b->bg, W, x - 3, y, 7, 1, E84_HEX(0x64748b), ca);
            h_fill_rect_a(g_b->bg, W, x, y - 3, 1, 7, E84_HEX(0x64748b), ca);
        }
    }
}

static int32_t h_bake_quad_seg(const double px[4], const double py[4], uint32_t off_col, uint32_t off_a);
void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                               int32_t first, int32_t count, const uint32_t *cols);

/* ---- 1. Elantra N Tapered Boost Companion Dial (#06 GT3) ---- */
void e84_fast_bg_boost_tapered(int32_t cx, int32_t cy, int32_t r) {
    if (!g_b) return;
    double ba0 = (135.0 * M_PI) / 180.0;
    double ba1 = (405.0 * M_PI) / 180.0;
    double rm = (double)r - 14.0;
    int32_t n = 30;
    h_bg_radial_disc((double)cx, (double)cy, (double)r + 2.0, E84_HEX(0x14141a), E84_HEX(0x0f0f13), E84_HEX(0x0a0a0e));
    h_bg_aa_arc((double)cx, (double)cy, (double)r + 1.5, 0.0, M_PI * 2.0, 2.0, E84_HEX(0x787882), 185u);
    g_tap_base = g_b->seg_n;
    g_tap_n = n;
    for (int32_t i = 0; i < n; ++i) {
        double t0 = (double)i / (double)n, t1 = (double)(i + 1) / (double)n;
        double a0 = ba0 + (ba1 - ba0) * t0, a1 = ba0 + (ba1 - ba0) * t1;
        double w0 = 5.0 + 11.0 * t0, w1 = 5.0 + 11.0 * t1;
        double sv = (t0 + t1) * 0.5 * 1.5;
        double px[4] = {
            cx + cos(a0) * (rm + w0 * 0.5), cx + cos(a1) * (rm + w1 * 0.5),
            cx + cos(a1) * (rm - w1 * 0.5), cx + cos(a0) * (rm - w0 * 0.5)
        };
        double py[4] = {
            cy + sin(a0) * (rm + w0 * 0.5), cy + sin(a1) * (rm + w1 * 0.5),
            cy + sin(a1) * (rm - w1 * 0.5), cy + sin(a0) * (rm - w0 * 0.5)
        };
        g_tap_col[i] = h_lerp(E84_HEX(0xf2c300), E84_HEX(0xd5001c), (double)i / (double)(n - 1));
        (void)h_bake_quad_seg(px, py, (sv >= 1.1) ? E84_HEX(0x521c20) : E84_HEX(0x2c2c34), 255u);
    }
    double ar11 = ba0 + (1.1 / 1.5) * (ba1 - ba0);
    h_bg_aa_line(cx + cos(ar11) * (rm - 10.0), cy + sin(ar11) * (rm - 10.0),
                 cx + cos(ar11) * (rm + 10.0), cy + sin(ar11) * (rm + 10.0),
                 1.1, E84_HEX(0xd5001c), 220u);
    h_text_center(g_b->bg, W, cx, cy - 22, E84_FONT_11B, "BOOST", E84_HEX(0xa1a1aa));
    h_text_center(g_b->bg, W, cx, cy + 22, E84_FONT_11B, "BAR", E84_HEX(0xf2c300));
    h_text_center(g_b->bg, W, cx - 28, cy + 44, E84_FONT_11B, "0", E84_HEX(0x82828c));
    h_text_center(g_b->bg, W, cx + 28, cy + 44, E84_FONT_11B, "1.5", E84_HEX(0xd5001c));
}

void e84_fast_render_boost_tapered(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                   int32_t cx, int32_t cy, int32_t r,
                                   const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hi) {
    (void)c_lo; (void)c_hi;
    if (!g_b || g_tap_base < 0 || g_tap_n <= 0) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t pk  = s->g_valid ? clamp_i((int32_t)s->g_max_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    if (g_b->primed && g_w_boost_val == val && g_w_boost_pk == pk && g_w_boost_valid == vld) return;
    g_w_boost_val = val; g_w_boost_pk = pk; g_w_boost_valid = vld;

    double ba0 = (135.0 * M_PI) / 180.0;
    double ba1 = (405.0 * M_PI) / 180.0;
    double rm = (double)r - 14.0;
    int32_t lit = vld ? (val * g_tap_n + 75) / 150 : 0;
    if (lit > g_tap_n) lit = g_tap_n;
    for (int32_t i = 0; i < g_tap_n; ++i)
        g_b->seg_col[g_tap_base + i] = (i < lit) ? g_tap_col[i] : 0u;

    h_restore_box(fb, stride, dl, cx - r + 2, cy - r + 2, (r - 2) * 2, (r - 2) * 2);
    h_repaint_seg_range(fb, stride, g_tap_base, g_tap_n, cx - r + 2, cy - r + 2, (r - 2) * 2, (r - 2) * 2);
    if (vld && pk > 5) {
        double ap = ba0 + ((double)pk / 150.0) * (ba1 - ba0);
        double ca = cos(ap), sa = sin(ap);
        draw_line_int(fb, stride,
                      cx + (int32_t)llround(ca * (rm - 11.0)), cy + (int32_t)llround(sa * (rm - 11.0)),
                      cx + (int32_t)llround(ca * (rm + 11.0)), cy + (int32_t)llround(sa * (rm + 11.0)),
                      2, E84_HEX(0xf2c300));
    }
    if (vld) {
        double av = ba0 + ((double)val / 150.0) * (ba1 - ba0);
        double ca = cos(av), sa = sin(av);
        draw_line_int(fb, stride,
                      cx + (int32_t)llround(ca * (rm - 10.0)), cy + (int32_t)llround(sa * (rm - 10.0)),
                      cx + (int32_t)llround(ca * (rm + 10.0)), cy + (int32_t)llround(sa * (rm + 10.0)),
                      3, E84_HEX(0xffffff));
    }
    char b[16];
    if (vld) snprintf(b, sizeof(b), "%d.%02d", val / 100, val % 100);
    else snprintf(b, sizeof(b), "--");
    h_text_center(fb, stride, cx, cy + 2, E84_FONT_24B, b,
                  !vld ? E84_HEX(0x64748b) : (val >= 110 ? E84_HEX(0xff463a) : E84_HEX(0xf8fafc)));
}

/* ---- 2. Koenigsegg Fighter-Jet HUD Vertical Boost Tape (#07 RS Runway) ---- */
void e84_fast_bg_boost_hud(int32_t x, int32_t y, int32_t w, int32_t h) {
    if (!g_b) return;
    h_fill_rr(g_b->bg, W, x, y, w, h, 6, E84_HEX(0x0a0e14), 232u, E84_HEX(0xffffff), 22u, 1);
    int32_t ax = x + 46, ty0 = y + 22, ty1 = y + h - 22, th = ty1 - ty0;
    h_fill_rect_a(g_b->bg, W, ax - 15, ty0, 14, th, E84_HEX(0xffffff), 18u);
    h_fill_rect_a(g_b->bg, W, ax, ty0, 1, th, E84_HEX(0x788ca5), 165u);
    int32_t yr = ty1 - (th * 110) / 150;
    h_fill_rect_a(g_b->bg, W, ax - 15, ty0, 14, yr - ty0, E84_HEX(0xe60012), 72u);
    for (int i = 0; i <= 15; ++i) {
        int32_t yy = ty1 - (th * i) / 15;
        bool maj = (i % 5 == 0);
        bool red = (i >= 11);
        h_fill_rect_a(g_b->bg, W, ax, yy, maj ? 11 : 6, maj ? 2 : 1,
                      red ? E84_HEX(0xe60012) : (maj ? E84_HEX(0xf0f5fc) : E84_HEX(0x8c9baf)),
                      red ? 245u : (maj ? 230u : 120u));
        if (maj) {
            char b[12];
            snprintf(b, sizeof(b), "%d.%d", i / 10, i % 10);
            h_text_right(g_b->bg, W, ax - 19, yy, E84_FONT_11B, b,
                         red ? E84_HEX(0xe60012) : E84_HEX(0x94a3b8));
        }
    }
    h_text_right(g_b->bg, W, x + w - 16, y + 28, E84_FONT_11B, "BOOST HUD", E84_HEX(0x38bdf8));
}

void e84_fast_render_boost_hud(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                               int32_t x, int32_t y, int32_t w, int32_t h,
                               const telemetry_snapshot_t *s, uint32_t c_norm, uint32_t c_hot) {
    if (!g_b) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t pk  = s->g_valid ? clamp_i((int32_t)s->g_max_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    bool over = (vld && val >= 110);
    int32_t over_i = over ? 1 : 0;
    bool all = !g_b->primed;
    bool chg_val = all || (g_w_boost_val != val) || (g_w_boost_valid != vld);
    bool chg_pk  = all || (g_w_boost_pk != pk)   || (g_w_boost_valid != vld);
    bool chg_ovr = all || (g_w_hud_over != over_i);
    if (!chg_val && !chg_pk && !chg_ovr) return;
    g_w_boost_val = val; g_w_boost_pk = pk; g_w_boost_valid = vld; g_w_hud_over = over_i;

    uint32_t hc = over ? c_hot : c_norm;
    /* 1. Corner reticles (update only when overboost state flips or first prime) */
    if (chg_ovr) {
        int32_t cl = 16;
        h_fill_rect(fb, stride, x, y, cl, 2, hc);
        h_fill_rect(fb, stride, x, y, 2, cl, hc);
        h_fill_rect(fb, stride, x + w - cl, y, cl, 2, hc);
        h_fill_rect(fb, stride, x + w - 2, y, 2, cl, hc);
        h_fill_rect(fb, stride, x, y + h - 2, cl, 2, hc);
        h_fill_rect(fb, stride, x, y + h - cl, 2, cl, hc);
        h_fill_rect(fb, stride, x + w - cl, y + h - 2, cl, 2, hc);
        h_fill_rect(fb, stride, x + w - 2, y + h - cl, 2, cl, hc);
        h_dirty_push(dl, x, y, cl, cl);
        h_dirty_push(dl, x + w - cl, y, cl, cl);
        h_dirty_push(dl, x, y + h - cl, cl, cl);
        h_dirty_push(dl, x + w - cl, y + h - cl, cl, cl);
    }

    /* 2. Narrow vertical tape sub-rect (~38x152 = 5.7k px vs 43.4k px full card!) */
    int32_t ax = x + 46, ty0 = y + 22, ty1 = y + h - 22, th = ty1 - ty0;
    if (chg_val || chg_pk) {
        h_restore_box(fb, stride, dl, ax - 19, ty0 - 8, 39, th + 16);
        int32_t yr = ty1 - (th * 110) / 150;
        int32_t yv = ty1 - (th * val) / 150;
        if (vld && val > 0) {
            int32_t cyan_top = (yv > yr) ? yv : yr;
            if (cyan_top < ty1) h_fill_rect(fb, stride, ax - 14, cyan_top, 12, ty1 - cyan_top, c_norm);
            if (yv < yr)        h_fill_rect(fb, stride, ax - 14, yv, 12, yr - yv, c_hot);
            for (int32_t d = 0; d < 7; ++d)
                h_fill_rect(fb, stride, ax + 4 + d * 2, yv - d, 2, d * 2 + 1, E84_HEX(0xffffff));
        }
        if (vld && pk > 5) {
            int32_t yp = ty1 - (th * pk) / 150;
            h_fill_rect(fb, stride, ax - 18, yp - 1, 34, 2, E84_HEX(0xfacc15));
        }
    }

    /* 3. Numeric value sub-rect + overboost label */
    char b[24];
    int32_t rx = x + w - 16;
    if (chg_val) {
        h_restore_box(fb, stride, dl, x + 76, y + 60, w - 88, 78);
        if (vld) snprintf(b, sizeof(b), "%d.%02d", val / 100, val % 100);
        else snprintf(b, sizeof(b), "--");
        h_text_right(fb, stride, rx, y + 86, E84_FONT_42I, b,
                     !vld ? E84_HEX(0x64748b) : (over ? E84_HEX(0xff443a) : E84_HEX(0xf8fafc)));
        h_text_right(fb, stride, rx, y + 128, E84_FONT_11B, over ? "BAR ` OVERBOOST" : "BAR",
                     over ? c_hot : E84_HEX(0x94a3b8));
    }
    /* 4. PEAK sub-rect (only when peak changes) */
    if (chg_pk) {
        h_restore_box(fb, stride, dl, x + 76, y + 142, w - 88, 24);
        if (vld) snprintf(b, sizeof(b), "PEAK %d.%02d BAR", pk / 100, pk % 100);
        else snprintf(b, sizeof(b), "PEAK --");
        h_text_right(fb, stride, rx, y + 154, E84_FONT_11B, b, E84_HEX(0xfacc15));
    }
}

/* ---- 3. Ferrari SF90 Sweeping 24-Seg Boost Brow (#09 McLaren) ---- */
void e84_fast_bg_boost_brow(int32_t fx, int32_t fy, int32_t fw, int32_t fh) {
    if (!g_b) return;
    h_fill_rr(g_b->bg, W, fx, fy, fw, fh, 10, E84_HEX(0x0e0f13), 235u, E84_HEX(0xff8000), 125u, 1);
    double acx = (double)fx + (double)fw * 0.5;
    double acy = (double)fy + 566.0;
    double ar  = 552.0;
    double aa0 = (250.5 * M_PI) / 180.0;
    double aa1 = (289.5 * M_PI) / 180.0;
    int32_t m = 24;
    double asp = (aa1 - aa0) / (double)m;
    double gap = asp * 0.16;
    g_brow_base = g_b->seg_n;
    g_brow_n = m;
    for (int32_t i = 0; i < m; ++i) {
        double t0 = aa0 + (double)i * asp + gap * 0.5;
        double t1 = aa0 + (double)(i + 1) * asp - gap * 0.5;
        double sv = ((double)i + 0.5) / (double)m * 1.5;
        double px[4] = {
            acx + cos(t0) * (ar - 13.0), acx + cos(t0) * ar,
            acx + cos(t1) * ar,          acx + cos(t1) * (ar - 13.0)
        };
        double py[4] = {
            acy + sin(t0) * (ar - 13.0), acy + sin(t0) * ar,
            acy + sin(t1) * ar,          acy + sin(t1) * (ar - 13.0)
        };
        g_brow_col[i] = (sv >= 1.1) ? E84_HEX(0xff2d20) : h_lerp(E84_HEX(0xff8000), E84_HEX(0xffb000), sv / 1.1);
        (void)h_bake_quad_seg(px, py, (sv >= 1.1) ? E84_HEX(0xff2d20) : E84_HEX(0xffffff), (sv >= 1.1) ? 72u : 24u);
    }
    h_text_left(g_b->bg, W, fx + 20, fy + 66, E84_FONT_11B, "TURBO BOOST", E84_HEX(0xc3cddb));
    h_text_left(g_b->bg, W, fx + 20, fy + 86, E84_FONT_11B, "0.0-1.5 BAR", E84_HEX(0x828c9b));
    h_text_right(g_b->bg, W, fx + fw - 20, fy + 66, E84_FONT_11B, "BAR", E84_HEX(0xff8000));
}

void e84_fast_render_boost_brow(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                int32_t fx, int32_t fy, int32_t fw, int32_t fh,
                                const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_mid, uint32_t c_hot) {
    (void)fh; (void)c_lo; (void)c_mid;
    if (!g_b || g_brow_base < 0 || g_brow_n <= 0) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t pk  = s->g_valid ? clamp_i((int32_t)s->g_max_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    bool all = !g_b->primed;
    bool chg_val = all || (g_w_boost_val != val) || (g_w_boost_valid != vld);
    bool chg_pk  = all || (g_w_boost_pk != pk)   || (g_w_boost_valid != vld);
    if (!chg_val && !chg_pk) return;
    g_w_boost_val = val; g_w_boost_pk = pk; g_w_boost_valid = vld;

    h_restore_box(fb, stride, dl, fx + 12, fy + 8, fw - 24, 52);
    int32_t lit = vld ? (val * g_brow_n + 75) / 150 : 0;
    if (lit > g_brow_n) lit = g_brow_n;
    for (int32_t i = 0; i < g_brow_n; ++i)
        g_b->seg_col[g_brow_base + i] = (i < lit) ? g_brow_col[i] : 0u;
    h_repaint_seg_range(fb, stride, g_brow_base, g_brow_n, fx + 12, fy + 8, fw - 24, 52);

    if (vld && pk > 5) {
        double acx = (double)fx + (double)fw * 0.5;
        double acy = (double)fy + 566.0;
        double ar  = 552.0;
        double aa0 = (250.5 * M_PI) / 180.0;
        double aa1 = (289.5 * M_PI) / 180.0;
        double ap = aa0 + ((double)pk / 150.0) * (aa1 - aa0);
        double ca = cos(ap), sa = sin(ap);
        draw_line_int(fb, stride,
                      (int32_t)llround(acx + ca * (ar - 17.0)), (int32_t)llround(acy + sa * (ar - 17.0)),
                      (int32_t)llround(acx + ca * (ar + 3.0)),  (int32_t)llround(acy + sa * (ar + 3.0)),
                      3, E84_HEX(0xfacc15));
    }

    char b[20];
    if (chg_val) {
        h_restore_box(fb, stride, dl, fx + fw / 2 - 72, fy + 56, 144, 42);
        if (vld) snprintf(b, sizeof(b), "%d.%02d", val / 100, val % 100);
        else snprintf(b, sizeof(b), "--");
        h_text_center(fb, stride, fx + fw / 2 + 4, fy + 74, E84_FONT_42I, b,
                      !vld ? E84_HEX(0x64748b) : (val >= 110 ? c_hot : E84_HEX(0xffffff)));
    }
    if (chg_pk) {
        h_restore_box(fb, stride, dl, fx + fw - 108, fy + 74, 92, 24);
        if (vld) snprintf(b, sizeof(b), "PEAK %d.%02d", pk / 100, pk % 100);
        else snprintf(b, sizeof(b), "PEAK --");
        h_text_right(fb, stride, fx + fw - 20, fy + 86, E84_FONT_11B, b, E84_HEX(0xfacc15));
    }
}

/* ---- 4. Haltech/LogR Real-Time Scrolling Boost Trace (#10 GT-R & #16 BMW Live) ---- */
static void ensure_trace_row_a(int32_t gh) {
    if (gh <= 0 || gh > 256 || g_trace_row_gh == gh) return;
    int32_t denom = (gh > 1) ? (gh - 1) : 1;
    for (int32_t r = 0; r < gh; ++r) {
        int32_t tf = ((gh - 1 - r) * 255) / denom;
        g_trace_row_a[r] = (uint8_t)(14u + (uint32_t)((tf * tf * 96) / 65025));
    }
    g_trace_row_gh = gh;
}

void e84_fast_bg_boost_trace(int32_t gx, int32_t gy, int32_t gw, int32_t gh) {
    if (!g_b) return;
    ensure_trace_row_a(gh);
    h_fill_rr(g_b->bg, W, gx - 1, gy - 1, gw + 2, gh + 2, 4, E84_HEX(0x05070a), 255u, E84_HEX(0xffffff), 28u, 1);
    for (int i = 0; i <= 3; ++i) {
        int32_t tv = i * 5;
        int32_t yy = gy + gh - 1 - (gh * tv) / 15;
        char b[8];
        snprintf(b, sizeof(b), "%d.%d", tv / 10, tv % 10);
        h_text_right(g_b->bg, W, gx - 6, yy, E84_FONT_11B, b, (tv == 15) ? E84_HEX(0xef4444) : E84_HEX(0x94a3b8));
    }
}

void e84_fast_render_boost_trace(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                 int32_t gx, int32_t gy, int32_t gw, int32_t gh,
                                 const telemetry_snapshot_t *s, uint32_t col, uint32_t hot_col) {
    if (!g_b || gw < 8 || gh < 8) return;
    if (gw > 384) gw = 384;
    if (gh > 256) gh = 256;
    ensure_trace_row_a(gh);
    int32_t pk  = s->g_valid ? clamp_i((int32_t)s->g_max_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    /* NOTE: only redraw when real sample history changes, peak changes, or valid flips (NOT on EMA val drift!) */
    if (g_b->primed && g_bhist_drawn_seq == g_bhist_seq && g_w_boost_pk == pk && g_w_boost_valid == vld)
        return;
    g_bhist_drawn_seq = g_bhist_seq;
    g_w_boost_pk = pk; g_w_boost_valid = vld;

    h_restore_box(fb, stride, dl, gx, gy, gw, gh);
    h_fill_rect_a(fb, stride, gx, gy + gh - 1 - (gh * 5) / 15, gw, 1, E84_HEX(0xffffff), 22u);
    h_fill_rect_a(fb, stride, gx, gy + gh - 1 - (gh * 10) / 15, gw, 1, E84_HEX(0xffffff), 34u);
    h_fill_rect_a(fb, stride, gx, gy + gh - 1 - (gh * 11) / 15, gw, 1, E84_HEX(0xef4444), 125u);
    if (vld && pk > 5) {
        int32_t yp = gy + gh - 1 - (gh * pk) / 150;
        for (int32_t sx = 0; sx < gw; sx += 10) {
            int32_t sw = (sx + 5 <= gw) ? 5 : (gw - sx);
            h_fill_rect_a(fb, stride, gx + sx, yp, sw, 1, E84_HEX(0xfacc15), 210u);
        }
    }
    if (g_bhist_cnt <= 0) return;

    int32_t y_red = gy + gh - 1 - ((gh - 2) * 110) / 150;
    int32_t start_x = (g_bhist_cnt == 1) ? (gw - 1) : 0;
    int16_t yc_arr[384];
    int32_t min_yc = gy + gh;
    int32_t num_scale = (g_bhist_cnt - 1) * 256;
    int32_t denom_x = (gw > 1) ? (gw - 1) : 1;
    for (int32_t x = 0; x < gw; ++x) {
        int32_t bv;
        if (g_bhist_cnt == 1) {
            bv = g_bhist[0];
        } else {
            int32_t pos = (x * num_scale) / denom_x;
            int32_t idx = pos >> 8;
            int32_t frc = pos & 255;
            if (idx >= g_bhist_cnt - 1) bv = g_bhist[g_bhist_cnt - 1];
            else bv = g_bhist[idx] + (((int32_t)g_bhist[idx + 1] - (int32_t)g_bhist[idx]) * frc >> 8);
        }
        if (bv < 0) bv = 0;
        if (bv > 150) bv = 150;
        int32_t yc = gy + gh - 2 - ((gh - 4) * bv) / 150;
        if (yc < gy) yc = gy;
        if (yc >= gy + gh) yc = gy + gh - 1;
        yc_arr[x] = (int16_t)yc;
        if (x >= start_x && yc < min_yc) min_yc = yc;
    }

    /* Row-major gradient fill: zero divisions, optimal L1 D-cache locality */
    uint32_t col_rb = col & 0x00FF00FFu, col_g = (col >> 8) & 0xFFu;
    uint32_t hot_rb = hot_col & 0x00FF00FFu, hot_g = (hot_col >> 8) & 0xFFu;
    for (int32_t fy = min_yc; fy < gy + gh; ++fy) {
        uint32_t a = g_trace_row_a[fy - gy];
        uint32_t ia = 255u - a;
        uint32_t f_rb_a = ((fy < y_red) ? hot_rb : col_rb) * a + 0x00800080u;
        uint32_t f_g_a  = ((fy < y_red) ? hot_g  : col_g)  * a + 0x80u;
        uint32_t *row = fb + (size_t)fy * (size_t)stride + gx;
        for (int32_t x = start_x; x < gw; ++x) {
            if (fy >= yc_arr[x]) {
                uint32_t d = row[x];
                uint32_t o_rb = ((f_rb_a + (d & 0x00FF00FFu) * ia) >> 8) & 0x00FF00FFu;
                uint32_t o_g  = ((f_g_a  + ((d >> 8) & 0xFFu) * ia) >> 8) & 0xFFu;
                row[x] = 0xFF000000u | o_rb | (o_g << 8);
            }
        }
    }

    /* Crisp 2px polyline pass */
    int32_t prev_y = -1;
    for (int32_t x = start_x; x < gw; ++x) {
        int32_t yc = yc_arr[x];
        int32_t ly0 = (prev_y >= 0) ? (prev_y < yc ? prev_y : yc) : yc;
        int32_t ly1 = (prev_y >= 0) ? (prev_y > yc ? prev_y : yc) : yc;
        if (ly1 - ly0 < 1) ly1 = ly0 + 1;
        for (int32_t fy = ly0; fy <= ly1 && fy < gy + gh; ++fy)
            fb[(size_t)fy * (size_t)stride + gx + x] = (fy < y_red) ? hot_col : col;
        prev_y = yc;
    }

    int32_t ly = prev_y;
    if (ly < gy + 5) ly = gy + 5;
    if (ly > gy + gh - 6) ly = gy + gh - 6;
    h_fill_rr(fb, stride, gx + gw - 10, ly - 5, 10, 10, 5, col, 110u, 0u, 0u, 0);
    h_fill_rr(fb, stride, gx + gw - 8, ly - 3, 6, 6, 3, E84_HEX(0xffffff), 255u, 0u, 0u, 0);
}

int32_t e84_fast_get_map_mbar(void)  { return g_last_map_mbar; }
int32_t e84_fast_get_baro_mbar(void) { return g_last_baro_mbar; }

void e84_fast_set_gforce(int16_t lon_mg, int16_t lat_mg, bool valid,
                         const int16_t *tlon, const int16_t *tlat,
                         int32_t tcnt, uint32_t seq) {
    if (tcnt < 0) tcnt = 0;
    if (tcnt > E84_G_TRAIL_MAX) tcnt = E84_G_TRAIL_MAX;
    g_gf_lon_mg = lon_mg;
    g_gf_lat_mg = lat_mg;
    g_gf_valid = valid ? 1 : 0;
    g_gf_tcnt = tcnt;
    if (tcnt > 0 && tlon && tlat) {
        memcpy(g_gf_tlon, tlon, (size_t)tcnt * sizeof(int16_t));
        memcpy(g_gf_tlat, tlat, (size_t)tcnt * sizeof(int16_t));
    }
    g_gf_seq = seq;
}

static void draw_disc_aa_solid(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy,
                               int32_t r, uint32_t col) {
    int32_t r2 = r * r;
    for (int32_t dy = -r; dy <= r; ++dy) {
        int32_t py = cy + dy;
        if ((unsigned)py >= (unsigned)H) continue;
        uint32_t *row = fb + (size_t)py * (size_t)stride;
        int32_t dy2 = dy * dy;
        for (int32_t dx = -r; dx <= r; ++dx) {
            if (dx * dx + dy2 <= r2) {
                int32_t px = cx + dx;
                if ((unsigned)px < (unsigned)W) row[px] = col;
            }
        }
    }
}

void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes) {
    if (!g_b) return;
    /* 3 concentric rings: 0.2 / 0.4 / 0.6 G */
    h_bg_aa_arc((double)cx, (double)cy, (double)r / 3.0, 0.0, M_PI * 2.0, 0.75, E84_HEX(0x394554), 255u);
    h_bg_aa_arc((double)cx, (double)cy, (double)(r * 2) / 3.0, 0.0, M_PI * 2.0, 0.75, E84_HEX(0x394554), 255u);
    h_bg_aa_arc((double)cx, (double)cy, (double)r, 0.0, M_PI * 2.0, 1.0, E84_HEX(0x5b6472), 255u);
    /* 24 radial ticks (major every 45 deg) */
    for (int i = 0; i < 24; ++i) {
        double a = ((double)i * 15.0 * M_PI) / 180.0;
        double tl = (i % 3 == 0) ? 6.0 : 3.0;
        h_bg_aa_line((double)cx + cos(a) * (double)r, (double)cy + sin(a) * (double)r,
                     (double)cx + cos(a) * ((double)r - tl), (double)cy + sin(a) * ((double)r - tl),
                     0.6, (i % 3 == 0) ? E84_HEX(0x9daaba) : E84_HEX(0x5b6472), 255u);
    }
    h_bg_aa_line((double)(cx - r), (double)cy, (double)(cx + r), (double)cy, 0.6, E84_HEX(0x536277), 255u);
    h_bg_aa_line((double)cx, (double)(cy - r), (double)cx, (double)(cy + r), 0.6, E84_HEX(0x536277), 255u);
    draw_disc_aa_solid(g_b->bg, W, cx, cy, 2, E84_HEX(0xf5f7fb));
    if (show_axes) {
        h_text_center(g_b->bg, W, cx + r + 13, cy, E84_FONT_11B, "R", E84_HEX(0x9daaba));
        h_text_center(g_b->bg, W, cx, cy - r - 12, E84_FONT_11B, "+", E84_HEX(0x9daaba));
        h_text_center(g_b->bg, W, cx - r - 13, cy, E84_FONT_11B, "L", E84_HEX(0x9daaba));
        h_text_center(g_b->bg, W, cx, cy + r + 12, E84_FONT_11B, "-", E84_HEX(0x9daaba));
    }
}

static void gball_xy(int32_t cx, int32_t cy, int32_t r, int32_t lon_mg, int32_t lat_mg,
                     int32_t *ox, int32_t *oy) {
    int32_t dx = -(lat_mg * r) / 600;
    int32_t dy = -(lon_mg * r) / 600;
    int32_t maxr = (r > 7) ? (r - 7) : 0;
    int32_t d2 = dx * dx + dy * dy;
    if (d2 > maxr * maxr) {
        double d = sqrt((double)d2);
        dx = (int32_t)llround((double)dx * (double)maxr / d);
        dy = (int32_t)llround((double)dy * (double)maxr / d);
    }
    *ox = cx + dx;
    *oy = cy + dy;
}

void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                           int32_t cx, int32_t cy, int32_t r, uint32_t accent) {
    if (!g_b) return;
    if (g_b->primed && g_gf_drawn_seq == g_gf_seq && g_gf_drawn_valid == g_gf_valid) return;
    g_gf_drawn_seq = g_gf_seq;
    g_gf_drawn_valid = g_gf_valid;

    /* Restore circular interior disc from bg so diagonal outer ticks / peak triangles stay intact */
    {
        int32_t rr = r + 1;
        int32_t rr2 = rr * rr;
        for (int32_t dy = -rr; dy <= rr; ++dy) {
            int32_t py = cy + dy;
            if ((unsigned)py >= (unsigned)H) continue;
            int32_t rem = rr2 - dy * dy;
            int32_t dxm = (int32_t)sqrt((double)rem);
            int32_t x0 = cx - dxm, x1 = cx + dxm;
            if (x0 < 0) x0 = 0;
            if (x1 >= W) x1 = W - 1;
            if (x1 >= x0)
                memcpy(fb + (size_t)py * (size_t)stride + x0,
                       g_b->bg + (size_t)py * (size_t)W + x0,
                       (size_t)(x1 - x0 + 1) * 4u);
        }
        h_dirty_push(dl, cx - rr, cy - rr, rr * 2 + 1, rr * 2 + 1);
    }
    if (!g_gf_valid) return;

    /* Faded polyline trail */
    if (g_gf_tcnt >= 2) {
        int32_t px = 0, py = 0;
        for (int32_t i = 0; i < g_gf_tcnt; ++i) {
            int32_t qx = 0, qy = 0;
            gball_xy(cx, cy, r, g_gf_tlon[i], g_gf_tlat[i], &qx, &qy);
            if (i > 0) {
                double f = (double)i / (double)(g_gf_tcnt - 1);
                uint32_t tc = h_lerp(E84_HEX(0x161b22), accent, f * f);
                draw_line_int(fb, stride, px, py, qx, qy, 3, tc);
            }
            px = qx; py = qy;
        }
    }

    int32_t bx = cx, by = cy;
    gball_xy(cx, cy, r, g_gf_lon_mg, g_gf_lat_mg, &bx, &by);
    draw_disc_aa_solid(fb, stride, bx, by, 7, E84_HEX(0xf5f7fb));
    draw_disc_aa_solid(fb, stride, bx, by, 5, accent);
}

/* ---- Segmented upward orange boost arc (#04 McLaren 720S refined) ---- */
void e84_fast_bg_boost_arc_mcl(int32_t cx, int32_t cy, int32_t r) {
    if (!g_b) return;
    static const char *const lbl[4] = {"0", ".5", "1", "1.5"};
    const int32_t n = 30;
    g_mcl_base = g_b->seg_n;
    g_mcl_n = n;
    for (int32_t i = 0; i < n; ++i) {
        double a0 = ((215.0 + (double)i * (110.0 / (double)n)) * M_PI) / 180.0;
        double a1 = ((215.0 + (double)i * (110.0 / (double)n) + 2.92) * M_PI) / 180.0;
        double r_in = (double)r - 7.5, r_out = (double)r + 7.5;
        double px[4] = {cx + cos(a0) * r_in, cx + cos(a0) * r_out, cx + cos(a1) * r_out, cx + cos(a1) * r_in};
        double py[4] = {cy + sin(a0) * r_in, cy + sin(a0) * r_out, cy + sin(a1) * r_out, cy + sin(a1) * r_in};
        (void)h_bake_quad_seg(px, py, (i < 22) ? E84_HEX(0x343439) : E84_HEX(0x582226), 255u);
    }
    for (int i = 0; i < 4; ++i) {
        double a = ((215.0 + (double)i * (110.0 / 3.0)) * M_PI) / 180.0;
        h_text_center(g_b->bg, W,
                      (int32_t)llround((double)cx + cos(a) * ((double)r + 18.0)),
                      (int32_t)llround((double)cy + sin(a) * ((double)r + 18.0)),
                      E84_FONT_11B, lbl[i], E84_HEX(0x9daaba));
    }
}

void e84_fast_render_boost_arc_mcl(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                   const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hot) {
    if (!g_b || g_mcl_base < 0 || g_mcl_n <= 0) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    if (g_b->primed && g_mcl_val == val && g_mcl_vld == vld) return;
    g_mcl_val = val; g_mcl_vld = vld;
    int32_t lit = vld ? (val * g_mcl_n + 75) / 150 : 0;
    if (lit > g_mcl_n) lit = g_mcl_n;
    uint32_t cols[30];
    for (int32_t i = 0; i < g_mcl_n; ++i) {
        cols[i] = (i >= lit) ? 0u : ((i >= 22) ? c_hot : c_lo);
    }
    e84_fast_update_seg_group(fb, stride, dl, g_mcl_base, g_mcl_n, cols);
}

/* ---- Right-side sweeping boost arc flanking GT3 big tach (#05 GT3 refined) ---- */
void e84_fast_bg_boost_arc_gt3(int32_t cx, int32_t cy, int32_t r) {
    if (!g_b) return;
    static const char *const lbl[4] = {"0", ".5", "1", "1.5"};
    const int32_t n = 24;
    g_gt3_base = g_b->seg_n;
    g_gt3_n = n;
    for (int32_t i = 0; i < n; ++i) {
        /* Bottom 396 deg = 0 bar, top 324 deg = 1.5 bar */
        double a0 = ((396.0 - (double)i * (72.0 / (double)n)) * M_PI) / 180.0;
        double a1 = ((396.0 - (double)(i + 1) * (72.0 / (double)n)) * M_PI) / 180.0;
        double r_in = (double)r - 5.0, r_out = (double)r + 5.0;
        double px[4] = {cx + cos(a0) * r_in, cx + cos(a0) * r_out, cx + cos(a1) * r_out, cx + cos(a1) * r_in};
        double py[4] = {cy + sin(a0) * r_in, cy + sin(a0) * r_out, cy + sin(a1) * r_out, cy + sin(a1) * r_in};
        (void)h_bake_quad_seg(px, py, (i >= 17) ? E84_HEX(0x4c2426) : E84_HEX(0x323038), 255u);
    }
    for (int i = 0; i < 4; ++i) {
        double a = ((396.0 - (double)i * 24.0) * M_PI) / 180.0;
        h_text_center(g_b->bg, W,
                      (int32_t)llround((double)cx + cos(a) * ((double)r + 18.0)),
                      (int32_t)llround((double)cy + sin(a) * ((double)r + 18.0)),
                      E84_FONT_11B, lbl[i], E84_HEX(0xf5f7fb));
    }
}

void e84_fast_render_boost_arc_gt3(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                   const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hot) {
    if (!g_b || g_gt3_base < 0 || g_gt3_n <= 0) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    if (g_b->primed && g_gt3_val == val && g_gt3_vld == vld) return;
    g_gt3_val = val; g_gt3_vld = vld;
    int32_t lit = vld ? (val * g_gt3_n + 75) / 150 : 0;
    if (lit > g_gt3_n) lit = g_gt3_n;
    uint32_t cols[24];
    for (int32_t i = 0; i < g_gt3_n; ++i) {
        cols[i] = (i >= lit) ? 0u : ((i >= 17) ? c_hot : c_lo);
    }
    e84_fast_update_seg_group(fb, stride, dl, g_gt3_base, g_gt3_n, cols);
}

/* ---- Compact mechanical-style round boost dial (#03 Ferrari Corsa refined) ---- */
static void draw_tri_poly(uint32_t *fb, int32_t stride,
                          int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                          uint32_t col, e84_rect_t *out) {
    int32_t vx[3] = {x0, x1, x2}, vy[3] = {y0, y1, y2};
    int32_t miny = vy[0], maxy = vy[0], minx = vx[0], maxx = vx[0];
    for (int i = 1; i < 3; ++i) {
        if (vy[i] < miny) miny = vy[i];
        if (vy[i] > maxy) maxy = vy[i];
        if (vx[i] < minx) minx = vx[i];
        if (vx[i] > maxx) maxx = vx[i];
    }
    for (int32_t y = miny; y <= maxy; ++y) {
        if ((unsigned)y >= (unsigned)H) continue;
        int32_t xs[6], nx = 0;
        for (int i = 0; i < 3; ++i) {
            int j = (i + 1) % 3;
            if ((vy[i] <= y && vy[j] > y) || (vy[j] <= y && vy[i] > y))
                xs[nx++] = vx[i] + ((y - vy[i]) * (vx[j] - vx[i])) / (vy[j] - vy[i]);
        }
        if (nx >= 2) {
            int32_t lx = xs[0] < xs[1] ? xs[0] : xs[1];
            int32_t rx = xs[0] > xs[1] ? xs[0] : xs[1];
            if (lx < 0) lx = 0;
            if (rx >= W) rx = W - 1;
            uint32_t *row = fb + (size_t)y * (size_t)stride;
            for (int32_t x = lx; x <= rx; ++x) row[x] = col;
        }
    }
    if (out) { out->x = minx - 2; out->y = miny - 2; out->w = (maxx - minx) + 4; out->h = (maxy - miny) + 4; }
}

void e84_fast_bg_boost_dial(int32_t cx, int32_t cy, int32_t r) {
    if (!g_b) return;
    static const char *const lbl[7] = {"0", ".25", ".50", ".75", "1.0", "1.25", "1.5"};
    double a0 = (135.0 * M_PI) / 180.0, a1 = (405.0 * M_PI) / 180.0;
    h_bg_aa_arc((double)cx, (double)cy, (double)r, a0, a1, 1.3, E84_HEX(0x708090), 255u);
    h_bg_aa_arc((double)cx, (double)cy, (double)r - 2.0, (333.0 * M_PI) / 180.0, a1, 4.5, E84_HEX(0xae1827), 255u);
    h_bg_aa_arc((double)cx, (double)cy, (double)r - 37.0, a0, a1, 0.8, E84_HEX(0x303b48), 255u);
    for (int i = 0; i <= 30; ++i) {
        double a = ((135.0 + 9.0 * (double)i) * M_PI) / 180.0;
        bool maj = (i % 5 == 0);
        double r0 = (double)r - 1.0, r1 = (double)r - (maj ? 11.0 : 6.0);
        h_bg_aa_line(cx + cos(a) * r0, cy + sin(a) * r0, cx + cos(a) * r1, cy + sin(a) * r1,
                     maj ? 1.0 : 0.55, maj ? E84_HEX(0xf5f7fb) : E84_HEX(0x5b6472), 255u);
        if (maj) {
            h_text_center(g_b->bg, W,
                          (int32_t)llround(cx + cos(a) * ((double)r - 25.0)),
                          (int32_t)llround(cy + sin(a) * ((double)r - 25.0)),
                          E84_FONT_11B, lbl[i / 5], E84_HEX(0xf5f7fb));
        }
    }
    h_text_center(g_b->bg, W, cx, cy + 44, E84_FONT_13B, "BAR", E84_HEX(0x9daaba));
}

void e84_fast_render_boost_dial(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                int32_t cx, int32_t cy, int32_t r,
                                const telemetry_snapshot_t *s, uint32_t accent) {
    if (!g_b) return;
    int32_t val = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
    int32_t pk  = s->g_valid ? clamp_i((int32_t)s->g_max_x100, 0, 150) : 0;
    int32_t vld = s->g_valid ? 1 : 0;
    if (g_b->primed && g_bd_val == val && g_bd_pk == pk && g_bd_vld == vld) return;
    g_bd_val = val; g_bd_pk = pk; g_bd_vld = vld;

    if (g_bd_nbox.w > 0 && g_bd_nbox.h > 0)
        h_restore_box(fb, stride, dl, g_bd_nbox.x, g_bd_nbox.y, g_bd_nbox.w, g_bd_nbox.h);
    if (g_bd_pbox.w > 0 && g_bd_pbox.h > 0)
        h_restore_box(fb, stride, dl, g_bd_pbox.x, g_bd_pbox.y, g_bd_pbox.w, g_bd_pbox.h);

    if (vld && pk > 5) {
        double ap = ((135.0 + (double)pk * 1.8) * M_PI) / 180.0;
        double aL = ap - 0.045, aR = ap + 0.045;
        draw_tri_poly(fb, stride,
                      cx + (int32_t)llround(cos(ap) * (r + 2)), cy + (int32_t)llround(sin(ap) * (r + 2)),
                      cx + (int32_t)llround(cos(aL) * (r + 13)), cy + (int32_t)llround(sin(aL) * (r + 13)),
                      cx + (int32_t)llround(cos(aR) * (r + 13)), cy + (int32_t)llround(sin(aR) * (r + 13)),
                      E84_HEX(0xffba27), &g_bd_pbox);
        h_dirty_push(dl, g_bd_pbox.x, g_bd_pbox.y, g_bd_pbox.w, g_bd_pbox.h);
    } else {
        memset(&g_bd_pbox, 0, sizeof(g_bd_pbox));
    }

    double a = ((135.0 + (double)val * 1.8) * M_PI) / 180.0;
    int32_t x0 = cx - (int32_t)llround(cos(a) * 12.0), y0 = cy - (int32_t)llround(sin(a) * 12.0);
    int32_t x1 = cx + (int32_t)llround(cos(a) * (r - 10)), y1 = cy + (int32_t)llround(sin(a) * (r - 10));
    draw_line_int(fb, stride, x0, y0, x1, y1, 5, E84_HEX(0xf5f7fb));
    draw_line_int(fb, stride, x0, y0, x1, y1, 3, accent);
    draw_disc_aa_solid(fb, stride, cx, cy, 6, E84_HEX(0xf5f7fb));
    draw_disc_aa_solid(fb, stride, cx, cy, 4, accent);
    int32_t bx0 = (x0 < x1 ? x0 : x1) - 8, by0 = (y0 < y1 ? y0 : y1) - 8;
    int32_t bx1 = (x0 > x1 ? x0 : x1) + 9, by1 = (y0 > y1 ? y0 : y1) + 9;
    if (cx - 8 < bx0) bx0 = cx - 8;
    if (cy - 8 < by0) by0 = cy - 8;
    if (cx + 9 > bx1) bx1 = cx + 9;
    if (cy + 9 > by1) by1 = cy + 9;
    g_bd_nbox.x = bx0; g_bd_nbox.y = by0; g_bd_nbox.w = bx1 - bx0; g_bd_nbox.h = by1 - by0;
    h_dirty_push(dl, g_bd_nbox.x, g_bd_nbox.y, g_bd_nbox.w, g_bd_nbox.h);
}

static int32_t h_bake_quad_seg(const double px[4], const double py[4], uint32_t off_col, uint32_t off_a) {
    if (!g_b || g_b->seg_n >= E84_MAX_SEGS) return -1;
    double miny = py[0], maxy = py[0];
    for (int i = 1; i < 4; ++i) { if (py[i] < miny) miny = py[i]; if (py[i] > maxy) maxy = py[i]; }
    int32_t y0 = clamp_i((int32_t)floor(miny), 0, H - 1), y1 = clamp_i((int32_t)ceil(maxy), 0, H - 1);
    int32_t s0 = g_b->span_n, bx0 = W, by0 = H, bx1 = -1, by1 = -1;
    for (int32_t y = y0; y <= y1; ++y) {
        double sy = (double)y + 0.5, xs[8]; int nx = 0;
        for (int i = 0; i < 4; ++i) {
            int j = (i + 1) & 3;
            if ((py[i] <= sy && py[j] > sy) || (py[j] <= sy && py[i] > sy))
                xs[nx++] = px[i] + (sy - py[i]) / (py[j] - py[i]) * (px[j] - px[i]);
        }
        if (nx >= 2) {
            double lx = xs[0], rx = xs[0];
            for (int k = 1; k < nx; ++k) { if (xs[k] < lx) lx = xs[k]; if (xs[k] > rx) rx = xs[k]; }
            int32_t ix0 = clamp_i((int32_t)ceil(lx - 0.5), 0, W - 1), ix1 = clamp_i((int32_t)floor(rx - 0.5), 0, W - 1);
            if (ix1 >= ix0 && g_b->span_n < E84_MAX_SPANS) {
                g_b->spans[g_b->span_n].y = (int16_t)y; g_b->spans[g_b->span_n].x0 = (int16_t)ix0; g_b->spans[g_b->span_n].x1 = (int16_t)ix1;
                g_b->span_n++;
                if (ix0 < bx0) bx0 = ix0;
                if (ix1 > bx1) bx1 = ix1;
                if (y < by0) by0 = y;
                if (y > by1) by1 = y;
                if (off_a > 0u) {
                    uint32_t *row = g_b->bg + (size_t)y * W;
                    for (int32_t x = ix0; x <= ix1; ++x) row[x] = h_blend(row[x], off_col, off_a);
                }
            }
        }
    }
    int32_t idx = g_b->seg_n++;
    g_b->segs[idx].s0 = s0; g_b->segs[idx].s1 = g_b->span_n;
    if (bx1 >= bx0 && by1 >= by0) {
        g_b->segs[idx].bx = (int16_t)bx0; g_b->segs[idx].by = (int16_t)by0;
        g_b->segs[idx].bw = (int16_t)(bx1 - bx0 + 1); g_b->segs[idx].bh = (int16_t)(by1 - by0 + 1);
    } else { g_b->segs[idx].bx = 0; g_b->segs[idx].by = 0; g_b->segs[idx].bw = 0; g_b->segs[idx].bh = 0; }
    g_b->seg_col[idx] = 0u;
    return idx;
}

static void h_bake_arc_segs(double cx, double cy, double r_in, double r_out,
                            double a0, double a1, int32_t n, double gap_rad, uint32_t off_col, uint32_t off_a) {
    double sp = (a1 - a0) / (double)n;
    for (int32_t i = 0; i < n; ++i) {
        double t0 = a0 + sp * (double)i + gap_rad * 0.5, t1 = a0 + sp * (double)(i + 1) - gap_rad * 0.5;
        double px[4] = {cx + cos(t0) * r_in, cx + cos(t0) * r_out, cx + cos(t1) * r_out, cx + cos(t1) * r_in};
        double py[4] = {cy + sin(t0) * r_in, cy + sin(t0) * r_out, cy + sin(t1) * r_out, cy + sin(t1) * r_in};
        (void)h_bake_quad_seg(px, py, off_col, off_a);
    }
}

void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                               int32_t first, int32_t count, const uint32_t *cols) {
    if (!g_b || first < 0) return;
    int32_t end = first + count;
    if (end > g_b->seg_n) end = g_b->seg_n;
    int32_t ux0 = W, uy0 = H, ux1 = -1, uy1 = -1;
    for (int32_t idx = first; idx < end; ++idx) {
        uint32_t col = cols[idx - first];
        if (g_b->seg_col[idx] == col) continue;
        g_b->seg_col[idx] = col;
        const e84_seg_t *s = &g_b->segs[idx];
        if (col == 0u) {
            for (int32_t k = s->s0; k < s->s1; ++k) {
                int32_t y = g_b->spans[k].y, x0 = g_b->spans[k].x0, n = g_b->spans[k].x1 - x0 + 1;
                memcpy(fb + (size_t)y * (size_t)stride + x0, g_b->bg + (size_t)y * (size_t)W + x0, (size_t)n * 4u);
            }
        } else {
            for (int32_t k = s->s0; k < s->s1; ++k) {
                int32_t y = g_b->spans[k].y, x0 = g_b->spans[k].x0, x1 = g_b->spans[k].x1;
                uint32_t *row = fb + (size_t)y * (size_t)stride;
                for (int32_t x = x0; x <= x1; ++x) row[x] = col;
            }
        }
        if (s->bw > 0 && s->bh > 0) {
            if (s->bx < ux0) ux0 = s->bx;
            if (s->by < uy0) uy0 = s->by;
            if (s->bx + s->bw > ux1) ux1 = s->bx + s->bw;
            if (s->by + s->bh > uy1) uy1 = s->by + s->bh;
        }
    }
    if (ux1 > ux0 && uy1 > uy0) h_dirty_push(dl, ux0, uy0, ux1 - ux0, uy1 - uy0);
}

static void h_update_seg(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t idx, uint32_t col) {
    e84_fast_update_seg_group(fb, stride, dl, idx, 1, &col);
}

static void h_bake_needle_lut(double a0, double a1) {
    if (!g_b) return;
    for (int i = 0; i <= E84_NEEDLE_STEPS; ++i) {
        double a = a0 + (a1 - a0) * (double)i / (double)E84_NEEDLE_STEPS;
        g_b->ncos[i] = (int16_t)llround(cos(a) * 4096.0);
        g_b->nsin[i] = (int16_t)llround(sin(a) * 4096.0);
    }
    g_b->np_n = 0; g_b->np_step = -1; g_b->np_col = 0u;
    memset(&g_b->np_box, 0, sizeof(g_b->np_box));
}

static bool h_update_needle(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                            int32_t cx, int32_t cy, int32_t r_in, int32_t r_out,
                            int32_t step, uint32_t col, uint32_t tip_col) {
    if (!g_b) return false;
    step = clamp_i(step, 0, E84_NEEDLE_STEPS);
    if (step == g_b->np_step && col == g_b->np_col) return false;
    if (g_b->np_n > 0) {
        if (stride == W) {
            for (int32_t i = 0; i < g_b->np_n; ++i) {
                uint32_t off = g_b->np_off[i];
                fb[off] = g_b->bg[off];
            }
        } else {
            for (int32_t i = 0; i < g_b->np_n; ++i) {
                uint32_t off = g_b->np_off[i];
                int32_t y = (int32_t)(off / (uint32_t)W), x = (int32_t)(off - (uint32_t)y * (uint32_t)W);
                fb[(size_t)y * (size_t)stride + x] = g_b->bg[off];
            }
        }
        h_dirty_push(dl, g_b->np_box.x, g_b->np_box.y, g_b->np_box.w, g_b->np_box.h);
    }
    int32_t c = g_b->ncos[step], s = g_b->nsin[step], px_n = -s, py_n = c;
    int32_t n = 0, bx0 = W, by0 = H, bx1 = -1, by1 = -1;
    for (int32_t r = r_in; r <= r_out; ++r) {
        int32_t rx = cx + ((r * c) >> 12), ry = cy + ((r * s) >> 12);
        int32_t hw = (r < r_in + (r_out - r_in) / 3) ? 3 : ((r < r_out - 14) ? 2 : 1);
        for (int32_t w = -hw; w <= hw; ++w) {
            int32_t x = rx + ((w * px_n) >> 12), y = ry + ((w * py_n) >> 12);
            if (x < 0 || x >= W || y < 0 || y >= H) continue;
            uint32_t pcol = (w == 0 && r > r_in + 6) ? E84_HEX(0xffffff) : ((r >= r_out - 12) ? tip_col : col);
            if (abs(w) == hw && hw >= 2) pcol = h_blend(g_b->bg[(size_t)y * (size_t)W + (size_t)x], col, 140u);
            fb[(size_t)y * (size_t)stride + x] = pcol;
            if (n < E84_MAX_NPX) g_b->np_off[n++] = (uint32_t)y * (uint32_t)W + (uint32_t)x;
            if (x < bx0) bx0 = x;
            if (x > bx1) bx1 = x;
            if (y < by0) by0 = y;
            if (y > by1) by1 = y;
        }
    }
    g_b->np_n = n; g_b->np_step = step; g_b->np_col = col;
    if (bx1 >= bx0 && by1 >= by0) {
        g_b->np_box.x = bx0 - 1; g_b->np_box.y = by0 - 1;
        g_b->np_box.w = (bx1 - bx0) + 3; g_b->np_box.h = (by1 - by0) + 3;
        h_dirty_push(dl, g_b->np_box.x, g_b->np_box.y, g_b->np_box.w, g_b->np_box.h);
    }
    return true;
}

static void h_fmt_gear(const telemetry_snapshot_t *s, char out[4]) {
    int num = clamp_i((int)s->gear_num, 1, 8);
    if (!s->gear_valid) { out[0] = '-'; out[1] = 0; return; }
    switch (s->gear_mode) {
        case GEAR_P: out[0] = 'P'; out[1] = 0; break;
        case GEAR_N: out[0] = 'N'; out[1] = 0; break;
        case GEAR_PN: out[0] = 'P'; out[1] = 'N'; out[2] = 0; break; /* Diagnostic bus cannot split P vs N */
        case GEAR_R: out[0] = 'R'; out[1] = 0; break;
        case GEAR_D:
        case GEAR_S:
        case GEAR_M: out[0] = (char)('0' + num); out[1] = 0; break; /* Pure gear 1..8 (no fake D/S/M) */
        default:     out[0] = '-'; out[1] = 0; break;
    }
}

static int32_t h_gear_key(const telemetry_snapshot_t *s) {
    return ((int32_t)s->gear_valid << 16) | ((int32_t)s->gear_mode << 8) | (int32_t)s->gear_num;
}

static uint32_t h_temp_col(int32_t v, int32_t hot, int32_t warm, uint32_t norm) {
    return (v >= hot) ? E84_HEX(0xff2d20) : ((v >= warm) ? E84_HEX(0xf59e0b) : ((v <= 72) ? E84_HEX(0x38bdf8) : norm));
}

static void h_render_pedals(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w,
                            const telemetry_snapshot_t *s, uint32_t thr_col, uint32_t brk_col, uint32_t lbl_col) {
    char b[16];
    int32_t thr_key = s->thr_valid ? (int32_t)s->thr_pct : -1;
    int32_t brk_key = s->brk_valid ? (s->brk_active ? 1 : 0) : -1;
    if (!g_b) return;
    if (!g_b->primed || g_b->thr != thr_key) {
        h_restore_box(fb, stride, dl, x, y - 9, w + 4, 28);
        h_text_left(fb, stride, x, y, E84_FONT_11B, "THR", lbl_col);
        if (s->thr_valid) snprintf(b, sizeof(b), "%u%%", (unsigned)s->thr_pct);
        else snprintf(b, sizeof(b), "--");
        h_text_right(fb, stride, x + w, y, E84_FONT_13B, b, s->thr_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x64748b));
        h_fill_rr(fb, stride, x, y + 10, w, 6, 3, E84_HEX(0xffffff), 26u, 0u, 0u, 0);
        if (s->thr_valid && s->thr_pct > 0u) {
            int32_t fw = (w * (int32_t)s->thr_pct) / 100;
            h_fill_rr(fb, stride, x, y + 10, fw < 4 ? 4 : fw, 6, 3, thr_col, 255u, 0u, 0u, 0);
        }
    }
    int32_t y2 = y + 28;
    if (!g_b->primed || g_b->brk != brk_key) {
        h_restore_box(fb, stride, dl, x, y2 - 9, w + 4, 28);
        h_text_left(fb, stride, x, y2, E84_FONT_11B, "BRK", (s->brk_valid && s->brk_active) ? E84_HEX(0xff4d4f) : lbl_col);
        h_text_right(fb, stride, x + w, y2, E84_FONT_13B,
                     !s->brk_valid ? "--" : (s->brk_active ? "ACTIVE" : "OFF"),
                     (s->brk_valid && s->brk_active) ? E84_HEX(0xff4d4f) : E84_HEX(0x64748b));
        h_fill_rr(fb, stride, x, y2 + 10, w, 6, 3, (s->brk_valid && s->brk_active) ? brk_col : E84_HEX(0xffffff),
                  (s->brk_valid && s->brk_active) ? 255u : 26u, 0u, 0u, 0);
    }
}

static void h_render_steer(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w,
                           const telemetry_snapshot_t *s, uint32_t accent, uint32_t lbl_col) {
    if (!g_b) return;
    int32_t key = s->steer_valid ? (int32_t)s->steer_deg_x10 : 0x7FFF;
    if (g_b->primed && g_b->steer_x10 == key) return;
    char b[20];
    h_restore_box(fb, stride, dl, x - 6, y - 9, w + 12, 32);
    h_text_left(fb, stride, x, y, E84_FONT_11B, "STEER", lbl_col);
    if (s->steer_valid) {
        snprintf(b, sizeof(b), "%s%d.%d~", s->steer_deg_x10 > 0 ? "+" : (s->steer_deg_x10 < 0 ? "-" : ""),
                 abs(s->steer_deg_x10 / 10), abs(s->steer_deg_x10 % 10));
    } else snprintf(b, sizeof(b), "--");
    h_text_right(fb, stride, x + w, y, E84_FONT_13B, b, s->steer_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x64748b));
    int32_t ty = y + 12;
    h_fill_rect_a(fb, stride, x, ty, w, 3, E84_HEX(0xffffff), 32u);
    h_fill_rect_a(fb, stride, x + w / 2, ty - 3, 2, 9, E84_HEX(0xffffff), 115u);
    if (s->steer_valid) {
        int32_t deg = clamp_i(s->steer_deg_x10 / 10, -360, 360);
        int32_t p = x + w / 2 + (deg * (w / 2 - 5)) / 360;
        for (int32_t dy = -5; dy <= 5; ++dy) {
            int32_t hw = 5 - abs(dy);
            h_fill_rect(fb, stride, p - hw, ty + 1 + dy, hw * 2 + 1, 1, accent);
        }
    }
}

static void h_commit_cache(const telemetry_snapshot_t *s, uint32_t frame_seq, bool do_slow, bool is_gt3) {
    if (!g_b || !s) return;
    g_b->rpm = s->rpm_valid ? (int32_t)s->rpm : -1;
    g_b->speed = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    g_b->gear_key = h_gear_key(s);
    g_b->torque = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    g_b->thr = s->thr_valid ? (int32_t)s->thr_pct : -1;
    g_b->brk = s->brk_valid ? (s->brk_active ? 1 : 0) : -1;
    g_b->steer_x10 = s->steer_valid ? (int32_t)s->steer_deg_x10 : 0x7FFF;
    g_b->g_lat_x100 = (int32_t)s->g_lat_x100;
    g_b->g_lon_x100 = (int32_t)s->g_lon_x100;
    g_b->g_tot_x100 = s->g_valid ? (int32_t)s->g_total_x100 : -1;
    g_b->g_max_x100 = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    g_b->shift_flash = (int32_t)((s->rpm >= 7000u) && ((frame_seq & 2u) == 0u));
    g_b->red_state = (int32_t)(is_gt3 ? (s->rpm >= 7000u) : (s->rpm >= 6500u));
    if (do_slow) {
        g_b->clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        g_b->oil = s->oil.valid     ? (int32_t)s->oil.value_c     : -999;
        g_b->iat = s->iat.valid     ? (int32_t)s->iat.value_c     : -999;
    }
    g_b->primed = true;
}

void f1_host_gfx_init(e84_host_api_t *api, e84_theme_buf_t *buf) {
    g_b = buf;
    memset(api, 0, sizeof(*api));
    api->abi_version = 1u;
    api->struct_size = (uint32_t)sizeof(*api);
    api->buf         = buf;
    api->text_w      = h_text_w;
    api->font_cap_h  = h_cap_h;
    api->text_left   = h_text_left;
    api->text_center = h_text_center;
    api->text_right  = h_text_right;
    api->blend       = h_blend;
    api->lerp_col    = h_lerp;
    api->dirty_push  = h_dirty_push;
    api->fill_rect   = h_fill_rect;
    api->fill_rect_a = h_fill_rect_a;
    api->fill_rr     = h_fill_rr;
    api->restore_box = h_restore_box;
    api->repaint_segs_in_box = h_repaint_segs_in_box;
    api->reset_and_blit_bg = h_reset_and_blit_bg;
    api->reset_buf_state   = h_reset_buf_state;
    api->bg_backdrop = h_bg_backdrop;
    api->bg_glow     = h_bg_glow;
    api->bg_radial_disc = h_bg_radial_disc;
    api->bg_metallic_bezel = h_bg_metallic_bezel;
    api->bg_aa_line  = h_bg_aa_line;
    api->bg_aa_arc   = h_bg_aa_arc;
    api->bg_glow_arc = h_bg_glow_arc;
    api->bg_ticks    = h_bg_ticks;
    api->bg_poly_fill = h_bg_poly_fill;
    api->bg_m_stripes = h_bg_m_stripes;
    api->bg_oem_badge = h_bg_oem_badge;
    api->bg_gplot    = NULL;
    api->bake_quad_seg = h_bake_quad_seg;
    api->bake_arc_segs = h_bake_arc_segs;
    api->update_seg  = h_update_seg;
    api->bake_needle_lut = h_bake_needle_lut;
    api->update_needle = h_update_needle;
    api->fmt_gear    = h_fmt_gear;
    api->gear_key    = h_gear_key;
    api->temp_col    = h_temp_col;
    api->render_gplot = NULL;
    api->render_pedals = h_render_pedals;
    api->render_steer = h_render_steer;
    api->commit_cache = h_commit_cache;
}
