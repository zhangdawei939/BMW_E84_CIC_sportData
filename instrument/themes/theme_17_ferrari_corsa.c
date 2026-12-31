#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern void e84_fast_bg_boost_dial(int32_t cx, int32_t cy, int32_t r);
extern void e84_fast_render_boost_dial(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                       int32_t cx, int32_t cy, int32_t r,
                                       const telemetry_snapshot_t *s, uint32_t accent);
extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);
extern void e84_fast_bg_subtle_grid(int32_t x0, int32_t y0, int32_t x1, int32_t y1,
                                    int32_t step, uint32_t col, uint32_t alpha);

/*
 * #17 Ferrari 296 Corsa — Refined Layout
 *   - Top sweeping 7-block curved yellow RPM tach (56 seamless slices)
 *   - Left wing: TEMPERATURES (OIL / CLT / IAT clean bars)
 *   - Center-left: yellow G-FORCE / 0.6 G ball with 4 corner arc accents
 *   - Center: prominent wing-bracketed GEAR + SPEED KM/H
 *   - Right wing: TORQUE / Nm (top right) + mechanical-style round BOOST dial
 *   - Zero THR / BRK / STEER widgets
 */
#define T17_BLOCKS    7
#define T17_SUB       8
#define T17_RPM_SEGS  (T17_BLOCKS * T17_SUB)

#define T17_ARC_CX    640.0
#define T17_ARC_CY    880.0
#define T17_ARC_RIN   788.0
#define T17_ARC_ROUT  804.0
#define T17_ARC_A0    ((248.2 * M_PI) / 180.0)
#define T17_ARC_A1    ((291.8 * M_PI) / 180.0)

#define GBL_CX        480
#define GBL_CY        305
#define GBL_R         100
#define BST_CX        1082
#define BST_CY        364
#define BST_R         89
#define C_YEL         E84_HEX(0xffd600)

static void t17_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const char *const t_lbl[3] = {"OIL", "CLT", "IAT"};
    (void)st;
    api->reset_buf_state();

    api->bg_backdrop(E84_HEX(0x0a0b0e), E84_HEX(0x060608), false);
    e84_fast_bg_subtle_grid(24, 148, 1256, 466, 64, E84_HEX(0x1d2028), 110u);
    api->bg_glow(640.0, 120.0, 460.0, C_YEL, 0.07);
    api->bg_glow(880.0, 120.0, 260.0, E84_HEX(0xe31837), 0.08);

    api->text_left(api->buf->bg, E84_GFX_W, 54, 38, E84_FONT_13B, "E84 N20   /   CORSA", E84_HEX(0x9daaba));
    api->bg_oem_badge(slot_idx, slot_total, "17", "296 CORSA", C_YEL, true);

    /* Top sweeping 7-block curved tach */
    double bsp = (T17_ARC_A1 - T17_ARC_A0) / (double)T17_BLOCKS;
    double bgap = 0.0075;
    for (int blk = 0; blk < T17_BLOCKS; ++blk) {
        double ba0 = T17_ARC_A0 + (double)blk * bsp + bgap * 0.5;
        double ba1 = T17_ARC_A0 + (double)(blk + 1) * bsp - bgap * 0.5;
        double ssp = (ba1 - ba0) / (double)T17_SUB;
        bool in_red = (blk == 6);
        for (int sub = 0; sub < T17_SUB; ++sub) {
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
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_ROUT + 30.0, T17_ARC_A0 - 0.03, T17_ARC_A1 + 0.03,
                   1.0, E84_HEX(0x475060), 150u);
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_RIN - 2.0, T17_ARC_A0, T17_ARC_A1,
                   0.9, E84_HEX(0x525866), 140u);
    api->bg_aa_arc(T17_ARC_CX, T17_ARC_CY, T17_ARC_ROUT + 2.0, T17_ARC_A0, T17_ARC_A1,
                   0.9, E84_HEX(0x525866), 140u);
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

    /* Left wing: TEMPERATURES */
    api->text_left(api->buf->bg, E84_GFX_W, 58, 176, E84_FONT_11B, "TEMPERATURES", E84_HEX(0x9daaba));
    for (int i = 0; i < 3; ++i) {
        int32_t ty = 220 + 75 * i;
        api->text_left(api->buf->bg, E84_GFX_W, 58, ty, E84_FONT_13B, t_lbl[i], E84_HEX(0x9daaba));
        api->fill_rect(api->buf->bg, E84_GFX_W, 58, ty + 19, 224, 6, E84_HEX(0x262932));
    }

    /* Center-left: G-FORCE ball w/ 4 yellow corner arc ticks */
    api->text_center(api->buf->bg, E84_GFX_W, GBL_CX, 174, E84_FONT_13B, "G-FORCE   /   0.6 G", E84_HEX(0x9daaba));
    e84_fast_bg_gball(GBL_CX, GBL_CY, GBL_R, true);
    for (int i = 0; i < 4; ++i) {
        double a0 = ((45.0 + 90.0 * (double)i - 12.0) * M_PI) / 180.0;
        double a1 = ((45.0 + 90.0 * (double)i + 12.0) * M_PI) / 180.0;
        api->bg_aa_arc((double)GBL_CX, (double)GBL_CY, (double)(GBL_R + 8), a0, a1, 1.4, C_YEL, 255u);
    }

    /* Center: Prominent wing-bracketed GEAR + SPEED */
    for (int j = -1; j <= 1; j += 2) {
        double gx = 762.0;
        api->bg_aa_line(gx + 93.0 * j, 217.0, gx + 143.0 * j, 217.0, 1.0, E84_HEX(0x5b6472), 255u);
        api->bg_aa_line(gx + 143.0 * j, 217.0, gx + 160.0 * j, 202.0, 1.0, E84_HEX(0x5b6472), 255u);
        api->bg_aa_line(gx + 93.0 * j, 301.0, gx + 143.0 * j, 301.0, 1.0, E84_HEX(0x5b6472), 255u);
        api->bg_aa_line(gx + 143.0 * j, 301.0, gx + 160.0 * j, 315.0, 1.0, E84_HEX(0x5b6472), 255u);
    }
    api->text_center(api->buf->bg, E84_GFX_W, 762, 419, E84_FONT_13B, "KM/H", E84_HEX(0x9daaba));

    /* Right wing: TORQUE (top right) + mechanical-style round BOOST dial */
    api->text_center(api->buf->bg, E84_GFX_W, BST_CX, 177, E84_FONT_13B, "TORQUE   /   Nm", E84_HEX(0x9daaba));
    e84_fast_bg_boost_dial(BST_CX, BST_CY, BST_R);
    api->text_center(api->buf->bg, E84_GFX_W, BST_CX, 434, E84_FONT_11B, "BOOST", E84_HEX(0x9daaba));

    api->reset_and_blit_bg(canvas, stride);
}

