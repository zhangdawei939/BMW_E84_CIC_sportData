#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern int32_t e84_fast_get_baro_mbar(void);
extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);

/*
 * #10 Nissan GT-R R35 MFD v2 — Refined Flat Modular Telemetry Layout
 *   - Restored original band temperature bars (WATER / OIL / INTAKE) with warn/hot highlight
 *   - Left-bottom replaced with PRESSURE card: BAROMETRIC mbar & PEAK BOOST bar
 *   - Center-top: ENGINE 0..7 RPM dial + big numeric TORQUE Nm (zero second tiny dial)
 *   - Center-bottom: SPEED KM/H + enlarged red-bordered GEAR box
 *   - Right column: concentric 270-deg BOOST / BAR scale (with PEAK triangle) + cyan G-FORCE 0.6 G ball
 *   - Zero STEER / THR / BRK widgets
 */
#define C_BG          E84_HEX(0x080a0d)
#define C_CARD        E84_HEX(0x11141a)
#define C_BORDER      E84_HEX(0x262b34)
#define C_LINE        E84_HEX(0x333c48)
#define C_CROSS       E84_HEX(0x3a414e)
#define C_RED         E84_HEX(0xe60012)
#define C_WARN_BG     E84_HEX(0xbe1022)
#define C_AMBER       E84_HEX(0xf5a623)
#define C_AMBER_FG    E84_HEX(0x161207)
#define C_CYAN        E84_HEX(0x00b7ff)
#define C_WHITE       E84_HEX(0xf5f7fa)
#define C_RPM_VAL     E84_HEX(0xd9dfe7)
#define C_SPD_VAL     E84_HEX(0xe2e7ee)
#define C_TICK_LBL    E84_HEX(0xd3d9e1)
#define C_GRAY        E84_HEX(0x9fa9b7)
#define C_DIM         E84_HEX(0x788493)
#define C_SLOT        E84_HEX(0x242933)
#define C_RING_OUT    E84_HEX(0x515d6c)
#define C_RING        E84_HEX(0x8d98a8)
#define C_RING_IN     E84_HEX(0x2d3541)
#define C_TABBG       E84_HEX(0x181c24)
#define C_L3_FILL_HEX 0x5b6472u
#define C_L3_FILL     E84_HEX(C_L3_FILL_HEX)

#define T10_STEPS_BIG 180
#define T10_STEPS_SM  176
static int16_t g_cos_big[T10_STEPS_BIG + 1];
static int16_t g_sin_big[T10_STEPS_BIG + 1];
static int16_t g_cos_sm[T10_STEPS_SM + 1];
static int16_t g_sin_sm[T10_STEPS_SM + 1];

#define RPM_CX  530
#define RPM_CY  196
#define RPM_R   92
#define BST_CX  1052
#define BST_CY  274
#define BST_R   154
#define GBL_R   78

typedef struct {
    e84_rect_t box;
    int32_t    step;
} t10_needle_t;

static t10_needle_t g_n_rpm;
static e84_rect_t   g_pk_box;
static int32_t      g_t10_baro = -1;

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
    draw_disc_flat(fb, stride, cx, cy, 5, C_WHITE);
    draw_disc_flat(fb, stride, cx, cy, 3, C_RED);

    int32_t bx0 = (x0 < x1 ? x0 : x1) - 6;
    int32_t by0 = (y0 < y1 ? y0 : y1) - 6;
    int32_t bx1 = (x0 > x1 ? x0 : x1) + 7;
    int32_t by1 = (y0 > y1 ? y0 : y1) + 7;
    if (cx - 6 < bx0) bx0 = cx - 6;
    if (cy - 6 < by0) by0 = cy - 6;
    if (cx + 7 > bx1) bx1 = cx + 7;
    if (cy + 7 > by1) by1 = cy + 7;
    e84_rect_t r = {bx0, by0, bx1 - bx0, by1 - by0};
    return r;
}

