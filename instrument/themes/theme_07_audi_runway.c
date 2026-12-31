#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);

/*
 * #07 Audi Virtual Cockpit RS Runway — Refined Layout
 *   - Left wing: 3 clean temperature bars ONLY (OIL / CLT / IAT)
 *   - Center runway: ONLY GEAR and SPEED KM/H inside perspective RPM bars
 *   - Right wing: TORQUE / Nm (top right) + cyan G-FORCE / 0.6 G ball with corner reticles
 *   - Boost display cancelled; zero THR / BRK / STEER widgets
 */
#define RW_ROWS 14
#define GBL_CX  1104
#define GBL_CY  333
#define GBL_R   90

static void t07_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    double r1x[4] = {60.0, 70.0, 64.0, 54.0}, r1y[4] = {38.0, 38.0, 54.0, 54.0};
    double r2x[4] = {73.0, 83.0, 77.0, 67.0}, r2y[4] = {38.0, 38.0, 54.0, 54.0};
    double vx = 640.0;
    static const char *const t_lbl[3] = {"OIL", "CLT", "IAT"};
    int i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b0c10), E84_HEX(0x040507), false);
    api->bg_glow(640.0, 200.0, 320.0, E84_HEX(0xe60012), 0.14);
    api->bg_poly_fill(r1x, r1y, 4, E84_HEX(0xe60012));
    api->bg_poly_fill(r2x, r2y, 4, E84_HEX(0xf8fafc));
    api->text_left(api->buf->bg, E84_GFX_W, 92, E84_SAFE_Y + 14, E84_FONT_13B, "RS RUNWAY  `  HUD", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "07", "RS RUNWAY", E84_HEX(0xe60012), true);

    /* Left wing: 3 horizontal temp tracks */
    for (i = 0; i < 3; ++i) {
        int32_t ty = 144 + 94 * i;
        api->text_left(api->buf->bg, E84_GFX_W, 60, ty, E84_FONT_13B, t_lbl[i], E84_HEX(0x9daaba));
        api->fill_rect(api->buf->bg, E84_GFX_W, 60, ty + 19, 225, 6, E84_HEX(0x262932));
    }

    /* Perspective runway rails + 14-row RPM segments */
    api->bg_aa_line(320.0, 424.0, 484.0, 90.0, 1.0, E84_HEX(0xffffff), 72u);
    api->bg_aa_line(960.0, 424.0, 796.0, 90.0, 1.0, E84_HEX(0xffffff), 72u);
    for (i = 0; i < RW_ROWS; ++i) {
        double f0 = (double)i / (double)RW_ROWS;
        double f1 = ((double)i + 0.72) / (double)RW_ROWS;
        double p0 = pow(f0, 0.78), p1 = pow(f1, 0.78);
        double y0 = 424.0 - p0 * 328.0, y1 = 424.0 - p1 * 328.0;
        double hw0 = 310.0 - p0 * 162.0, hw1 = 310.0 - p1 * 162.0;
        double gap0 = hw0 * 0.50, gap1 = hw1 * 0.50;
        double lx[4] = {vx - hw0, vx - gap0, vx - gap1, vx - hw1};
        double ly[4] = {y0, y0, y1, y1};
        double rx[4] = {vx + gap0, vx + hw0, vx + hw1, vx + gap1};
        double ry[4] = {y0, y0, y1, y1};
        (void)api->bake_quad_seg(lx, ly, E84_HEX(0x2c303a), 140u);
        (void)api->bake_quad_seg(rx, ry, E84_HEX(0x2c303a), 140u);
        if ((i & 1) == 0) {
            char lb[16];
            bool in_red = (i >= 12);
            uint32_t lc = in_red ? E84_HEX(0xe60012) : E84_HEX(0x94a3b8);
            snprintf(lb, sizeof(lb), "%d", i / 2);
            api->text_right(api->buf->bg, E84_GFX_W, (int32_t)llround(vx - hw0 - 16.0), (int32_t)llround((y0 + y1) * 0.5), E84_FONT_13B, lb, lc);
            api->text_left(api->buf->bg, E84_GFX_W, (int32_t)llround(vx + hw0 + 16.0), (int32_t)llround((y0 + y1) * 0.5), E84_FONT_13B, lb, lc);
        }
    }
    api->text_center(api->buf->bg, E84_GFX_W, 640, 374, E84_FONT_13B, "KM/H", E84_HEX(0x9daaba));

    /* Right wing: TORQUE (top right) + divider + G-FORCE ball w/ cyan corner reticles */
    api->text_center(api->buf->bg, E84_GFX_W, GBL_CX, 100, E84_FONT_13B, "TORQUE   /   Nm", E84_HEX(0x9daaba));
    api->fill_rect(api->buf->bg, E84_GFX_W, 991, 208, 226, 1, E84_HEX(0x303b48));
    api->text_left(api->buf->bg, E84_GFX_W, 1004, 247, E84_FONT_11B, "G", E84_HEX(0x45cfff));
    api->text_right(api->buf->bg, E84_GFX_W, 1200, 247, E84_FONT_11B, "0.6 G", E84_HEX(0x9daaba));
    e84_fast_bg_gball(GBL_CX, GBL_CY, GBL_R, true);
    for (int si = -1; si <= 1; si += 2) {
        for (int sj = -1; sj <= 1; sj += 2) {
            int32_t cx = GBL_CX + 110 * si;
            int32_t cy = GBL_CY + 101 * sj;
            api->fill_rect(api->buf->bg, E84_GFX_W, (si < 0) ? cx : cx - 19, cy - 1, 19, 2, E84_HEX(0x45cfff));
            api->fill_rect(api->buf->bg, E84_GFX_W, cx - 1, (sj < 0) ? cy : cy - 19, 2, 19, E84_HEX(0x45cfff));
        }
    }

    api->reset_and_blit_bg(canvas, stride);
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

