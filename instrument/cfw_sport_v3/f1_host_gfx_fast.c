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
    uint32_t f_rb = (fg >> 8) & 0x00FF00FFu, f_g = (fg >> 16) & 0xFFu;
    uint32_t d_rb = (dst >> 8) & 0x00FF00FFu, d_g = (dst >> 16) & 0xFFu;
    uint32_t o_rb = ((f_rb * a + d_rb * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
    uint32_t o_g  = ((f_g  * a + d_g  * ia + 0x80u) >> 8) & 0xFFu;
    return (o_rb << 8) | (o_g << 16) | 0xFFu;
}

static uint32_t h_lerp(uint32_t c0, uint32_t c1, double t) {
    if (t <= 0.0) return c0;
    if (t >= 1.0) return c1;
    int r0 = (int)(c0 >> 24), g0 = (int)((c0 >> 16) & 0xFFu), b0 = (int)((c0 >> 8) & 0xFFu);
    int r1 = (int)(c1 >> 24), g1 = (int)((c1 >> 16) & 0xFFu), b1 = (int)((c1 >> 8) & 0xFFu);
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
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    for (int32_t py = y0; py < y1; ++py) {
        uint32_t *row = buf + (size_t)py * (size_t)stride;
        for (int32_t px = x0; px < x1; ++px) row[px] = h_blend(row[px], col, a);
    }
}

static void h_fill_rr(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, int32_t r,
                      uint32_t fill_col, uint32_t fill_a, uint32_t stroke_col, uint32_t stroke_a, int32_t lw) {
    if (w <= 0 || h <= 0) return;
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;
    int32_t x0 = clamp_i(x, 0, W), y0 = clamp_i(y, 0, H);
    int32_t x1 = clamp_i(x + w, 0, W), y1 = clamp_i(y + h, 0, H);
    int32_t r2 = r * r, ir = r - lw, ir2 = ir > 0 ? ir * ir : 0;
    for (int32_t py = y0; py < y1; ++py) {
        uint32_t *row = buf + (size_t)py * (size_t)stride;
        int32_t dy = (py < y + r) ? (y + r - py) : ((py >= y + h - r) ? (py - (y + h - r - 1)) : 0);
        for (int32_t px = x0; px < x1; ++px) {
            int32_t dx = (px < x + r) ? (x + r - px) : ((px >= x + w - r) ? (px - (x + w - r - 1)) : 0);
            int32_t d2 = dx * dx + dy * dy;
            if (dx > 0 && dy > 0 && d2 > r2) continue;
            bool is_bdr = (stroke_a > 0u && lw > 0) &&
                          (px < x + lw || px >= x + w - lw || py < y + lw || py >= y + h - lw ||
                           (dx > 0 && dy > 0 && d2 >= ir2));
            if (is_bdr) row[px] = h_blend(row[px], stroke_col, stroke_a);
            else if (fill_a > 0u) row[px] = h_blend(row[px], fill_col, fill_a);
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

static void h_repaint_segs_in_box(uint32_t *fb, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h) {
    int32_t bx0 = x, by0 = y, bx1 = x + w, by1 = y + h;
    if (!g_b) return;
    for (int32_t idx = 0; idx < g_b->seg_n; ++idx) {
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

static void h_reset_buf_state(void) {
    if (!g_b) return;
    g_b->span_n = 0; g_b->seg_n = 0;
    g_b->np_n = 0; g_b->np_step = -1; g_b->np_col = 0u;
    g_b->primed = false;
    g_b->rpm = g_b->speed = g_b->gear_key = g_b->torque = g_b->torque_peak = 0;
    g_b->thr = g_b->brk = g_b->steer_x10 = 0;
    g_b->g_lat_x100 = g_b->g_lon_x100 = g_b->g_tot_x100 = g_b->g_max_x100 = 0;
    g_b->clt = g_b->oil = g_b->iat = 0;
    g_b->shift_flash = g_b->red_state = 0;
    memset(&g_b->np_box, 0, sizeof(g_b->np_box));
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
    uint32_t d_rb = (dst >> 8) & 0x00FF00FFu, d_g = (dst >> 16) & 0xFFu;
    uint32_t o_rb = ((d_rb * ia + 0x00800080u) >> 8) & 0x00FF00FFu;
    uint32_t o_g  = ((d_g  * ia + 0x80u) >> 8) & 0xFFu;
    return (o_rb << 8) | (o_g << 16) | 0xFFu;
}
static void h_bg_backdrop(uint32_t c_top, uint32_t c_bot, bool carbon) {
    if (!g_b) return;
    ensure_vig_lut();
    static uint32_t c_hi = E84_HEX(0x131720);
    static uint32_t c_lo = E84_HEX(0x06080b);
    uint32_t c_hi_sheen = h_blend(c_hi, E84_HEX(0xffffff), 7u);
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
            int ty = y % 10;
            uint32_t cb_hi = h_blend(base, (ty == 0 || ty == 1 || ty == 5 || ty == 6) ? c_hi_sheen : c_hi, 166u);
            uint32_t cb_lo = h_blend(base, c_lo, 166u);
            for (int x = 0; x < W; ++x) {
                int tx = x % 10;
                bool hi = (tx < 5 && ty < 5) || (tx >= 5 && ty >= 5);
                int dx = x - 640;
                int idx = (dx * dx + dy2) >> 9;
                if (idx > 1024) idx = 1024;
                row[x] = blend_black(hi ? cb_hi : cb_lo, g_vig_lut[idx]);
            }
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
    /* Fixed-point scale so d2 * k >> 16 maps [0, r2] -> [0, 512] */
    uint32_t scale = (uint32_t)((512.0 * 65536.0) / (r * r));
    int32_t x0 = clamp_i((int32_t)floor(cx - r), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        int32_t dy = y - icy, dy2 = dy * dy; uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            int32_t dx = x - icx, d2 = dx * dx + dy2;
            if (d2 >= ir2) continue;
            uint32_t idx = (uint32_t)(((uint64_t)(uint32_t)d2 * scale) >> 16);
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
    int32_t x0 = clamp_i((int32_t)floor(cx - r_out - 2.0), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r_out + 2.0), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r_out - 2.0), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r_out + 2.0), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        double dy = (double)y - cy; uint32_t *row = g_b->bg + (size_t)y * W;
        double r_in_l = r_in - 1.5, r_in_l2 = (r_in_l > 0.0) ? r_in_l * r_in_l : 0.0;
        double r_out_l2 = (r_out + 1.5) * (r_out + 1.5), dy2 = dy * dy;
        for (int32_t x = x0; x <= x1; ++x) {
            double dx = (double)x - cx, d2 = dx * dx + dy2;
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
    int32_t ix0 = clamp_i((int32_t)floor((x0 < x1 ? x0 : x1) - half_w - 2.0), 0, W - 1);
    int32_t ix1 = clamp_i((int32_t)ceil((x0 > x1 ? x0 : x1) + half_w + 2.0), 0, W - 1);
    int32_t iy0 = clamp_i((int32_t)floor((y0 < y1 ? y0 : y1) - half_w - 2.0), 0, H - 1);
    int32_t iy1 = clamp_i((int32_t)ceil((y0 > y1 ? y0 : y1) + half_w + 2.0), 0, H - 1);
    double vx = x1 - x0, vy = y1 - y0, len2 = vx * vx + vy * vy;
    if (len2 < 1e-6) return;
    for (int32_t y = iy0; y <= iy1; ++y) {
        uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = ix0; x <= ix1; ++x) {
            double t = (((double)x - x0) * vx + ((double)y - y0) * vy) / len2;
            if (t < 0.0) t = 0.0;
            if (t > 1.0) t = 1.0;
            double px = x0 + vx * t, py = y0 + vy * t;
            double cov = (half_w + 0.6) - sqrt(((double)x - px) * ((double)x - px) + ((double)y - py) * ((double)y - py));
            if (cov <= 0.0) continue;
            if (cov > 1.0) cov = 1.0;
            row[x] = h_blend(row[x], col, (uint32_t)(cov * (double)alpha));
        }
    }
}

static void h_bg_aa_arc(double cx, double cy, double r, double a0, double a1, double lw, uint32_t col, uint32_t alpha) {
    if (!g_b) return;
    double r_in = r - lw * 0.5, r_out = r + lw * 0.5, span = a1 - a0;
    int32_t x0 = clamp_i((int32_t)floor(cx - r_out - 2), 0, W - 1), x1 = clamp_i((int32_t)ceil(cx + r_out + 2), 0, W - 1);
    int32_t y0 = clamp_i((int32_t)floor(cy - r_out - 2), 0, H - 1), y1 = clamp_i((int32_t)ceil(cy + r_out + 2), 0, H - 1);
    for (int32_t y = y0; y <= y1; ++y) {
        double dy = (double)y - cy; uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = x0; x <= x1; ++x) {
            double dx = (double)x - cx, d = sqrt(dx * dx + dy * dy);
            if (d < r_in - 1.0 || d > r_out + 1.0) continue;
            double rel = fmod(atan2(dy, dx) - a0, M_PI * 2.0);
            if (rel < 0.0) rel += M_PI * 2.0;
            if (rel > span) continue;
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

static void h_bg_gplot(int32_t cx, int32_t cy, int32_t r, uint32_t ring_col, uint32_t ring_a) {
    if (!g_b) return;
    for (int32_t y = cy - r - 1; y <= cy + r + 1; ++y) {
        if (y < 0 || y >= H) continue;
        double dy = (double)(y - cy); uint32_t *row = g_b->bg + (size_t)y * W;
        for (int32_t x = cx - r - 1; x <= cx + r + 1; ++x) {
            if (x < 0 || x >= W) continue;
            double dx = (double)(x - cx), d = sqrt(dx * dx + dy * dy);
            if (d > (double)r) continue;
            double f = d / (double)r;
            row[x] = (f < 0.2) ? h_blend(row[x], E84_HEX(0xffffff), 12u) : h_blend(row[x], E84_NAT(0, 0, 0), (uint32_t)(f * 115.0));
        }
    }
    h_bg_aa_arc((double)cx, (double)cy, (double)r, 0.0, M_PI * 2.0, 1.3, ring_col, ring_a);
    h_bg_aa_arc((double)cx, (double)cy, (double)r * 0.55, 0.0, M_PI * 2.0, 1.0, E84_HEX(0xffffff), 32u);
    h_fill_rect_a(g_b->bg, W, cx - r + 4, cy, r * 2 - 8, 1, E84_HEX(0xffffff), 34u);
    h_fill_rect_a(g_b->bg, W, cx, cy - r + 4, 1, r * 2 - 8, E84_HEX(0xffffff), 34u);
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

static void h_update_seg(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t idx, uint32_t col) {
    if (!g_b || idx < 0 || idx >= g_b->seg_n || g_b->seg_col[idx] == col) return;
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
    h_dirty_push(dl, s->bx, s->by, s->bw, s->bh);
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
        for (int32_t i = 0; i < g_b->np_n; ++i) {
            uint32_t off = g_b->np_off[i];
            int32_t y = (int32_t)(off / (uint32_t)W), x = (int32_t)(off - (uint32_t)y * (uint32_t)W);
            fb[(size_t)y * (size_t)stride + x] = g_b->bg[off];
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
            if (abs(w) == hw && hw >= 2) pcol = h_blend(fb[(size_t)y * (size_t)stride + x], col, 140u);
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
    if (!s->gear_valid) { out[0] = '-'; out[1] = '-'; out[2] = 0; return; }
    switch (s->gear_mode) {
        case GEAR_P: out[0] = 'P'; out[1] = 0; break;
        case GEAR_R: out[0] = 'R'; out[1] = 0; break;
        case GEAR_N: out[0] = 'N'; out[1] = 0; break;
        case GEAR_D: out[0] = 'D'; out[1] = (char)('0' + num); out[2] = 0; break;
        case GEAR_S: out[0] = 'S'; out[1] = (char)('0' + num); out[2] = 0; break;
        case GEAR_M: out[0] = 'M'; out[1] = (char)('0' + num); out[2] = 0; break;
        default:     out[0] = '-'; out[1] = 0; break;
    }
}

static int32_t h_gear_key(const telemetry_snapshot_t *s) {
    return ((int32_t)s->gear_valid << 16) | ((int32_t)s->gear_mode << 8) | (int32_t)s->gear_num;
}

static uint32_t h_temp_col(int32_t v, int32_t hot, int32_t warm, uint32_t norm) {
    return (v >= hot) ? E84_HEX(0xff2d20) : ((v >= warm) ? E84_HEX(0xf59e0b) : ((v <= 72) ? E84_HEX(0x38bdf8) : norm));
}

static void h_render_gplot(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t cx, int32_t cy, int32_t r,
                           const telemetry_snapshot_t *s, uint32_t accent) {
    if (!g_b) return;
    if (g_b->primed && g_b->g_lat_x100 == s->g_lat_x100 && g_b->g_lon_x100 == s->g_lon_x100) return;
    h_restore_box(fb, stride, dl, cx - r + 2, cy - r + 2, (r - 2) * 2 + 1, (r - 2) * 2 + 1);
    if (!s->g_valid) {
        h_text_center(fb, stride, cx, cy, E84_FONT_13B, "--", E84_HEX(0x64748b));
        return;
    }
    int32_t mr = r - 7;
    int32_t px = cx + clamp_i((s->g_lat_x100 * mr) / 150, -mr, mr);
    int32_t py = cy - clamp_i((s->g_lon_x100 * mr) / 150, -mr, mr);
    int32_t dx = px - cx, dy = py - cy, steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    if (steps > 0) {
        for (int32_t i = 0; i <= steps; ++i) {
            int32_t lx = cx + (dx * i) / steps, ly = cy + (dy * i) / steps;
            if (lx >= 1 && lx < W - 1 && ly >= 1 && ly < H - 1) {
                uint32_t *r0 = fb + (size_t)ly * (size_t)stride;
                r0[lx] = h_blend(r0[lx], accent, 165u); r0[lx + 1] = h_blend(r0[lx + 1], accent, 95u);
            }
        }
    }
    uint32_t dcol = (s->g_total_x100 >= 110u) ? E84_HEX(0xff2d20) : accent;
    for (int32_t oy = -8; oy <= 8; ++oy) {
        int32_t y = py + oy; if (y < 0 || y >= H) continue;
        uint32_t *row = fb + (size_t)y * (size_t)stride;
        for (int32_t ox = -8; ox <= 8; ++ox) {
            int32_t x = px + ox; if (x < 0 || x >= W) continue;
            int32_t d2 = ox * ox + oy * oy;
            if (d2 <= 12) row[x] = dcol;
            else if (d2 <= 25) row[x] = E84_HEX(0xffffff);
            else if (d2 <= 64) row[x] = h_blend(row[x], dcol, (uint32_t)((64 - d2) * 2));
        }
    }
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
        int32_t deg = clamp_i(s->steer_deg_x10 / 10, -180, 180);
        int32_t p = x + w / 2 + (deg * (w / 2 - 5)) / 180;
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
    g_b->g_tot_x100 = (int32_t)s->g_total_x100;
    g_b->g_max_x100 = (int32_t)s->g_max_x100;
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
    api->bg_gplot    = h_bg_gplot;
    api->bake_quad_seg = h_bake_quad_seg;
    api->bake_arc_segs = h_bake_arc_segs;
    api->update_seg  = h_update_seg;
    api->bake_needle_lut = h_bake_needle_lut;
    api->update_needle = h_update_needle;
    api->fmt_gear    = h_fmt_gear;
    api->gear_key    = h_gear_key;
    api->temp_col    = h_temp_col;
    api->render_gplot = h_render_gplot;
    api->render_pedals = h_render_pedals;
    api->render_steer = h_render_steer;
    api->commit_cache = h_commit_cache;
}
