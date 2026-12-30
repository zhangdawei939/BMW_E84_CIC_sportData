#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern int32_t e84_fast_get_baro_mbar(void);

/*
 * #10 Nissan GT-R R35 MFD v2 — Pure 2D Flat Modular Telemetry Layout
 * Zero 3D bezels, zero glow, zero boost_trace, zero MAP text.
 * Strict 11-signal whitelist:
 *   RPM 0-7000 (redline 6.5-7), Torque 0-350 (or ctx->torque_max_nm),
 *   Boost 0.00-1.50 BAR (red 1.10-1.50) + outer amber PEAK triangle,
 *   BARO top-right, enlarged red-bordered GEAR box (1..8/R/PN),
 *   WATER (>=105), OIL (>=115), INTAKE (>=55), THR %, BRK ON/OFF, STEER ±360 deg.
 */
#define C_BG        E84_HEX(0x080a0d)
#define C_CARD      E84_HEX(0x11141a)
#define C_BORDER    E84_HEX(0x262b34)
#define C_LINE      E84_HEX(0x333c48)
#define C_CROSS     E84_HEX(0x3a414e)
#define C_RED       E84_HEX(0xe60012)
#define C_WARN_BG   E84_HEX(0xbe1022)
#define C_AMBER     E84_HEX(0xf5a623)
#define C_AMBER_FG  E84_HEX(0x161207)
#define C_WHITE     E84_HEX(0xf5f7fa)
#define C_RPM_VAL   E84_HEX(0xd9dfe7)
#define C_SPD_VAL   E84_HEX(0xe2e7ee)
#define C_TICK_LBL  E84_HEX(0xd3d9e1)
#define C_GRAY      E84_HEX(0x9fa9b7)
#define C_DIM       E84_HEX(0x788493)
#define C_SLOT      E84_HEX(0x242933)
#define C_RING_OUT  E84_HEX(0x515d6c)
#define C_RING      E84_HEX(0x8d98a8)
#define C_RING_IN   E84_HEX(0x2d3541)
#define C_INNER_RNG E84_HEX(0x596474)
#define C_TABBG     E84_HEX(0x181c24)
#define C_L3_FILL_HEX 0x5b6472u
#define C_L3_FILL   E84_HEX(C_L3_FILL_HEX)

/* Boost dial: 270-deg sweep (135..405 deg, 180 steps -> 1.5 deg/step)
 * Small dials: 220-deg sweep (160..380 deg, 176 steps -> 1.25 deg/step) */
#define T10_STEPS_BIG 180
#define T10_STEPS_SM  176
static int16_t g_cos_big[T10_STEPS_BIG + 1];
static int16_t g_sin_big[T10_STEPS_BIG + 1];
static int16_t g_cos_sm[T10_STEPS_SM + 1];
static int16_t g_sin_sm[T10_STEPS_SM + 1];

/* Dial geometries */
#define RPM_CX    530
#define RPM_CY    196
#define RPM_R     92

#define TRQ_CX    730
#define TRQ_CY    196
#define TRQ_R     92

#define BST_CX    1052
#define BST_CY    274
#define BST_R     146

typedef struct {
    e84_rect_t box;
    int32_t    step;
} t10_needle_t;

static t10_needle_t g_n_rpm, g_n_trq, g_n_bst;
static e84_rect_t   g_pk_box;
static int32_t      g_t10_baro = -1;
static int32_t      g_t10_thr  = -1;
static int32_t      g_t10_brk  = -1;
static int32_t      g_t10_str  = 0x7FFF;

static inline int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static e84_rect_t union_rect(e84_rect_t a, e84_rect_t b) {
    if (a.w <= 0 || a.h <= 0) return b;
    if (b.w <= 0 || b.h <= 0) return a;
    int32_t x0 = a.x < b.x ? a.x : b.x;
    int32_t y0 = a.y < b.y ? a.y : b.y;
    int32_t x1 = (a.x + a.w) > (b.x + b.w) ? (a.x + a.w) : (b.x + b.w);
    int32_t y1 = (a.y + a.h) > (b.y + b.h) ? (a.y + a.h) : (b.y + b.h);
    e84_rect_t r = {x0, y0, x1 - x0, y1 - y0};
    return r;
}

