#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern void e84_fast_bg_boost_arc_gt3(int32_t cx, int32_t cy, int32_t r);
extern void e84_fast_render_boost_arc_gt3(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                          const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hot);
extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);

#define DIAL_CX 640
#define DIAL_CY 246
#define DIAL_R  182
#define GBL_CX  1056
#define GBL_CY  331
#define GBL_R   92

/*
 * #06 Porsche 911 (992) GT3 High Noon — Refined Layout
 *   - Kept beloved center hero big tach dial + yellow-bordered GEAR box + SPEED
 *   - Left wing: 3 clean temperature bars ONLY (OIL / CLT / IAT); zero STEER
 *   - Right-side outer arc: BOOST BAR (0..1.5) ONLY; cancelled throttle arc
 *   - Right wing: big TORQUE / Nm (top) + yellow G-FORCE / 0.6 G ball (0x500 passive)
 *   - Zero PEDALS / STEER widgets
 */
static void t06_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const double bp[5] = {0.0, 0.25, 0.50, 0.75, 1.0};
    static const uint32_t bc[5] = {
        E84_HEX(0x52525b), E84_HEX(0xa1a1aa), E84_HEX(0x27272a), E84_HEX(0xd4d4d8), E84_HEX(0x52525b)
    };
    double a0 = (135.0 * M_PI) / 180.0;
    double a1 = (405.0 * M_PI) / 180.0;
    double tri_x[3] = {DIAL_CX, DIAL_CX - 6.0, DIAL_CX + 6.0};
    double tri_y[3] = {DIAL_CY - DIAL_R + 15.0, DIAL_CY - DIAL_R + 5.0, DIAL_CY - DIAL_R + 5.0};
    static const char *const t_lbl[3] = {"OIL", "CLT", "IAT"};
    int i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0c0c0f), E84_HEX(0x050507), false);
    api->bg_glow(DIAL_CX, 220.0, 340.0, E84_HEX(0xd5001c), 0.16);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 4, E84_SAFE_Y + 14, E84_FONT_11B,
                   "GT3 HIGH NOON  `  BOOST EDITION", E84_HEX(0xb4b4be));
    api->bg_oem_badge(slot_idx, slot_total, "06", "GT3 BOOST", E84_HEX(0xf2c300), true);

    /* Left wing: 3 horizontal temp tracks (OIL / CLT / IAT) */
    for (i = 0; i < 3; ++i) {
        int32_t ty = 144 + 94 * i;
        api->text_left(api->buf->bg, E84_GFX_W, 60, ty, E84_FONT_13B, t_lbl[i], E84_HEX(0x9daaba));
        api->fill_rect(api->buf->bg, E84_GFX_W, 60, ty + 19, 225, 6, E84_HEX(0x262932));
    }

    /* Center hero GT3 Tachometer */
    api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x16161a), E84_HEX(0x101014), E84_HEX(0x09090d));
    api->bg_metallic_bezel(DIAL_CX, DIAL_CY, DIAL_R, 7.0, bp, bc, 5);
    api->bg_glow_arc(DIAL_CX, DIAL_CY, DIAL_R - 12.0, a0 + (7000.0 / 8000.0) * (a1 - a0), a1, 10.0, E84_HEX(0xd5001c));
    api->bg_ticks(DIAL_CX, DIAL_CY, DIAL_R - 10.0, a0, a1, 8, 5, 7000.0 / 8000.0, true, E84_HEX(0xf4f4f5), E84_HEX(0xff2d20), 34.0);
    api->bg_poly_fill(tri_x, tri_y, 3, E84_HEX(0xf2c300));
    api->bake_needle_lut(a0, a1);
    api->bg_radial_disc(DIAL_CX, DIAL_CY, 15.0, E84_HEX(0x475569), E84_HEX(0x141820), E84_HEX(0x050608));
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 15.0, 0.0, M_PI * 2.0, 1.2, E84_HEX(0xffffff), 72u);
    api->text_center(api->buf->bg, E84_GFX_W, 608, 190, E84_FONT_11B, "RPM x 1000", E84_HEX(0x9daaba));
    api->text_left(api->buf->bg, E84_GFX_W, 678, 296, E84_FONT_11B, "KM/H", E84_HEX(0x9daaba));

    /* Right-side Boost Arc flanking big dial (no left throttle arc) */
    e84_fast_bg_boost_arc_gt3(DIAL_CX, DIAL_CY, 217);
    api->text_center(api->buf->bg, E84_GFX_W, 846, 404, E84_FONT_11B, "BOOST BAR", E84_HEX(0x9daaba));

    /* Right wing: Torque (top) + divider + G-FORCE ball */
    api->text_center(api->buf->bg, E84_GFX_W, GBL_CX, 104, E84_FONT_13B, "TORQUE   /   Nm", E84_HEX(0x9daaba));
    api->fill_rect(api->buf->bg, E84_GFX_W, 916, 213, 280, 1, E84_HEX(0x303b48));
    api->text_left(api->buf->bg, E84_GFX_W, 916, 232, E84_FONT_11B, "G-FORCE", E84_HEX(0x9daaba));
    api->text_right(api->buf->bg, E84_GFX_W, 1196, 232, E84_FONT_11B, "0.6 G", E84_HEX(0x9daaba));
    e84_fast_bg_gball(GBL_CX, GBL_CY, GBL_R, true);

    api->reset_and_blit_bg(canvas, stride);
}

