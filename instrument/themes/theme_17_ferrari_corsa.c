#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern void e84_fast_bg_boost_trace(int32_t gx, int32_t gy, int32_t gw, int32_t gh);
extern void e84_fast_render_boost_trace(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                        int32_t gx, int32_t gy, int32_t gw, int32_t gh,
                                        const telemetry_snapshot_t *s, uint32_t col, uint32_t hot_col);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);
extern int32_t e84_fast_get_baro_mbar(void);
extern void e84_fast_bg_subtle_grid(int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                    int32_t step, uint32_t col, uint32_t alpha);

/*
 * #17 Ferrari 296 Corsa — Sleek Wide 7-Block Sweeping Tach + Slanted Torque Bar
 * Matches reference silhouette closely: 7 long curved blocks (56 seamless sub-slices
 * for smooth live white leading cursor, 1000 RPM visual divisions), thin 16px profile,
 * and 20 slanted sleek torque segments. Zero G-meter / fake mode; pure 0.00-1.50 bar boost.
 */
#define T17_BLOCKS    7
#define T17_SUB       8
#define T17_RPM_SEGS  (T17_BLOCKS * T17_SUB) /* 56 seamless slices grouped into 7 long blocks */
#define T17_TRQ_BASE  T17_RPM_SEGS
#define T17_TRQ_SEGS  20

#define T17_ARC_CX    640.0
#define T17_ARC_CY    880.0
#define T17_ARC_RIN   788.0
#define T17_ARC_ROUT  804.0
#define T17_ARC_A0    ((248.2 * M_PI) / 180.0)
#define T17_ARC_A1    ((291.8 * M_PI) / 180.0)

/* Boost trace box inside left wing */
#define T17_GX        68
#define T17_GY        240
#define T17_GW        258
#define T17_GH        122

/* Slanted sleek horizontal torque bar (217x13, ~16.7:1 aspect matching mockup) */
#define T17_TX        1020
#define T17_TY        212
#define T17_TH        13
#define T17_TSKEW     5.0
#define T17_TSTEP     11.0
#define T17_TW_CELL   8.0

/* Vertical throttle / brake bars */
#define T17_BAR_Y     266
#define T17_BAR_H     132
#define T17_THR_X     876
#define T17_BRK_X     946
#define T17_BAR_W     48

static int32_t g_t17_baro = -1;

static void draw_wing_brackets(const e84_host_api_t *api) {
    /* Symmetric slim wing brackets around center gear readout (matching reference silhouette) */
    static const double lx[4] = {504.0, 540.0, 560.0, 576.0};
    static const double ly[4] = {284.0, 284.0, 298.0, 298.0};
    static const double lx2[4] = {504.0, 540.0, 560.0, 576.0};
    static const double ly2[4] = {246.0, 246.0, 232.0, 232.0};
    for (int i = 0; i < 3; ++i) {
        api->bg_aa_line(lx[i], ly[i], lx[i + 1], ly[i + 1], 1.1, E84_HEX(0x475060), 210u);
        api->bg_aa_line(lx2[i], ly2[i], lx2[i + 1], ly2[i + 1], 1.1, E84_HEX(0x475060), 210u);
        api->bg_aa_line(1280.0 - lx[i], ly[i], 1280.0 - lx[i + 1], ly[i + 1], 1.1, E84_HEX(0x475060), 210u);
        api->bg_aa_line(1280.0 - lx2[i], ly2[i], 1280.0 - lx2[i + 1], ly2[i + 1], 1.1, E84_HEX(0x475060), 210u);
    }
    /* Crisp outer eyebrow frame + angled side wings mirroring Ferrari 296 reference */
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_ROUT + 30.0, T17_ARC_A0 - 0.03, T17_ARC_A1 + 0.03,
                   1.0, E84_HEX(0x475060), 150u);
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_RIN - 2.0, T17_ARC_A0, T17_ARC_A1,
                   0.9, E84_HEX(0x525866), 140u);
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_ROUT + 2.0, T17_ARC_A0, T17_ARC_A1,
                   0.9, E84_HEX(0x525866), 140u);
}