static void draw_line_flat(uint32_t *fb, int32_t stride, int32_t x0, int32_t y0,
                           int32_t x1, int32_t y1, int32_t sz, uint32_t col) {
    int32_t dx = abs(x1 - x0), sx = (x0 < x1) ? 1 : -1;
    int32_t dy = -abs(y1 - y0), sy = (y0 < y1) ? 1 : -1;
    int32_t err = dx + dy, half = sz / 2;
    for (;;) {
        int32_t py0 = y0 - half, py1 = py0 + sz;
        int32_t px0 = x0 - half, px1 = px0 + sz;
        if (py0 < 0) py0 = 0;
        if (py1 > E84_GFX_H) py1 = E84_GFX_H;
        if (px0 < 0) px0 = 0;
        if (px1 > E84_GFX_W) px1 = E84_GFX_W;
        for (int32_t py = py0; py < py1; ++py) {
            uint32_t *row = fb + (size_t)py * (size_t)stride;
            for (int32_t px = px0; px < px1; ++px) row[px] = col;
        }
        if (x0 == x1 && y0 == y1) break;
        int32_t e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static void draw_disc_flat(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy, int32_t r, uint32_t col) {
    int32_t r2 = r * r;
    for (int32_t dy = -r; dy <= r; ++dy) {
        int32_t py = cy + dy;
        if ((unsigned)py >= (unsigned)E84_GFX_H) continue;
        uint32_t *row = fb + (size_t)py * (size_t)stride;
        int32_t dy2 = dy * dy;
        for (int32_t dx = -r; dx <= r; ++dx) {
            if (dx * dx + dy2 <= r2) {
                int32_t px = cx + dx;
                if ((unsigned)px < (unsigned)E84_GFX_W) row[px] = col;
            }
        }
    }
}

/* Flat white-bordered Nissan-red needle + bounding rect calculation */
static e84_rect_t draw_flat_needle(uint32_t *fb, int32_t stride,
                                   const int16_t *cos_lut, const int16_t *sin_lut, int32_t max_steps,
                                   int32_t cx, int32_t cy,
                                   int32_t r_tail, int32_t r_tip, int32_t step, int32_t sz_out, int32_t sz_in) {
    step = clamp_i(step, 0, max_steps);
    int32_t c = cos_lut[step], s = sin_lut[step];
    int32_t x0 = cx - ((r_tail * c) >> 12), y0 = cy - ((r_tail * s) >> 12);
    int32_t x1 = cx + ((r_tip  * c) >> 12), y1 = cy + ((r_tip  * s) >> 12);
    draw_line_flat(fb, stride, x0, y0, x1, y1, sz_out, C_WHITE);
    draw_line_flat(fb, stride, x0, y0, x1, y1, sz_in,  C_RED);
    int32_t hub = (sz_out >= 5) ? 6 : 5;
    draw_disc_flat(fb, stride, cx, cy, hub, C_WHITE);
    draw_disc_flat(fb, stride, cx, cy, hub - 2, C_RED);

    int32_t bx0 = (x0 < x1 ? x0 : x1) - hub - 1;
    int32_t by0 = (y0 < y1 ? y0 : y1) - hub - 1;
    int32_t bx1 = (x0 > x1 ? x0 : x1) + hub + 2;
    int32_t by1 = (y0 > y1 ? y0 : y1) + hub + 2;
    if (cx - hub - 1 < bx0) bx0 = cx - hub - 1;
    if (cy - hub - 1 < by0) by0 = cy - hub - 1;
    if (cx + hub + 2 > bx1) bx1 = cx + hub + 2;
    if (cy + hub + 2 > by1) by1 = cy + hub + 2;
    e84_rect_t r = {bx0, by0, bx1 - bx0, by1 - by0};
    return r;
}

static void draw_peak_triangle(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy,
                               int32_t r_in, int32_t r_out, int32_t step, uint32_t col, e84_rect_t *out_box) {
    step = clamp_i(step, 0, T10_STEPS_BIG);
    int32_t c = g_cos_big[step], s = g_sin_big[step];
    int32_t px_n = -s, py_n = c;
    int32_t tip_x = cx + ((r_in  * c) >> 12), tip_y = cy + ((r_in  * s) >> 12);
    int32_t b_cx  = cx + ((r_out * c) >> 12), b_cy  = cy + ((r_out * s) >> 12);
    int32_t hw = 7;
    int32_t vx[3] = {tip_x, b_cx + ((hw * px_n) >> 12), b_cx - ((hw * px_n) >> 12)};
    int32_t vy[3] = {tip_y, b_cy + ((hw * py_n) >> 12), b_cy - ((hw * py_n) >> 12)};
    int32_t miny = vy[0], maxy = vy[0], minx = vx[0], maxx = vx[0];
    for (int i = 1; i < 3; ++i) {
        if (vy[i] < miny) miny = vy[i];
        if (vy[i] > maxy) maxy = vy[i];
        if (vx[i] < minx) minx = vx[i];
        if (vx[i] > maxx) maxx = vx[i];
    }
    for (int32_t y = miny; y <= maxy; ++y) {
        if ((unsigned)y >= (unsigned)E84_GFX_H) continue;
        int32_t xs[6], nx = 0;
        for (int i = 0; i < 3; ++i) {
            int j = (i + 1) % 3;
            int32_t y1 = vy[i], y2 = vy[j];
            if ((y1 <= y && y2 > y) || (y2 <= y && y1 > y)) {
                xs[nx++] = vx[i] + ((y - y1) * (vx[j] - vx[i])) / (y2 - y1);
            }
        }
        if (nx >= 2) {
            int32_t lx = xs[0], rx = xs[0];
            for (int k = 1; k < nx; ++k) { if (xs[k] < lx) lx = xs[k]; if (xs[k] > rx) rx = xs[k]; }
            if (lx < 0) lx = 0;
            if (rx >= E84_GFX_W) rx = E84_GFX_W - 1;
            uint32_t *row = fb + (size_t)y * (size_t)stride;
            for (int32_t x = lx; x <= rx; ++x) row[x] = col;
        }
    }
    if (out_box) {
        out_box->x = minx - 2; out_box->y = miny - 2;
        out_box->w = (maxx - minx) + 4; out_box->h = (maxy - miny) + 4;
    }
}

static void bake_flat_card(const e84_host_api_t *api, int32_t x, int32_t y, int32_t w, int32_t h) {
    api->fill_rr(api->buf->bg, E84_GFX_W, x, y, w, h, 6, C_CARD, 255u, C_BORDER, 255u, 1);
    /* Subtle 4-corner '+' crosshair ticks inside border */
    const int32_t ox[2] = {x + 6, x + w - 7};
    const int32_t oy[2] = {y + 6, y + h - 7};
    for (int iy = 0; iy < 2; ++iy) {
        for (int ix = 0; ix < 2; ++ix) {
            api->fill_rect(api->buf->bg, E84_GFX_W, ox[ix] - 3, oy[iy], 7, 1, C_CROSS);
            api->fill_rect(api->buf->bg, E84_GFX_W, ox[ix], oy[iy] - 3, 1, 7, C_CROSS);
        }
    }
}

static void bake_bar_ticks(const e84_host_api_t *api, int32_t x, int32_t y, int32_t w, int32_t count) {
    for (int i = 0; i <= count; ++i) {
        int32_t tx = x + (i * (w - 1)) / count;
        api->fill_rect(api->buf->bg, E84_GFX_W, tx, y, 1, 4, C_LINE);
    }
}

static void bake_flat_dial(const e84_host_api_t *api, int32_t cx, int32_t cy, int32_t r,
                           double a0_deg, double sweep_deg,
                           int32_t major, int32_t sub, double red_start_frac,
                           const char *const *labels, int32_t lbl_inset, e84_font_id_t lbl_fid) {
    bool big = (r >= 120);
    double a0 = (a0_deg * M_PI) / 180.0;
    double a1 = ((a0_deg + sweep_deg) * M_PI) / 180.0;
    double span = a1 - a0;
    api->bg_aa_arc((double)cx, (double)cy, (double)r, 0.0, M_PI * 2.0, 1.2, C_RING_OUT, 255u);
    api->bg_aa_arc((double)cx, (double)cy, (double)r, a0, a1, 1.4, C_RING, 255u);
    api->bg_aa_arc((double)cx, (double)cy, (double)r - 4.0, a0, a1, 1.0, C_RING_IN, 255u);
    if (red_start_frac >= 0.0 && red_start_frac < 1.0) {
        double ra0 = a0 + red_start_frac * span;
        double arc_w = big ? 7.0 : 5.0;
        api->bg_aa_arc((double)cx, (double)cy, (double)r - (arc_w * 0.5 + 1.0), ra0, a1, arc_w, C_RED, 255u);
    }
    int32_t total = major * sub;
    for (int32_t i = 0; i <= total; ++i) {
        double frac = (double)i / (double)total;
        double ang = a0 + frac * span;
        bool maj = (i % sub == 0);
        double tlen = maj ? (big ? 14.0 : 9.0) : (big ? 7.0 : 4.0);
        double r_out = (double)r - 2.0;
        api->bg_aa_line(cx + cos(ang) * r_out, cy + sin(ang) * r_out,
                        cx + cos(ang) * (r_out - tlen), cy + sin(ang) * (r_out - tlen),
                        maj ? (big ? 1.5 : 1.1) : 0.65,
                        maj ? C_WHITE : C_DIM, 255u);
        if (maj && labels) {
            int32_t idx = i / sub;
            double lr = (double)r - (double)lbl_inset;
            api->text_center(api->buf->bg, E84_GFX_W,
                             (int32_t)llround(cx + cos(ang) * lr),
                             (int32_t)llround(cy + sin(ang) * lr),
                             lbl_fid, labels[idx], C_TICK_LBL);
        }
    }
}

static void t10_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const char *const rpm_lbl[8] = {"0", "1", "2", "3", "4", "5", "6", "7"};
    static const char *const trq_lbl[8] = {"0", "50", "100", "150", "200", "250", "300", "350"};
    static const char *const bst_lbl[7] = {"0.00", "0.25", "0.50", "0.75", "1.00", "1.25", "1.50"};
    (void)st; (void)slot_idx; (void)slot_total;

    api->reset_buf_state();
    memset(&g_n_rpm, 0, sizeof(g_n_rpm)); g_n_rpm.step = -1;
    memset(&g_n_trq, 0, sizeof(g_n_trq)); g_n_trq.step = -1;
    memset(&g_n_bst, 0, sizeof(g_n_bst)); g_n_bst.step = -1;
    memset(&g_pk_box, 0, sizeof(g_pk_box));
    g_t10_baro = -1; g_t10_thr = -1; g_t10_brk = -1; g_t10_str = 0x7FFF;

    /* Pre-bake 270-deg trig LUT for Boost and 220-deg LUT for RPM/Torque */
    for (int i = 0; i <= T10_STEPS_BIG; ++i) {
        double a = ((135.0 + (double)i * 1.5) * M_PI) / 180.0;
        g_cos_big[i] = (int16_t)llround(cos(a) * 4096.0);
        g_sin_big[i] = (int16_t)llround(sin(a) * 4096.0);
    }
    for (int i = 0; i <= T10_STEPS_SM; ++i) {
        double a = ((160.0 + (double)i * 1.25) * M_PI) / 180.0;
        g_cos_sm[i] = (int16_t)llround(cos(a) * 4096.0);
        g_sin_sm[i] = (int16_t)llround(sin(a) * 4096.0);
    }

    /* 1. Pure matte dark flat backdrop + top header bar (unchanged y=0..63) */
    api->fill_rect(api->buf->bg, E84_GFX_W, 0, 0, E84_GFX_W, E84_GFX_H, C_BG);
    api->text_left(api->buf->bg, E84_GFX_W, 28, 33, E84_FONT_16B, "CUSTOM VIEW 1", C_WHITE);
    api->text_left(api->buf->bg, E84_GFX_W, 180, 33, E84_FONT_16B, "//", C_RED);
    api->text_left(api->buf->bg, E84_GFX_W, 206, 33, E84_FONT_16B, "E84 N20", C_WHITE);
    api->text_left(api->buf->bg, E84_GFX_W, 1076, 33, E84_FONT_13B, "BARO", C_GRAY);

    /* Center flat tabs: 1 (solid red) 2 3 4 */
    for (int t = 0; t < 4; ++t) {
        int32_t tx = 562 + t * 40;
        char tb[4];
        snprintf(tb, sizeof(tb), "%d", t + 1);
        api->fill_rr(api->buf->bg, E84_GFX_W, tx, 20, 30, 26, 4,
                     (t == 0) ? C_RED : C_TABBG, 255u,
                     (t == 0) ? C_RED : C_BORDER, 255u, 1);
        api->text_center(api->buf->bg, E84_GFX_W, tx + 15, 33, E84_FONT_13B, tb,
                         (t == 0) ? C_WHITE : C_GRAY);
    }
    api->fill_rect(api->buf->bg, E84_GFX_W, 24, 54, 1232, 1, C_BORDER);

    /* 2. Left Column: TEMPERATURES (top) + DRIVER INPUT (bottom), readouts right of x=333 divider */
    bake_flat_card(api, 24, 64, 388, 194);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 84, E84_FONT_16B, "TEMPERATURES", C_GRAY);
    api->fill_rect(api->buf->bg, E84_GFX_W, 333, 103, 1, 142, C_LINE);
    static const char *const t_lo[3] = {"0", "50", "0"};
    static const char *const t_hi[3] = {"120~C", "150~C", "70~C"};
    for (int i = 0; i < 3; ++i) {
        int32_t cy = 126 + i * 48;
        api->fill_rect(api->buf->bg, E84_GFX_W, 40, cy - 9, 280, 10, C_SLOT);
        api->text_left(api->buf->bg, E84_GFX_W, 40, cy + 12, E84_FONT_11B, t_lo[i], C_DIM);
        api->text_right(api->buf->bg, E84_GFX_W, 320, cy + 12, E84_FONT_11B, t_hi[i], C_DIM);
    }

    bake_flat_card(api, 24, 270, 388, 196);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 290, E84_FONT_16B, "DRIVER INPUT", C_GRAY);
    api->fill_rect(api->buf->bg, E84_GFX_W, 333, 309, 1, 142, C_LINE);
    api->fill_rect(api->buf->bg, E84_GFX_W, 40, 327, 280, 10, C_SLOT);
    bake_bar_ticks(api, 40, 340, 280, 10);

    api->fill_rect(api->buf->bg, E84_GFX_W, 40, 375, 280, 10, C_SLOT);

    api->fill_rect(api->buf->bg, E84_GFX_W, 40, 423, 280, 10, C_SLOT);
    bake_bar_ticks(api, 40, 436, 280, 8);
    api->fill_rect(api->buf->bg, E84_GFX_W, 179, 420, 2, 16, C_GRAY);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 449, E84_FONT_11B, "-360~", C_DIM);
    api->text_right(api->buf->bg, E84_GFX_W, 320, 449, E84_FONT_11B, "+360~", C_DIM);

    /* 3. Middle Column: ENGINE // TORQUE dual 220-deg flat dials aligned with Speed & GEAR */
    bake_flat_card(api, 426, 64, 408, 238);
    api->text_center(api->buf->bg, E84_GFX_W, 530, 85, E84_FONT_13B, "ENGINE", C_GRAY);
    api->text_center(api->buf->bg, E84_GFX_W, 630, 85, E84_FONT_16B, "//", C_RED);
    api->text_center(api->buf->bg, E84_GFX_W, 730, 85, E84_FONT_13B, "TORQUE", C_WHITE);

    /* RPM 0..7 (redline 6.5..7 = 6.5/7.0), 220-deg sweep */
    bake_flat_dial(api, RPM_CX, RPM_CY, RPM_R, 160.0, 220.0, 7, 4, 6.5 / 7.0, rpm_lbl, 24, E84_FONT_11B);
    api->text_center(api->buf->bg, E84_GFX_W, RPM_CX, 267, E84_FONT_11B, "r/min", C_GRAY);

    /* Torque 0..350 Nm, 220-deg sweep */
    bake_flat_dial(api, TRQ_CX, TRQ_CY, TRQ_R, 160.0, 220.0, 7, 4, -1.0, trq_lbl, 24, E84_FONT_11B);
    api->text_center(api->buf->bg, E84_GFX_W, TRQ_CX, 268, E84_FONT_13B, "Nm", C_GRAY);

    /* Mid-Bottom card: SPEED left (x=530 axis), large red-bordered GEAR box right (x=730 axis) */
    bake_flat_card(api, 426, 314, 408, 152);
    api->text_center(api->buf->bg, E84_GFX_W, 530, 423, E84_FONT_13B, "KM/H", C_GRAY);
    api->fill_rr(api->buf->bg, E84_GFX_W, 656, 330, 148, 120, 9, C_CARD, 255u, C_RED, 255u, 3);
    api->text_center(api->buf->bg, E84_GFX_W, 730, 350, E84_FONT_13B, "GEAR", C_GRAY);

    /* 4. Right Column: Full-Height Flat BOOST PRESSURE Dial (270-deg, 0.00 - 1.50 BAR) */
    bake_flat_card(api, 848, 64, 408, 402);
    api->text_left(api->buf->bg, E84_GFX_W, 864, 84, E84_FONT_16B, "BOOST PRESSURE", C_WHITE);
    api->text_right(api->buf->bg, E84_GFX_W, 1161, 84, E84_FONT_13B, "PEAK", C_GRAY);
    bake_flat_dial(api, BST_CX, BST_CY, BST_R, 135.0, 270.0, 6, 5, 1.10 / 1.50, bst_lbl, 35, E84_FONT_13B);
    /* Decorative open-bottom inner ring */
    api->bg_aa_arc((double)BST_CX, (double)BST_CY, 72.0, (132.0 * M_PI) / 180.0, (408.0 * M_PI) / 180.0, 1.0, C_INNER_RNG, 255u);
    for (int i = 0; i <= 24; ++i) {
        double a = ((135.0 + (double)i * (270.0 / 24.0)) * M_PI) / 180.0;
        api->bg_aa_line(BST_CX + cos(a) * 71.0, BST_CY + sin(a) * 71.0,
                        BST_CX + cos(a) * 65.0, BST_CY + sin(a) * 65.0, 0.7, C_LINE, 255u);
    }
    api->text_center(api->buf->bg, E84_GFX_W, BST_CX, 393, E84_FONT_13B, "BAR", C_GRAY);

    api->reset_and_blit_bg(canvas, stride);
}

