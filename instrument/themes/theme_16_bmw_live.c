#include "e84_theme_abi.h"
#include <stdio.h>

extern void e84_fast_bg_boost_trace(int32_t gx, int32_t gy, int32_t gw, int32_t gh);
extern void e84_fast_render_boost_trace(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                        int32_t gx, int32_t gy, int32_t gw, int32_t gh,
                                        const telemetry_snapshot_t *s, uint32_t col, uint32_t hot_col);
extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);

/*
 * #16 BMW iDrive 8.5 M Live Data — Refined 3-Card Layout
 *   - Card 1 (THERMAL HEALTH): OIL / CLT / IAT clean bars + M stripes
 *   - Card 2 (ENGINE): 28-segment LED RPM bar (0, 3, 5, 7) + SPEED + cyan GEAR box + BOOST HISTORY curve
 *   - Card 3 (POWERTRAIN): independent TORQUE / Nm (top right) + cyan G-FORCE / 0.6 G ball
 *   - Zero THR / BRK / STEER widgets
 */
#define C_CYAN  E84_HEX(0x00b7ff)
#define GBL_CX  1011
#define GBL_CY  314
#define GBL_R   88

static void t16_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const char *const t_lbl[3] = {"OIL", "CLT", "IAT"};
    static const char *const r_lbl[4] = {"0", "3", "5", "7"};
    static const int32_t r_pos[4] = {0, 3, 5, 7};
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b101b), E84_HEX(0x04060b), false);
    api->bg_glow(640.0, 240.0, 520.0, E84_HEX(0x00a0e9), 0.10);
    api->bg_m_stripes(E84_SAFE_X + 8.0, E84_SAFE_Y + 8.0, 9.0, 17.0, 5.0);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 48, E84_SAFE_Y + 17, E84_FONT_13B,
                   "LIVE VEHICLE  `  M PERFORMANCE DATA", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "16", "BMW LIVE", E84_HEX(0x00a0e9), true);

    /* Three refined cards matching art.py exactly */
    api->fill_rr(api->buf->bg, E84_GFX_W, 58, 77, 266, 352, 16, E84_HEX(0x0e1623), 240u, E84_HEX(0x2c3b4b), 255u, 1);
    api->fill_rr(api->buf->bg, E84_GFX_W, 350, 77, 432, 352, 16, E84_HEX(0x0e1623), 240u, E84_HEX(0x2c3b4b), 255u, 1);
    api->fill_rr(api->buf->bg, E84_GFX_W, 799, 77, 423, 352, 16, E84_HEX(0x0e1623), 240u, E84_HEX(0x2c3b4b), 255u, 1);

    /* Card 1: THERMAL HEALTH */
    api->text_left(api->buf->bg, E84_GFX_W, 78, 105, E84_FONT_13B, "THERMAL HEALTH", C_CYAN);
    for (int i = 0; i < 3; ++i) {
        int32_t ty = 161 + 90 * i;
        api->text_left(api->buf->bg, E84_GFX_W, 78, ty, E84_FONT_13B, t_lbl[i], E84_HEX(0x9daaba));
        api->fill_rect(api->buf->bg, E84_GFX_W, 78, ty + 19, 224, 6, E84_HEX(0x262932));
    }
    api->bg_m_stripes(78.0, 398.0, 21.0, 14.0, 7.0);

    /* Card 2: ENGINE (28-seg LED RPM bar + SPEED + GEAR box + BOOST HISTORY trace) */
    api->text_left(api->buf->bg, E84_GFX_W, 376, 105, E84_FONT_11B, "ENGINE  /  RPM x 1000", C_CYAN);
    for (int i = 0; i < 28; ++i)
        api->fill_rect(api->buf->bg, E84_GFX_W, 376 + i * 7, 123, 5, 12,
                       (i < 25) ? E84_HEX(0x303946) : E84_HEX(0x712330));
    for (int i = 0; i < 4; ++i)
        api->text_center(api->buf->bg, E84_GFX_W, 378 + (r_pos[i] * 191) / 7, 146, E84_FONT_11B, r_lbl[i], E84_HEX(0x9daaba));
    api->fill_rr(api->buf->bg, E84_GFX_W, 590, 106, 161, 121, 10, E84_HEX(0x0a111c), 255u, C_CYAN, 255u, 2);
    api->text_left(api->buf->bg, E84_GFX_W, 476, 210, E84_FONT_13B, "km/h", E84_HEX(0x9daaba));
    api->text_left(api->buf->bg, E84_GFX_W, 375, 253, E84_FONT_11B, "BOOST HISTORY  /  BAR", C_CYAN);
    e84_fast_bg_boost_trace(407, 278, 346, 127);

    /* Card 3: TORQUE (top right) + G-FORCE ball */
    api->text_left(api->buf->bg, E84_GFX_W, 822, 105, E84_FONT_13B, "TORQUE  /  Nm", C_CYAN);
    api->fill_rect(api->buf->bg, E84_GFX_W, 823, 206, 372, 1, E84_HEX(0x303b48));
    api->text_left(api->buf->bg, E84_GFX_W, 822, 231, E84_FONT_11B, "G-FORCE", C_CYAN);
    api->text_right(api->buf->bg, E84_GFX_W, 1198, 231, E84_FONT_11B, "0.6 G", E84_HEX(0x9daaba));
    e84_fast_bg_gball(GBL_CX, GBL_CY, GBL_R, true);

    api->reset_and_blit_bg(canvas, stride);
}