static void t17_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    (void)st;
    api->reset_buf_state();
    g_t17_baro = -1;

    api->bg_backdrop(E84_HEX(0x0a0b0e), E84_HEX(0x060608), false);
    e84_fast_bg_subtle_grid(24, 14, 1256, 466, 64, E84_HEX(0x1d2028), 110u);
    api->bg_glow(640.0, 120.0, 460.0, E84_HEX(0xffd000), 0.07);
    api->bg_glow(880.0, 120.0, 260.0, E84_HEX(0xe31837), 0.08);

    /* Top header inside safe area (x=24..1256, y=14..466) */
    api->text_left(api->buf->bg, E84_GFX_W, 34, 28, E84_FONT_11B, "E84 N20  `  BOOST TELEMETRY", E84_HEX(0x8b949e));
    api->bg_oem_badge(slot_idx, slot_total, "17", "296 CORSA", E84_HEX(0xffd000), true);

    /* Center-top sleek 7-block sweeping tach (56 seamless sub-slices for smooth white tip) */
    double bsp = (T17_ARC_A1 - T17_ARC_A0) / (double)T17_BLOCKS;
    double bgap = 0.0075; /* crisp ~6px radial gap separating the 7 1000-RPM blocks */
    for (int blk = 0; blk < T17_BLOCKS; ++blk) {
        double ba0 = T17_ARC_A0 + (double)blk * bsp + bgap * 0.5;
        double ba1 = T17_ARC_A0 + (double)(blk + 1) * bsp - bgap * 0.5;
        double ssp = (ba1 - ba0) / (double)T17_SUB;
        bool in_red = (blk == 6); /* 6000..7000 RPM */
        for (int sub = 0; sub < T17_SUB; ++sub) {
            /* Tiny overlap inside same block eliminates 1px scanline seams */
            double a0 = ba0 + (double)sub * ssp - (sub > 0 ? 0.0005 : 0.0);
            double a1 = ba0 + (double)(sub + 1) * ssp + (sub + 1 < T17_SUB ? 0.0005 : 0.0);
            double px[4] = {
                T17_ARC_CX + cos(a0) * T17_ARC_RIN,  T17_ARC_CX + cos(a0) * T17_ARC_ROUT,
                T17_ARC_CX + cos(a1) * T17_ARC_ROUT, T17_ARC_CX + cos(a1) * T17_ARC_RIN
            };
            double py[4] = {
                T17_ARC_CY + sin(a0) * T17_ARC_RIN,  T17_ARC_CY + sin(a0) * T17_ARC_ROUT,
                T17_ARC_CY + sin(a1) * T17_ARC_ROUT, T17_ARC_CY + sin(a1) * T17_ARC_RIN
            };
            (void)api->bake_quad_seg(px, py, in_red ? E84_HEX(0x4a121b) : E84_HEX(0x20222a), 255u);
        }
    }
    /* Slanted sleek torque bar (20 baked quad segments starting at index T17_TRQ_BASE) */
    for (int i = 0; i < T17_TRQ_SEGS; ++i) {
        double x0 = (double)T17_TX + (double)i * T17_TSTEP;
        double y0 = (double)T17_TY;
        double px[4] = {x0 + T17_TSKEW, x0 + T17_TSKEW + T17_TW_CELL, x0 + T17_TW_CELL, x0};
        double py[4] = {y0, y0, y0 + (double)T17_TH, y0 + (double)T17_TH};
        (void)api->bake_quad_seg(px, py, E84_HEX(0x20222a), 255u);
    }
    /* Numeric scale 0..7 above arc + subtle 500-RPM midpoint ticks */
    for (int m = 0; m <= 7; ++m) {
        double ang = T17_ARC_A0 + ((double)m / 7.0) * (T17_ARC_A1 - T17_ARC_A0);
        double lr = T17_ARC_ROUT + 17.0;
        char b[4];
        snprintf(b, sizeof(b), "%d", m);
        api->text_center(api->buf->bg, E84_GFX_W,
                         (int32_t)llround(T17_ARC_CX + cos(ang) * lr),
                         (int32_t)llround(T17_ARC_CY + sin(ang) * lr),
                         E84_FONT_16B, b, (m >= 6) ? E84_HEX(0xe31837) : E84_HEX(0xe2e8f0));
    }
    for (int k = 0; k <= 8; ++k) {
        double ang = T17_ARC_A0 + ((6.0 + (double)k * 0.125) / 7.0) * (T17_ARC_A1 - T17_ARC_A0);
        api->bg_aa_line(T17_ARC_CX + cos(ang) * (T17_ARC_RIN - 4.0),
                        T17_ARC_CY + sin(ang) * (T17_ARC_RIN - 4.0),
                        T17_ARC_CX + cos(ang) * (T17_ARC_RIN - 11.0),
                        T17_ARC_CY + sin(ang) * (T17_ARC_RIN - 11.0),
                        0.9, E84_HEX(0xe31837), 220u);
    }
    api->text_center(api->buf->bg, E84_GFX_W, 640, 114, E84_FONT_11B, "RPM x1000", E84_HEX(0x8b949e));
    api->text_center(api->buf->bg, E84_GFX_W, 874, 164, E84_FONT_11B, "REDLINE 7000", E84_HEX(0xe31837));
    draw_wing_brackets(api);

    /* Center Hero static labels */
    api->text_center(api->buf->bg, E84_GFX_W, 640, 424, E84_FONT_13B, "KM/H", E84_HEX(0x8b949e));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 536, 336, 208, 1, E84_HEX(0x262830), 255u);

    /* Left Wing: Turbo Telemetry (shifted down cleanly below sweeping 600px arch) */
    api->text_left(api->buf->bg, E84_GFX_W, 34, 166, E84_FONT_11B, "TURBO TELEMETRY", E84_HEX(0x8b949e));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 34, 178, 384, 1, E84_HEX(0x262830), 255u);
    api->text_left(api->buf->bg, E84_GFX_W, 34, 192, E84_FONT_11B, "TURBO BOOST", E84_HEX(0xd4d4d8));
    api->text_left(api->buf->bg, E84_GFX_W, 186, 218, E84_FONT_13B, "BAR", E84_HEX(0xffd000));
    e84_fast_bg_boost_trace(T17_GX, T17_GY, T17_GW, T17_GH);
    /* Right column inside left wing: BARO */
    api->text_left(api->buf->bg, E84_GFX_W, 342, 280, E84_FONT_11B, "BARO", E84_HEX(0x8b949e));
    /* Steering bottom slider header & endpoints baked */
    api->text_left(api->buf->bg, E84_GFX_W, 34, 412, E84_FONT_11B, "-360~", E84_HEX(0x64748b));
    api->text_right(api->buf->bg, E84_GFX_W, 418, 412, E84_FONT_11B, "+360~", E84_HEX(0x64748b));

    /* Right Wing: Powertrain & Thermals (shifted down to breathe cleanly under 6..7) */
    api->text_right(api->buf->bg, E84_GFX_W, 1244, 166, E84_FONT_11B, "POWERTRAIN & THERMALS", E84_HEX(0x8b949e));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 864, 178, 380, 1, E84_HEX(0x262830), 255u);
    api->text_left(api->buf->bg, E84_GFX_W, 868, 192, E84_FONT_11B, "TORQUE", E84_HEX(0xd4d4d8));
    api->text_left(api->buf->bg, E84_GFX_W, 976, 224, E84_FONT_13B, "Nm", E84_HEX(0x8b949e));
    api->text_left(api->buf->bg, E84_GFX_W, T17_TX, 198, E84_FONT_11B, "0", E84_HEX(0x64748b));
    api->text_right(api->buf->bg, E84_GFX_W, T17_TX + 220, 198, E84_FONT_11B, "350", E84_HEX(0x64748b));

    /* Vertical pedal bar labels & frames */
    api->text_center(api->buf->bg, E84_GFX_W, T17_THR_X + T17_BAR_W / 2, 252, E84_FONT_11B, "THR", E84_HEX(0x8b949e));
    api->text_center(api->buf->bg, E84_GFX_W, T17_BRK_X + T17_BAR_W / 2, 252, E84_FONT_11B, "BRK", E84_HEX(0x8b949e));
    api->fill_rr(api->buf->bg, E84_GFX_W, T17_THR_X, T17_BAR_Y, T17_BAR_W, T17_BAR_H, 4,
                 E84_HEX(0x111216), 255u, E84_HEX(0x2a2e38), 255u, 1);
    api->fill_rr(api->buf->bg, E84_GFX_W, T17_BRK_X, T17_BAR_Y, T17_BAR_W, T17_BAR_H, 4,
                 E84_HEX(0x1c0d11), 255u, E84_HEX(0x3a2026), 255u, 1);

    /* Three compact thermal cards on lower right */
    static const char *t_lbl[3] = {"OIL", "CLT", "IAT"};
    for (int i = 0; i < 3; ++i) {
        int32_t cy = 248 + i * 68;
        api->fill_rr(api->buf->bg, E84_GFX_W, 1020, cy, 224, 58, 6,
                     E84_HEX(0x111216), 255u, E84_HEX(0x262830), 255u, 1);
        api->text_left(api->buf->bg, E84_GFX_W, 1034, cy + 19, E84_FONT_11B, t_lbl[i], E84_HEX(0xcbd5e1));
    }

    api->reset_and_blit_bg(canvas, stride);
}