static void draw_readout_r(const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                           int32_t y, const char *name, const char *value,
                           int32_t level, bool valid, uint32_t val_override_col) {
    /* 340..411 stays visible outside bracket; gap at left edge is intentional */
    if (level > 0) {
        api->fill_rr(fb, stride, 345, y - 19, 57, 39, 4,
                     (level == 1) ? C_AMBER : C_WARN_BG, 255u, 0u, 0u, 0);
    }
    uint32_t fg = (level == 1) ? C_AMBER_FG : C_WHITE;
    uint32_t name_col = (level > 0) ? fg : C_GRAY;
    uint32_t val_col = (level > 0) ? fg : (!valid ? C_DIM : (val_override_col ? val_override_col : C_WHITE));
    api->text_center(fb, stride, 374, y - 8, E84_FONT_11B, name, name_col);
    api->text_center(fb, stride, 374, y + 8, E84_FONT_13B, value, val_col);
}

/* kind: 0=cold, 1=normal, 2=warn, 3=hot; bands[i] = {lo, hi, kind}
 * Returns alert level: 0=normal/cold/invalid, 1=warn, 2=hot. */
static int32_t draw_temp_band_bar(const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                                  int32_t x, int32_t y, int32_t w, int32_t h,
                                  int32_t vmin, int32_t vmax, int32_t val, bool valid,
                                  const int32_t bands[][3], int nbands) {
    static const uint32_t tint_rgb[4] = {0x1b1f27u, 0x292f39u, 0x3a2d19u, 0x391a20u};
    static const uint32_t fill_rgb[4] = {C_L3_FILL_HEX, C_L3_FILL_HEX, 0xf5a623u, 0xe60012u};
    const int32_t span = vmax - vmin;
    #define PX(v) (x + (((w) * (clamp_i((v), vmin, vmax) - vmin) + span / 2) / span))
    api->fill_rect(fb, stride, x, y, w, h, C_SLOT);
    for (int i = 0; i < nbands; ++i) {
        int32_t x0 = PX(bands[i][0]), x1 = PX(bands[i][1]);
        api->fill_rect(fb, stride, x0, y, x1 - x0, h, E84_HEX(tint_rgb[bands[i][2]]));
    }
    int32_t kind_now = bands[0][2];
    if (valid) {
        if (val < bands[0][0]) {
            kind_now = bands[0][2];
        } else {
            kind_now = bands[nbands - 1][2];
            for (int i = 0; i < nbands; ++i) {
                if (val >= bands[i][0] && val < bands[i][1]) { kind_now = bands[i][2]; break; }
            }
        }
        for (int i = 0; i < nbands && val > bands[i][0]; ++i) {
            int32_t hi = val < bands[i][1] ? val : bands[i][1];
            int32_t sx0 = PX(bands[i][0]), sx1 = PX(hi);
            if (sx1 > sx0)
                api->fill_rect(fb, stride, sx0, y, sx1 - sx0, h, E84_HEX(fill_rgb[bands[i][2]]));
        }
        if (PX(val) - x < 4)
            api->fill_rect(fb, stride, x, y, 4, h, E84_HEX(fill_rgb[kind_now]));
    }
    for (int i = 1; i < nbands; ++i) {
        int32_t nx = PX(bands[i][0]);
        if (bands[i][2] == 3) api->fill_rect_a(fb, stride, nx, y - 3, 1, h + 6, C_RED, 191u);
        else                  api->fill_rect(fb, stride, nx, y - 3, 1, h + 6, C_LINE);
    }
    #undef PX
    if (!valid) return 0;
    return (kind_now == 3) ? 2 : ((kind_now == 2) ? 1 : 0);
}