static void draw_peak_triangle(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy,
                               int32_t r_in, int32_t r_out, int32_t step, uint32_t fill, uint32_t border, e84_rect_t *out_box) {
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
            for (int32_t x = lx; x <= rx; ++x) row[x] = fill;
        }
    }
    draw_line_flat(fb, stride, vx[0], vy[0], vx[1], vy[1], 2, border);
    draw_line_flat(fb, stride, vx[1], vy[1], vx[2], vy[2], 2, border);
    draw_line_flat(fb, stride, vx[2], vy[2], vx[0], vy[0], 2, border);
    if (out_box) {
        out_box->x = minx - 3; out_box->y = miny - 3;
        out_box->w = (maxx - minx) + 6; out_box->h = (maxy - miny) + 6;
    }
}

static void bake_flat_card(const e84_host_api_t *api, int32_t x, int32_t y, int32_t w, int32_t h) {
    api->fill_rr(api->buf->bg, E84_GFX_W, x, y, w, h, 6, C_CARD, 255u, C_BORDER, 255u, 1);
    const int32_t ox[2] = {x + 6, x + w - 7};
    const int32_t oy[2] = {y + 6, y + h - 7};
    for (int iy = 0; iy < 2; ++iy) {
        for (int ix = 0; ix < 2; ++ix) {
            api->fill_rect(api->buf->bg, E84_GFX_W, ox[ix] - 3, oy[iy], 7, 1, C_CROSS);
            api->fill_rect(api->buf->bg, E84_GFX_W, ox[ix], oy[iy] - 3, 1, 7, C_CROSS);
        }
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
    if (!big) api->bg_aa_arc((double)cx, (double)cy, (double)r, 0.0, M_PI * 2.0, 1.2, C_RING_OUT, 255u);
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
    static const char *const bst_lbl[7] = {"0", ".25", ".50", ".75", "1.0", "1.25", "1.5"};
    (void)st; (void)slot_idx; (void)slot_total;

    api->reset_buf_state();
    memset(&g_n_rpm, 0, sizeof(g_n_rpm)); g_n_rpm.step = -1;
    memset(&g_pk_box, 0, sizeof(g_pk_box));
    g_t10_baro = -1;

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

    /* 1. Pure matte dark flat backdrop + top header bar */
    api->fill_rect(api->buf->bg, E84_GFX_W, 0, 0, E84_GFX_W, E84_GFX_H, C_BG);
    api->text_left(api->buf->bg, E84_GFX_W, 28, 33, E84_FONT_16B, "CUSTOM VIEW 1", C_WHITE);
    api->text_left(api->buf->bg, E84_GFX_W, 180, 33, E84_FONT_16B, "//", C_RED);
    api->text_left(api->buf->bg, E84_GFX_W, 206, 33, E84_FONT_16B, "E84 N20", C_WHITE);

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

    /* 2. Left-Top: Restored original TEMPERATURES card with band markers */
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

    /* 3. Left-Bottom: PRESSURE card (BAROMETRIC mbar + PEAK BOOST bar) */
    bake_flat_card(api, 24, 270, 388, 196);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 294, E84_FONT_16B, "PRESSURE", C_GRAY);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 344, E84_FONT_13B, "BAROMETRIC   mbar", C_GRAY);
    api->fill_rect(api->buf->bg, E84_GFX_W, 40, 376, 352, 1, C_LINE);
    api->text_left(api->buf->bg, E84_GFX_W, 40, 412, E84_FONT_13B, "PEAK BOOST   bar", C_GRAY);

    /* 4. Center-Top: ENGINE 0..7 RPM dial + big numeric TORQUE Nm */
    bake_flat_card(api, 426, 64, 408, 238);
    api->text_center(api->buf->bg, E84_GFX_W, RPM_CX, 85, E84_FONT_13B, "ENGINE", C_GRAY);
    bake_flat_dial(api, RPM_CX, RPM_CY, RPM_R, 160.0, 220.0, 7, 4, 6.5 / 7.0, rpm_lbl, 24, E84_FONT_11B);
    api->text_center(api->buf->bg, E84_GFX_W, RPM_CX, 267, E84_FONT_11B, "x 1000", C_GRAY);
    api->text_center(api->buf->bg, E84_GFX_W, 730, 114, E84_FONT_13B, "TORQUE", C_WHITE);
    api->text_center(api->buf->bg, E84_GFX_W, 730, 250, E84_FONT_16B, "Nm", C_GRAY);

    /* 5. Center-Bottom: SPEED left + Enlarged red-bordered GEAR box right */
    bake_flat_card(api, 426, 314, 408, 152);
    api->text_center(api->buf->bg, E84_GFX_W, 530, 423, E84_FONT_13B, "KM/H", C_GRAY);
    api->fill_rr(api->buf->bg, E84_GFX_W, 656, 330, 148, 120, 9, C_CARD, 255u, C_RED, 255u, 3);
    api->text_center(api->buf->bg, E84_GFX_W, 730, 350, E84_FONT_13B, "GEAR", C_GRAY);

    /* 6. Right Column: Concentric BOOST / BAR scale + G-FORCE 0.6 G cyan ball */
    bake_flat_card(api, 848, 64, 408, 402);
    api->text_left(api->buf->bg, E84_GFX_W, 864, 84, E84_FONT_16B, "BOOST  /  BAR", C_WHITE);
    api->text_right(api->buf->bg, E84_GFX_W, 1240, 84, E84_FONT_11B, "G-FORCE  /  0.6 G", C_CYAN);
    bake_flat_dial(api, BST_CX, BST_CY, BST_R, 135.0, 270.0, 6, 5, 1.10 / 1.50, bst_lbl, 26, E84_FONT_11B);
    e84_fast_bg_gball(BST_CX, BST_CY, GBL_R, true);
    api->text_center(api->buf->bg, E84_GFX_W, BST_CX, 434, E84_FONT_11B, "0.2 G  /  DIV", C_GRAY);

    api->reset_and_blit_bg(canvas, stride);
}