static bool box_overlap(const e84_rect_t *a, int32_t bx, int32_t by, int32_t bw, int32_t bh) {
    if (a->w <= 0 || a->h <= 0) return false;
    return !(a->x + a->w <= bx || a->x >= bx + bw || a->y + a->h <= by || a->y >= by + bh);
}

static void draw_bar_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t ty, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    api->restore_box(fb, stride, dl, 160, ty - 14, 130, 28);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    uint32_t tc = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf5f7fb)) : E84_HEX(0x52525b);
    api->text_right(fb, stride, 285, ty, E84_FONT_16B, b, tc);

    api->restore_box(fb, stride, dl, 60, ty + 18, 226, 8);
    api->fill_rect(fb, stride, 60, ty + 19, 225, 6, E84_HEX(0x262932));
    if (valid) {
        int32_t fw = (225 * (val - vmin)) / (vmax - vmin);
        if (fw < 4) fw = 4;
        if (fw > 225) fw = 225;
        api->fill_rect(fb, stride, 60, ty + 19, fw, 6,
                       api->temp_col(val, hot, warm, E84_HEX(0x5b6472)));
    }
}

static void t06_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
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
    bool need_spd = (!b->primed || ctx->force_full || b->speed != spd_k);
    bool need_gear = (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash);
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        e84_rect_t old_nb = b->np_box;
        int32_t step = s->rpm_valid ? (int32_t)((s->rpm * E84_NEEDLE_STEPS) / 8000u) : 0;
        uint32_t ncol = s->rpm_valid ? E84_HEX(0xf2c300) : E84_HEX(0x52525b);
        uint32_t tcol = s->rpm_valid ? E84_HEX(0xffffff) : E84_HEX(0x71717a);
        if (api->update_needle(canvas, stride, dl, DIAL_CX, DIAL_CY, 16, DIAL_R - 18, step, ncol, tcol)) {
            if (box_overlap(&old_nb, DIAL_CX - 54, DIAL_CY + 24, 108, 34) ||
                box_overlap(&b->np_box, DIAL_CX - 54, DIAL_CY + 24, 108, 34))
                need_spd = true;
            if (box_overlap(&old_nb, 566, 312, 148, 92) ||
                box_overlap(&b->np_box, 566, 312, 148, 92))
                need_gear = true;
        }
    }
    if (need_spd) {
        api->restore_box(canvas, stride, dl, DIAL_CX - 54, DIAL_CY + 24, 108, 34);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, DIAL_CX - 6, DIAL_CY + 41, E84_FONT_30B, buf,
                         s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x52525b));
    }
    if (need_gear) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 566, 312, 148, 92);
        api->fill_rr(canvas, stride, 570, 316, 140, 84, 7,
                     flash ? E84_HEX(0xd5001c) : E84_HEX(0x15151a), 255u,
                     flash ? E84_HEX(0xffffff) : E84_HEX(0xf2c300), 255u, 2);
        api->text_center(canvas, stride, DIAL_CX, 358, E84_FONT_72I, gtxt,
                         s->gear_valid ? (flash ? E84_HEX(0xffffff) : E84_HEX(0xf2c300)) : E84_HEX(0x52525b));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_bar_temp(api, canvas, stride, dl, 144, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_bar_temp(api, canvas, stride, dl, 238, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_bar_temp(api, canvas, stride, dl, 332, iat, 0, 80, 55, 45, s->iat.valid);
    }

    e84_fast_render_boost_arc_gt3(canvas, stride, dl, s, E84_HEX(0xffb415), E84_HEX(0xd5001c));

    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 946, 120, 220, 80);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, GBL_CX, 160, E84_FONT_72I, buf,
                         s->torque_valid ? E84_HEX(0xf4f4f5) : E84_HEX(0x52525b));
    }

    e84_fast_render_gball(canvas, stride, dl, GBL_CX, GBL_CY, GBL_R, E84_HEX(0xffd600));

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, true);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_06 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "06", "porsche_992_gt3", "GT3 BOOST", "Porsche 911 (992) GT3 Refined",
    E84_THEME_CAT_CLUSTER, 0xf2c300u,
    NULL, t06_bake, t06_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_06; }