static void draw_bar_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t ty, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    api->restore_box(fb, stride, dl, 158, ty - 14, 130, 28);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    uint32_t tc = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf5f7fb)) : E84_HEX(0x52525b);
    api->text_right(fb, stride, 282, ty, E84_FONT_16B, b, tc);

    api->restore_box(fb, stride, dl, 58, ty + 18, 225, 8);
    api->fill_rect(fb, stride, 58, ty + 19, 224, 6, E84_HEX(0x262932));
    if (valid) {
        int32_t fw = (224 * (val - vmin)) / (vmax - vmin);
        if (fw < 4) fw = 4;
        if (fw > 224) fw = 224;
        api->fill_rect(fb, stride, 58, ty + 19, fw, 6,
                       api->temp_col(val, hot, warm, E84_HEX(0x5b6472)));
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
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    /* 1. Sweeping 7-block RPM arc */
    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        uint32_t cols[T17_RPM_SEGS];
        int32_t lit = s->rpm_valid ? (int32_t)((s->rpm * T17_RPM_SEGS + 3500u) / 7000u) : 0;
        if (lit > T17_RPM_SEGS) lit = T17_RPM_SEGS;
        for (int i = 0; i < T17_RPM_SEGS; ++i) {
            if (i >= lit) cols[i] = 0u;
            else if (i == lit - 1 && lit < T17_RPM_SEGS) cols[i] = E84_HEX(0xffffff);
            else if (flash) cols[i] = (i >= 48) ? E84_HEX(0xffffff) : E84_HEX(0xe31837);
            else cols[i] = (i >= 48) ? E84_HEX(0xe31837) : C_YEL;
        }
        e84_fast_update_seg_group(canvas, stride, dl, 0, T17_RPM_SEGS, cols);
    }

    /* 2. Left wing: Temperatures */
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_bar_temp(api, canvas, stride, dl, 220, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_bar_temp(api, canvas, stride, dl, 295, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_bar_temp(api, canvas, stride, dl, 370, iat, 0, 80, 55, 45, s->iat.valid);
    }

    /* 3. Center-left: G-FORCE ball */
    e84_fast_render_gball(canvas, stride, dl, GBL_CX, GBL_CY, GBL_R, C_YEL);

    /* 4. Center: Prominent wing-bracketed GEAR + SPEED */
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 680, 200, 164, 112);
        e84_font_id_t gfid = (gtxt[1] != 0) ? E84_FONT_72I : E84_FONT_96I;
        api->text_center(canvas, stride, 762, 255, gfid, gtxt,
                         !s->gear_valid ? E84_HEX(0x475569) : (flash ? E84_HEX(0xe31837) : E84_HEX(0xffffff)));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 672, 342, 180, 64);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 762, 376, E84_FONT_52I, buf,
                         s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }

    /* 5. Right wing: TORQUE + round mechanical BOOST dial */
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 976, 188, 212, 74);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, BST_CX, 225, E84_FONT_72I, buf,
                         s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x64748b));
    }
    e84_fast_render_boost_dial(canvas, stride, dl, BST_CX, BST_CY, BST_R, s, C_YEL);

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_17 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "17", "ferrari_296_corsa", "296 CORSA", "Ferrari 296 Corsa Refined",
    E84_THEME_CAT_CLUSTER, 0xffd600u,
    NULL, t17_bake, t17_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_17; }