static void render_temp_flat(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                             int32_t cy, const char *name, int32_t val, int32_t vmin, int32_t vmax,
                             const int32_t bands[][3], int nbands, bool valid) {
    char b[16];
    api->restore_box(fb, stride, dl, 38, cy - 13, 285, 19);
    api->restore_box(fb, stride, dl, 344, cy - 20, 60, 41);
    int32_t level = draw_temp_band_bar(api, fb, stride, 40, cy - 9, 280, 10,
                                       vmin, vmax, val, valid, bands, nbands);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    draw_readout_r(api, fb, stride, cy, name, b, level, valid, 0u);
}

static void t10_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[32], gtxt[4];
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t tot_k = s->g_valid ? (int32_t)s->g_total_x100 : -1;
    int32_t pk_k  = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    int32_t thr_k = s->thr_valid ? (int32_t)s->thr_pct : -1;
    int32_t brk_k = s->brk_valid ? (s->brk_active ? 1 : 0) : -1;
    int32_t str_k = s->steer_valid ? (int32_t)s->steer_deg_x10 : 0x7FFF;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    /* 1. Top-right BARO */
    {
        int32_t bm = s->g_valid ? e84_fast_get_baro_mbar() : -1;
        if (!b->primed || ctx->force_full || g_t10_baro != bm) {
            g_t10_baro = bm;
            api->restore_box(canvas, stride, dl, 1126, 20, 128, 26);
            if (s->g_valid && bm > 0) snprintf(buf, sizeof(buf), "%d mbar", (int)bm);
            else snprintf(buf, sizeof(buf), "-- mbar");
            api->text_left(canvas, stride, 1130, 33, E84_FONT_16B, buf, s->g_valid ? C_WHITE : C_GRAY);
        }
    }

    /* 2. Left Column: TEMPERATURES (1 Hz slow update) */
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        static const int32_t b_water[4][3]  = {{0, 60, 0}, {60, 105, 1}, {105, 115, 2}, {115, 120, 3}};
        static const int32_t b_oil[4][3]    = {{50, 80, 0}, {80, 120, 1}, {120, 130, 2}, {130, 150, 3}};
        static const int32_t b_intake[3][3] = {{0, 45, 1}, {45, 55, 2}, {55, 70, 3}};
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt)
            render_temp_flat(api, canvas, stride, dl, 126, "WATER", clt, 0, 120, b_water, 4, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->oil != oil)
            render_temp_flat(api, canvas, stride, dl, 174, "OIL", oil, 50, 150, b_oil, 4, s->oil.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            render_temp_flat(api, canvas, stride, dl, 222, "INTAKE", iat, 0, 70, b_intake, 3, s->iat.valid);
    }

    /* 3. Left Column: DRIVER INPUT */
    if (!b->primed || ctx->force_full || g_t10_thr != thr_k) {
        g_t10_thr = thr_k;
        api->restore_box(canvas, stride, dl, 344, 312, 60, 41);
        if (s->thr_valid) snprintf(buf, sizeof(buf), "%u%%", (unsigned)s->thr_pct);
        else snprintf(buf, sizeof(buf), "--");
        draw_readout_r(api, canvas, stride, 332, "THR", buf, 0, s->thr_valid, 0u);

        api->restore_box(canvas, stride, dl, 40, 327, 280, 10);
        if (s->thr_valid && s->thr_pct > 0u) {
            int32_t fw = (280 * (int32_t)s->thr_pct) / 100;
            if (fw < 4) fw = 4;
            api->fill_rect(canvas, stride, 40, 327, fw, 10, C_L3_FILL);
        }
    }
    if (!b->primed || ctx->force_full || g_t10_brk != brk_k) {
        bool active = (s->brk_valid && s->brk_active);
        g_t10_brk = brk_k;
        api->restore_box(canvas, stride, dl, 344, 360, 60, 41);
        draw_readout_r(api, canvas, stride, 380, "BRK",
                       !s->brk_valid ? "--" : (active ? "ON" : "OFF"),
                       0, active, active ? C_RED : 0u);
        api->restore_box(canvas, stride, dl, 40, 375, 280, 10);
        if (active) api->fill_rect(canvas, stride, 40, 375, 280, 10, C_RED);
    }
    if (!b->primed || ctx->force_full || g_t10_str != str_k) {
        g_t10_str = str_k;
        api->restore_box(canvas, stride, dl, 344, 408, 60, 41);
        if (s->steer_valid) {
            int32_t d = str_k / 10;
            snprintf(buf, sizeof(buf), "%s%d.%d~", str_k > 0 ? "+" : (str_k < 0 ? "-" : ""),
                     abs(d), abs(str_k % 10));
        } else snprintf(buf, sizeof(buf), "--");
        draw_readout_r(api, canvas, stride, 428, "STEER", buf, 0, s->steer_valid, 0u);

        api->restore_box(canvas, stride, dl, 40, 420, 280, 16);
        api->fill_rect(canvas, stride, 40, 423, 280, 10, C_SLOT);
        api->fill_rect(canvas, stride, 179, 420, 2, 16, C_GRAY);
        if (s->steer_valid) {
            int32_t deg = clamp_i(str_k / 10, -360, 360);
            int32_t len = (abs(deg) * 139) / 360;
            if (len < 3 && deg != 0) len = 3;
            if (deg < 0) api->fill_rect(canvas, stride, 179 - len, 423, len, 10, C_L3_FILL);
            else if (deg > 0) api->fill_rect(canvas, stride, 181, 423, len, 10, C_L3_FILL);
        }
    }

    /* 4. Mid-Top: Flat RPM Dial (0-7000 RPM, 220-deg sweep) — restore bg BEFORE needle */
    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        int32_t step = s->rpm_valid ? clamp_i((int32_t)((s->rpm * T10_STEPS_SM) / 7000u), 0, T10_STEPS_SM) : 0;
        e84_rect_t oldb = g_n_rpm.box;
        e84_rect_t tb = {RPM_CX - 46, RPM_CY + 28, 92, 32};
        if (oldb.w > 0 && oldb.h > 0) {
            int32_t x0 = oldb.x < 0 ? 0 : oldb.x, y0 = oldb.y < 0 ? 0 : oldb.y;
            int32_t x1 = oldb.x + oldb.w, y1 = oldb.y + oldb.h;
            if (x1 > E84_GFX_W) x1 = E84_GFX_W;
            if (y1 > E84_GFX_H) y1 = E84_GFX_H;
            size_t nb = (size_t)(x1 - x0) * 4u;
            for (int32_t py = y0; py < y1; ++py)
                memcpy(canvas + (size_t)py * (size_t)stride + x0, b->bg + (size_t)py * (size_t)E84_GFX_W + x0, nb);
        }
        for (int32_t py = tb.y; py < tb.y + tb.h; ++py)
            memcpy(canvas + (size_t)py * (size_t)stride + tb.x, b->bg + (size_t)py * (size_t)E84_GFX_W + tb.x, (size_t)tb.w * 4u);
        e84_rect_t newb = draw_flat_needle(canvas, stride, g_cos_sm, g_sin_sm, T10_STEPS_SM,
                                           RPM_CX, RPM_CY, 10, 54, step, 4, 2);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, RPM_CX, 239, E84_FONT_24B, buf,
                         !s->rpm_valid ? C_GRAY : (shift_on ? (flash ? C_WHITE : C_RED) : C_RPM_VAL));
        e84_rect_t uni = union_rect(union_rect(oldb, newb), tb);
        api->dirty_push(dl, uni.x, uni.y, uni.w, uni.h);
        g_n_rpm.box = newb; g_n_rpm.step = step;
    }

    /* 5. Mid-Top: Flat Torque Dial (0-350 Nm, 220-deg sweep, 52I / 42I for 4-char) */
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        int32_t tv = (s->torque_valid && trq_k > 0) ? clamp_i(trq_k, 0, trq_max) : 0;
        int32_t step = clamp_i((tv * T10_STEPS_SM) / trq_max, 0, T10_STEPS_SM);
        e84_rect_t oldb = g_n_trq.box;
        e84_rect_t tb = {675, 214, 108, 49};
        if (oldb.w > 0 && oldb.h > 0) {
            int32_t x0 = oldb.x < 0 ? 0 : oldb.x, y0 = oldb.y < 0 ? 0 : oldb.y;
            int32_t x1 = oldb.x + oldb.w, y1 = oldb.y + oldb.h;
            if (x1 > E84_GFX_W) x1 = E84_GFX_W;
            if (y1 > E84_GFX_H) y1 = E84_GFX_H;
            size_t nb = (size_t)(x1 - x0) * 4u;
            for (int32_t py = y0; py < y1; ++py)
                memcpy(canvas + (size_t)py * (size_t)stride + x0, b->bg + (size_t)py * (size_t)E84_GFX_W + x0, nb);
        }
        for (int32_t py = tb.y; py < tb.y + tb.h; ++py)
            memcpy(canvas + (size_t)py * (size_t)stride + tb.x, b->bg + (size_t)py * (size_t)E84_GFX_W + tb.x, (size_t)tb.w * 4u);
        e84_rect_t newb = draw_flat_needle(canvas, stride, g_cos_sm, g_sin_sm, T10_STEPS_SM,
                                           TRQ_CX, TRQ_CY, 10, 54, step, 4, 2);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        e84_font_id_t tfid = (buf[0] != 0 && buf[1] != 0 && buf[2] != 0 && buf[3] != 0) ? E84_FONT_42I : E84_FONT_52I;
        api->text_center(canvas, stride, 727, 237, tfid, buf, s->torque_valid ? C_WHITE : C_GRAY);
        e84_rect_t uni = union_rect(union_rect(oldb, newb), tb);
        api->dirty_push(dl, uni.x, uni.y, uni.w, uni.h);
        g_n_trq.box = newb; g_n_trq.step = step;
    }

    /* 6. Mid-Bottom: Speed (x=530 axis) & Enlarged Red-Bordered Gear Box (x=730 axis) */
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 444, 350, 172, 62);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 526, 382, E84_FONT_52I, buf, s->speed_valid ? C_SPD_VAL : C_GRAY);
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 662, 362, 136, 82);
        e84_font_id_t gfid = (gtxt[1] != 0) ? E84_FONT_72I : E84_FONT_96I;
        api->text_center(canvas, stride, 724, 402, gfid, gtxt,
                         !s->gear_valid ? C_GRAY : (flash ? C_RED : C_WHITE));
    }

    /* 7. Right Column: Full-Height Flat BOOST PRESSURE Dial (270-deg) + Header PEAK + Outer Triangle */
    if (!b->primed || ctx->force_full || b->g_tot_x100 != tot_k) {
        int32_t bv = s->g_valid ? clamp_i((int32_t)s->g_total_x100, 0, 150) : 0;
        int32_t step = clamp_i((bv * T10_STEPS_BIG) / 150, 0, T10_STEPS_BIG);
        e84_rect_t oldb = g_n_bst.box;
        e84_rect_t tb = {BST_CX - 60, BST_CY + 62, 120, 42};
        if (oldb.w > 0 && oldb.h > 0) {
            int32_t x0 = oldb.x < 0 ? 0 : oldb.x, y0 = oldb.y < 0 ? 0 : oldb.y;
            int32_t x1 = oldb.x + oldb.w, y1 = oldb.y + oldb.h;
            if (x1 > E84_GFX_W) x1 = E84_GFX_W;
            if (y1 > E84_GFX_H) y1 = E84_GFX_H;
            size_t nb = (size_t)(x1 - x0) * 4u;
            for (int32_t py = y0; py < y1; ++py)
                memcpy(canvas + (size_t)py * (size_t)stride + x0, b->bg + (size_t)py * (size_t)E84_GFX_W + x0, nb);
        }
        /* Restore old text box BEFORE drawing needle so needle stays 100% unbroken! */
        for (int32_t py = tb.y; py < tb.y + tb.h; ++py)
            memcpy(canvas + (size_t)py * (size_t)stride + tb.x, b->bg + (size_t)py * (size_t)E84_GFX_W + tb.x, (size_t)tb.w * 4u);
        e84_rect_t newb = draw_flat_needle(canvas, stride, g_cos_big, g_sin_big, T10_STEPS_BIG,
                                           BST_CX, BST_CY, 17, 92, step, 5, 3);
        if (s->g_valid) snprintf(buf, sizeof(buf), "+%d.%02d", bv / 100, bv % 100);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 1049, 356, E84_FONT_42I, buf,
                         !s->g_valid ? C_GRAY : (bv >= 110 ? C_RED : C_WHITE));
        e84_rect_t uni = union_rect(union_rect(oldb, newb), tb);
        api->dirty_push(dl, uni.x, uni.y, uni.w, uni.h);
        g_n_bst.box = newb; g_n_bst.step = step;
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, 1168, 72, 74, 24);
        if (s->g_valid && pk_k > 0) snprintf(buf, sizeof(buf), "%d.%02d BAR", pk_k / 100, pk_k % 100);
        else if (s->g_valid) snprintf(buf, sizeof(buf), "0.00 BAR");
        else snprintf(buf, sizeof(buf), "-- BAR");
        api->text_right(canvas, stride, 1236, 84, E84_FONT_13B, buf,
                        (s->g_valid && pk_k > 0) ? C_AMBER : C_DIM);

        if (g_pk_box.w > 0 && g_pk_box.h > 0)
            api->restore_box(canvas, stride, dl, g_pk_box.x, g_pk_box.y, g_pk_box.w, g_pk_box.h);
        if (s->g_valid && pk_k > 0) {
            int32_t pstep = clamp_i((pk_k * T10_STEPS_BIG) / 150, 0, T10_STEPS_BIG);
            e84_rect_t nb;
            draw_peak_triangle(canvas, stride, BST_CX, BST_CY, BST_R + 6, BST_R + 19, pstep, C_AMBER, &nb);
            api->dirty_push(dl, nb.x, nb.y, nb.w, nb.h);
            g_pk_box = nb;
        } else {
            memset(&g_pk_box, 0, sizeof(g_pk_box));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_10 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "10", "nissan_gtr_mfd", "GTR MFD", "Nissan GT-R R35 MFD v2 Flat",
    E84_THEME_CAT_AUX, 0xe60012u,
    NULL, t10_bake, t10_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_10; }