static void draw_bmw_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t ty, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    api->restore_box(fb, stride, dl, 178, ty - 14, 130, 28);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    uint32_t tc = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf5f7fb)) : E84_HEX(0x52525b);
    api->text_right(fb, stride, 302, ty, E84_FONT_16B, b, tc);

    api->restore_box(fb, stride, dl, 78, ty + 18, 225, 8);
    api->fill_rect(fb, stride, 78, ty + 19, 224, 6, E84_HEX(0x262932));
    if (valid) {
        int32_t fw = (224 * (val - vmin)) / (vmax - vmin);
        if (fw < 4) fw = 4;
        if (fw > 224) fw = 224;
        api->fill_rect(fb, stride, 78, ty + 19, fw, 6,
                       api->temp_col(val, hot, warm, E84_HEX(0x5b6472)));
    }
}

static void t16_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[48], gtxt[4];
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    /* 1. Thermal Health card */
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_bmw_temp(api, canvas, stride, dl, 161, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_bmw_temp(api, canvas, stride, dl, 251, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_bmw_temp(api, canvas, stride, dl, 341, iat, 0, 80, 55, 45, s->iat.valid);
    }

    /* 2. Card 2: 28-segment LED RPM bar */
    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        int32_t lit = s->rpm_valid ? (int32_t)((s->rpm * 28u + 3500u) / 7000u) : 0;
        if (lit > 28) lit = 28;
        api->restore_box(canvas, stride, dl, 375, 122, 198, 14);
        for (int i = 0; i < 28; ++i) {
            uint32_t col;
            if (i < lit) col = (i >= 25) ? E84_HEX(0xff1735) : (flash ? E84_HEX(0xff1735) : C_CYAN);
            else col = (i < 25) ? E84_HEX(0x303946) : E84_HEX(0x712330);
            api->fill_rect(canvas, stride, 376 + i * 7, 123, 5, 12, col);
        }
    }

    /* Card 2: Speed & Gear */
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 368, 172, 106, 56);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, 470, 200, E84_FONT_42I, buf,
                        s->speed_valid ? E84_HEX(0xf5f7fb) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 594, 110, 153, 113);
        e84_font_id_t gfid = (gtxt[1] != 0) ? E84_FONT_72I : E84_FONT_96I;
        api->text_center(canvas, stride, 670, 166, gfid, gtxt,
                         !s->gear_valid ? E84_HEX(0x475569) : (flash ? E84_HEX(0xff1735) : E84_HEX(0xf5f7fb)));
    }

    /* Card 2: Boost history scrolling curve */
    e84_fast_render_boost_trace(canvas, stride, dl, 407, 278, 346, 127, s,
                                C_CYAN, E84_HEX(0xff5541));

    /* 3. Card 3: Independent Torque + G-FORCE ball */
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 890, 118, 240, 74);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, GBL_CX, 154, E84_FONT_72I, buf,
                         s->torque_valid ? E84_HEX(0xf5f7fb) : E84_HEX(0x475569));
    }
    e84_fast_render_gball(canvas, stride, dl, GBL_CX, GBL_CY, GBL_R, C_CYAN);

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_16 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "16", "bmw_id85_live", "BMW LIVE", "BMW iDrive 8.5 M Live Refined",
    E84_THEME_CAT_AUX, 0x00a0e9u,
    NULL, t16_bake, t16_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_16; }