static void t07_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[40], gtxt[4];
    int32_t i, lit;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        uint32_t cols[RW_ROWS * 2];
        lit = s->rpm_valid ? (int32_t)((s->rpm * RW_ROWS + 3500u) / 7000u) : 0;
        if (lit > RW_ROWS) lit = RW_ROWS;
        for (i = 0; i < RW_ROWS; ++i) {
            uint32_t col = (i >= lit) ? 0u :
                           ((i >= 11) ? E84_HEX(0xe60012) :
                           ((i >= 10) ? E84_HEX(0xf59e0b) : E84_HEX(0xe8ecf4)));
            cols[i * 2] = col;
            cols[i * 2 + 1] = col;
        }
        e84_fast_update_seg_group(canvas, stride, dl, 0, RW_ROWS * 2, cols);
    }

    if (!b->primed || ctx->force_full || b->gear_key != gk || b->red_state != (shift_on ? 1 : 0)) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 566, 146, 148, 96);
        api->repaint_segs_in_box(canvas, stride, 566, 146, 148, 96);
        e84_font_id_t gfid = (gtxt[1] != 0) ? E84_FONT_72I : E84_FONT_96I;
        api->text_center(canvas, stride, 640, 193, gfid, gtxt,
                         s->gear_valid ? (shift_on ? E84_HEX(0xe60012) : E84_HEX(0xffffff)) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 540, 286, 200, 74);
        api->repaint_segs_in_box(canvas, stride, 540, 286, 200, 74);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 640, 324, E84_FONT_72I, buf,
                         s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }

    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 996, 118, 216, 76);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, GBL_CX, 156, E84_FONT_72I, buf,
                         s->torque_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
    }

    e84_fast_render_gball(canvas, stride, dl, GBL_CX, GBL_CY, GBL_R, E84_HEX(0x45cfff));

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

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_07 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "07", "audi_rs_runway", "RS RUNWAY", "Audi RS Runway HUD Refined",
    E84_THEME_CAT_CLUSTER, 0xe60012u,
    NULL, t07_bake, t07_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_07; }