static void draw_readout_r(const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                           int32_t y, const char *name, const char *value,
                           int32_t level, bool valid, uint32_t val_override_col) {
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
    int32_t pk_k  = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    /* 1. Left-Top: TEMPERATURES (1 Hz slow update) */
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

    /* 2. Left-Bottom: PRESSURE (BAROMETRIC mbar + PEAK BOOST bar) */
    {
        int32_t bm = s->g_valid ? e84_fast_get_baro_mbar() : -1;
        if (!b->primed || ctx->force_full || g_t10_baro != bm) {
            g_t10_baro = bm;
            api->restore_box(canvas, stride, dl, 270, 324, 130, 36);
            if (s->g_valid && bm > 0) snprintf(buf, sizeof(buf), "%d", (int)bm);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, 392, 344, E84_FONT_24B, buf, s->g_valid ? C_WHITE : C_DIM);
        }
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, 270, 392, 130, 36);
        if (s->g_valid && pk_k >= 0) snprintf(buf, sizeof(buf), "%d.%02d", pk_k / 100, pk_k % 100);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, 392, 412, E84_FONT_24B, buf,
                        (s->g_valid && pk_k > 0) ? C_AMBER : C_DIM);

        /* Outer boost peak pointer on right dial */
        if (g_pk_box.w > 0 && g_pk_box.h > 0)
            api->restore_box(canvas, stride, dl, g_pk_box.x, g_pk_box.y, g_pk_box.w, g_pk_box.h);
        if (s->g_valid && pk_k > 0) {
            int32_t pstep = clamp_i((pk_k * T10_STEPS_BIG) / 150, 0, T10_STEPS_BIG);
            e84_rect_t nb;
            draw_peak_triangle(canvas, stride, BST_CX, BST_CY, BST_R - 14, BST_R + 10, pstep, C_RED, C_WHITE, &nb);
            api->dirty_push(dl, nb.x, nb.y, nb.w, nb.h);
            g_pk_box = nb;
        } else {
            memset(&g_pk_box, 0, sizeof(g_pk_box));
        }
    }

    /* 3. Center-Top: Flat RPM Dial + Big Torque Numeric */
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
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 640, 146, 180, 78);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 730, 184, E84_FONT_72I, buf, s->torque_valid ? C_WHITE : C_GRAY);
    }

    /* 4. Center-Bottom: Speed & Enlarged Red-Bordered Gear Box */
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

    /* 5. Right Column: Concentric G-FORCE ball (0x500 passive) */
    e84_fast_render_gball(canvas, stride, dl, BST_CX, BST_CY, GBL_R, C_CYAN);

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