static void t17_temp_card(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t cy, int32_t val, int32_t vmin, int32_t vmax,
                          int32_t hot, int32_t cold, const char *norm_txt, const char *hot_txt, bool valid) {
    char b[16];
    bool is_hot = valid && val >= hot;
    bool is_cold = valid && cold >= 0 && val < cold;
    uint32_t col = !valid ? E84_HEX(0x64748b) : (is_hot ? E84_HEX(0xe31837) : (is_cold ? E84_HEX(0x38bdf8) : E84_HEX(0xf8fafc)));
    const char *st_txt = !valid ? "N/A" : (is_hot ? hot_txt : (is_cold ? "COLD" : norm_txt));
    uint32_t st_col = !valid ? E84_HEX(0x64748b) : (is_hot ? E84_HEX(0xe31837) : (is_cold ? E84_HEX(0x38bdf8) : E84_HEX(0x00e676)));

    api->restore_box(fb, stride, dl, 1030, cy + 5, 208, 48);
    api->text_right(fb, stride, 1230, cy + 20, E84_FONT_24B,
                    valid ? (snprintf(b, sizeof(b), "%d~C", (int)val), b) : "--", col);
    api->text_right(fb, stride, 1230, cy + 41, E84_FONT_11B, st_txt, st_col);
    /* Mini bottom progress bar */
    api->fill_rect_a(fb, stride, 1034, cy + 47, 146, 4, E84_HEX(0x262830), 255u);
    if (valid) {
        int32_t fw = (146 * (val - vmin)) / (vmax - vmin);
        if (fw < 8) fw = 8;
        if (fw > 146) fw = 146;
        api->fill_rect(fb, stride, 1034, cy + 47, fw, 4,
                       is_hot ? E84_HEX(0xe31837) : (is_cold ? E84_HEX(0x38bdf8) : E84_HEX(0xffd000)));
    }
}

static void t17_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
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
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    /* 1. Sleek 7-block curved tach (56 sub-slices, white leading cursor matching mockup!) */
    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        uint32_t cols[T17_RPM_SEGS];
        int32_t lit = s->rpm_valid ? (int32_t)((s->rpm * T17_RPM_SEGS + 3500u) / 7000u) : 0;
        if (lit > T17_RPM_SEGS) lit = T17_RPM_SEGS;
        for (int i = 0; i < T17_RPM_SEGS; ++i) {
            if (i >= lit) cols[i] = 0u;
            else if (i == lit - 1 && lit < T17_RPM_SEGS) cols[i] = E84_HEX(0xffffff);
            else if (flash) cols[i] = (i >= 48) ? E84_HEX(0xffffff) : E84_HEX(0xe31837);
            else cols[i] = (i >= 48) ? E84_HEX(0xe31837) : E84_HEX(0xffd000);
        }
        e84_fast_update_seg_group(canvas, stride, dl, 0, T17_RPM_SEGS, cols);
        /* Live numeric RPM right beneath arch label */
        api->restore_box(canvas, stride, dl, 580, 126, 120, 22);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "-- RPM");
        api->text_center(canvas, stride, 640, 137, E84_FONT_13B, buf,
                         shift_on ? E84_HEX(0xe31837) : E84_HEX(0xcbd5e1));
    }

    /* 2. Center Gear & Speed (wide 164px restore box so italic PN never ghosts on shift flash) */
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 558, 210, 164, 108);
        api->text_center(canvas, stride, 640, 266, E84_FONT_96I, gtxt,
                         !s->gear_valid ? E84_HEX(0x475569) : (flash ? E84_HEX(0xe31837) : E84_HEX(0xffffff)));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 540, 344, 200, 66);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 640, 378, E84_FONT_72I, buf,
                         s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }

    /* 3. Left Wing: Boost value + PEAK + trace + BARO + Steering */
    if (!b->primed || ctx->force_full || b->g_tot_x100 != tot_k) {
        api->restore_box(canvas, stride, dl, 30, 198, 152, 38);
        if (s->g_valid) snprintf(buf, sizeof(buf), "+%d.%02d", (int)(s->g_total_x100 / 100u), (int)(s->g_total_x100 % 100u));
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 34, 216, E84_FONT_42I, buf,
                       !s->g_valid ? E84_HEX(0x64748b) : (s->g_total_x100 >= 110 ? E84_HEX(0xe31837) : E84_HEX(0xffd000)));
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, 214, 202, 120, 26);
        api->fill_rr(canvas, stride, 216, 204, 114, 22, 4, E84_HEX(0x181a20), 255u,
                     E84_HEX(0xe31837), (s->g_valid && s->g_max_x100 >= 110) ? 220u : 80u, 1);
        if (s->g_valid) snprintf(buf, sizeof(buf), "PEAK %d.%02d", (int)(s->g_max_x100 / 100u), (int)(s->g_max_x100 % 100u));
        else snprintf(buf, sizeof(buf), "PEAK --");
        api->text_center(canvas, stride, 273, 215, E84_FONT_11B, buf, E84_HEX(0xf8fafc));
    }
    e84_fast_render_boost_trace(canvas, stride, dl, T17_GX, T17_GY, T17_GW, T17_GH, s,
                                E84_HEX(0xffd000), E84_HEX(0xe31837));
    {
        int32_t bm = s->g_valid ? e84_fast_get_baro_mbar() : -1;
        if (!b->primed || ctx->force_full || g_t17_baro != bm) {
            g_t17_baro = bm;
            api->restore_box(canvas, stride, dl, 340, 292, 118, 28);
            if (s->g_valid && bm > 0) snprintf(buf, sizeof(buf), "%d mbar", (int)bm);
            else snprintf(buf, sizeof(buf), "-- mbar");
            api->text_left(canvas, stride, 342, 304, E84_FONT_13B, buf, E84_HEX(0xf8fafc));
        }
    }
    api->render_steer(canvas, stride, dl, 34, 382, 384, s, E84_HEX(0xffd000), E84_HEX(0x8b949e));

    /* 4. Right Wing: Torque numeric + 20-seg slanted sleek bar (baked quads!) */
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 864, 198, 108, 40);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 868, 218, E84_FONT_42I, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x64748b));

        uint32_t tcols[T17_TRQ_SEGS];
        int32_t lit = (s->torque_valid && trq_k > 0) ? (trq_k * T17_TRQ_SEGS + trq_max / 2) / trq_max : 0;
        if (lit > T17_TRQ_SEGS) lit = T17_TRQ_SEGS;
        for (int i = 0; i < T17_TRQ_SEGS; ++i) {
            if (i >= lit) tcols[i] = 0u;
            else if (i == lit - 1) tcols[i] = E84_HEX(0xffffff);
            else tcols[i] = (i >= 18) ? E84_HEX(0xe31837) : E84_HEX(0xffd000);
        }
        e84_fast_update_seg_group(canvas, stride, dl, T17_TRQ_BASE, T17_TRQ_SEGS, tcols);
    }

    /* 5. Right Wing: Vertical Throttle & Brake columns */
    if (!b->primed || ctx->force_full || b->thr != thr_k) {
        api->restore_box(canvas, stride, dl, T17_THR_X + 4, T17_BAR_Y + 4, T17_BAR_W - 8, T17_BAR_H - 8);
        if (s->thr_valid && s->thr_pct > 0u) {
            int32_t fh = ((T17_BAR_H - 8) * (int32_t)s->thr_pct) / 100;
            if (fh < 3) fh = 3;
            api->fill_rect(canvas, stride, T17_THR_X + 4, T17_BAR_Y + T17_BAR_H - 4 - fh, T17_BAR_W - 8, fh, E84_HEX(0x00e676));
        }
        api->restore_box(canvas, stride, dl, T17_THR_X - 4, T17_BAR_Y + T17_BAR_H + 8, T17_BAR_W + 8, 22);
        if (s->thr_valid) snprintf(buf, sizeof(buf), "%u%%", (unsigned)s->thr_pct);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, T17_THR_X + T17_BAR_W / 2, T17_BAR_Y + T17_BAR_H + 19, E84_FONT_16B, buf, E84_HEX(0xffffff));
    }
    if (!b->primed || ctx->force_full || b->brk != brk_k) {
        bool active = (s->brk_valid && s->brk_active);
        api->restore_box(canvas, stride, dl, T17_BRK_X + 4, T17_BAR_Y + 4, T17_BAR_W - 8, T17_BAR_H - 8);
        api->fill_rect(canvas, stride, T17_BRK_X + 4, T17_BAR_Y + 4, T17_BAR_W - 8, T17_BAR_H - 8,
                       active ? E84_HEX(0xe31837) : E84_HEX(0x3a141c));
        api->restore_box(canvas, stride, dl, T17_BRK_X - 4, T17_BAR_Y + T17_BAR_H + 8, T17_BAR_W + 8, 22);
        api->text_center(canvas, stride, T17_BRK_X + T17_BAR_W / 2, T17_BAR_Y + T17_BAR_H + 19, E84_FONT_16B,
                         !s->brk_valid ? "--" : (active ? "ON" : "OFF"),
                         active ? E84_HEX(0xff4d4f) : E84_HEX(0x94a3b8));
    }

    /* 6. Three thermal cards (1 Hz slow update) */
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil) {
            t17_temp_card(api, canvas, stride, dl, 248, oil, 50, 140, 115, 75, "OPTIMAL", "HOT", s->oil.valid);
            api->text_left(canvas, stride, 1034, 267, E84_FONT_11B, "OIL", E84_HEX(0xcbd5e1));
        }
        if (!b->primed || ctx->force_full || b->clt != clt) {
            t17_temp_card(api, canvas, stride, dl, 316, clt, 40, 125, 105, 75, "STABLE", "HOT", s->coolant.valid);
            api->text_left(canvas, stride, 1034, 335, E84_FONT_11B, "CLT", E84_HEX(0xcbd5e1));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            t17_temp_card(api, canvas, stride, dl, 384, iat, 0, 75, 55, -1, "NOMINAL", "WARM", s->iat.valid);
            api->text_left(canvas, stride, 1034, 403, E84_FONT_11B, "IAT", E84_HEX(0xcbd5e1));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_17 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "17", "ferrari_296_corsa", "296 CORSA", "Ferrari 296 Corsa Boost Telemetry",
    E84_THEME_CAT_CLUSTER, 0xffd000u,
    NULL, t17_bake, t17_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_17; }
