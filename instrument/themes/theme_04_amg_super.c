#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DIAL_CX 640
#define DIAL_CY 248
#define DIAL_R  186
#define ARC_SEGS 40

static void t04_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const double bp[7] = {0.0, 0.15, 0.30, 0.50, 0.68, 0.85, 1.0};
    static const uint32_t bc[7] = {
        E84_HEX(0x9aa5b4), E84_HEX(0xe8eef6), E84_HEX(0x3a424e),
        E84_HEX(0x788394), E84_HEX(0xd5dde8), E84_HEX(0x2a303a), E84_HEX(0x9aa5b4)
    };
    double a0 = M_PI * 0.72, a1 = M_PI * 2.28;
    int sl;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0d1016), E84_HEX(0x040507), true);
    api->bg_glow(DIAL_CX, 244.0, 300.0, E84_HEX(0xe10600), 0.22);
    for (sl = 0; sl < 5; ++sl) {
        double sx = E84_SAFE_X + 12.0 + sl * 9.0;
        double qx[4] = {sx + 5.0, sx + 9.0, sx + 4.0, sx};
        double qy[4] = {E84_SAFE_Y + 8.0, E84_SAFE_Y + 8.0, E84_SAFE_Y + 22.0, E84_SAFE_Y + 22.0};
        api->bg_poly_fill(qx, qy, 4, (sl == 4) ? E84_HEX(0xe10600) : E84_HEX(0xcbd5e1));
    }
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 64, E84_SAFE_Y + 16, E84_FONT_13B, "AMG  SUPERSPORT", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "04", "AMG SUPER", E84_HEX(0xe10600), true);

    api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x181c24), E84_HEX(0x0b0d12), E84_HEX(0x040507));
    api->bg_metallic_bezel(DIAL_CX, DIAL_CY, DIAL_R, 9.0, bp, bc, 7);
    api->bg_glow_arc(DIAL_CX, DIAL_CY, DIAL_R - 18.0, a0 + (7000.0 / 8000.0) * (a1 - a0), a1, 8.0, E84_HEX(0xe10600));
    api->bg_ticks(DIAL_CX, DIAL_CY, DIAL_R - 12.0, a0, a1, 8, 5, 7000.0 / 8000.0, true, E84_HEX(0xe5ecf5), E84_HEX(0xff2a2a), 36.0);
    api->bake_arc_segs(DIAL_CX, DIAL_CY, DIAL_R - 22.0, DIAL_R - 14.0, a0, a1, ARC_SEGS, 0.012, E84_HEX(0xffffff), 12u);
    api->bake_needle_lut(a0, a1);
    api->bg_radial_disc(DIAL_CX, DIAL_CY, 98.0, E84_HEX(0x080a0e), E84_HEX(0x080a0e), E84_HEX(0x080a0e));
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 98.0, 0.0, M_PI * 2.0, 1.5, E84_HEX(0xffffff), 36u);
    api->text_center(api->buf->bg, E84_GFX_W, DIAL_CX, DIAL_CY + 20, E84_FONT_11B, "KM/H", E84_HEX(0x94a3b8));

    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 18, 108, E84_FONT_11B, "WARM-UP", E84_HEX(0x94a3b8));
    api->fill_rect(api->buf->bg, E84_GFX_W, E84_SAFE_X + 18, 120, 32, 2, E84_HEX(0xe10600));
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 18, 148, E84_FONT_11B, "ENGINE OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 18, 212, E84_FONT_11B, "COOLANT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 18, 276, E84_FONT_11B, "INTAKE IAT", E84_HEX(0x94a3b8));

    api->text_left(api->buf->bg, E84_GFX_W, 918, 108, E84_FONT_11B, "ENGINE DATA & G-METER", E84_HEX(0x94a3b8));
    api->fill_rect(api->buf->bg, E84_GFX_W, 918, 120, 32, 2, E84_HEX(0xe10600));
    api->bg_gplot(980, 194, 52, E84_HEX(0xe10600), 115u);
    api->text_left(api->buf->bg, E84_GFX_W, 1058, 154, E84_FONT_11B, "TORQUE", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 1154, 200, E84_FONT_13B, "Nm", E84_HEX(0xe10600));
    api->reset_and_blit_bg(canvas, stride);
}

static void draw_warmup_bar(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                            int32_t x, int32_t y, int32_t val, int32_t vmin, int32_t vmax,
                            int32_t hot, int32_t warm, bool valid) {
    char b[16];
    uint32_t col = valid ? api->temp_col(val, hot, warm, E84_HEX(0xe2e8f0)) : E84_HEX(0x475569);
    api->restore_box(fb, stride, dl, x + 150, y - 16, 138, 30);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    api->text_right(fb, stride, x + 286, y, E84_FONT_24B, b, col);
    api->restore_box(fb, stride, dl, x, y + 17, 286, 8);
    api->fill_rr(fb, stride, x, y + 18, 286, 6, 3, E84_HEX(0xffffff), 22u, 0u, 0u, 0);
    if (valid) {
        int32_t fw = (286 * (val - vmin)) / (vmax - vmin);
        if (fw < 14) fw = 14;
        if (fw > 286) fw = 286;
        api->fill_rr(fb, stride, x, y + 18, fw, 6, 3, col, 255u, 0u, 0u, 0);
    }
}

static void t04_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[32], gtxt[4];
    int32_t i, lit;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        uint32_t ac = shift_on ? E84_HEX(0xff1e27) : E84_HEX(0xd8e1ec);
        lit = s->rpm_valid ? (int32_t)((s->rpm * ARC_SEGS + 4000u) / 8000u) : 0;
        if (lit > ARC_SEGS) lit = ARC_SEGS;
        for (i = 0; i < ARC_SEGS; ++i)
            api->update_seg(canvas, stride, dl, i, (i < lit) ? ac : 0u);
        if (s->rpm_valid) {
            int32_t step = (int32_t)((s->rpm * E84_NEEDLE_STEPS) / 8000u);
            api->update_needle(canvas, stride, dl, DIAL_CX, DIAL_CY, 99, DIAL_R - 20, step, E84_HEX(0xff1e27), E84_HEX(0xffffff));
        }
        api->restore_box(canvas, stride, dl, DIAL_CX - 66, DIAL_CY + 112, 132, 24);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "-- RPM");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 124, E84_FONT_16B, buf, E84_HEX(0xcbd5e1));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, DIAL_CX - 82, DIAL_CY - 60, 164, 72);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY - 22, E84_FONT_72I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, DIAL_CX - 40, DIAL_CY + 34, 80, 44);
        api->fill_rr(canvas, stride, DIAL_CX - 38, DIAL_CY + 36, 76, 40, 6,
                     flash ? E84_HEX(0xe10600) : E84_HEX(0x141820), 255u, E84_HEX(0xe10600), 255u, 2);
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 57, E84_FONT_30B, gtxt, s->gear_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_warmup_bar(api, canvas, stride, dl, E84_SAFE_X + 18, 148, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_warmup_bar(api, canvas, stride, dl, E84_SAFE_X + 18, 212, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_warmup_bar(api, canvas, stride, dl, E84_SAFE_X + 18, 276, iat, 0, 80, 50, 42, s->iat.valid);
    }
    api->render_steer(canvas, stride, dl, E84_SAFE_X + 18, 356, 286, s, E84_HEX(0xe10600), E84_HEX(0x94a3b8));
    api->render_gplot(canvas, stride, dl, 980, 194, 52, s, E84_HEX(0xe10600));
    if (!b->primed || ctx->force_full || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 1054, 220, 130, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "MAX %.2fG", (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "MAX --");
        api->text_left(canvas, stride, 1058, 232, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 1054, 168, 96, 44);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 1058, 190, E84_FONT_42I, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
        api->restore_box(canvas, stride, dl, 918, 267, 286, 9);
        api->fill_rr(canvas, stride, 918, 268, 286, 7, 3, E84_HEX(0xffffff), 22u, 0u, 0u, 0);
        if (s->torque_valid && trq_k > 0) {
            int32_t fw = (286 * trq_k) / trq_max;
            if (fw > 286) fw = 286;
            api->fill_rr(canvas, stride, 918, 268, fw, 7, 3, E84_HEX(0xe10600), 255u, 0u, 0u, 0);
        }
    }
    api->render_pedals(canvas, stride, dl, 918, 304, 286, s, E84_HEX(0xe2e8f0), E84_HEX(0xe10600), E84_HEX(0x94a3b8));

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_04 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "04", "amg_supersport", "AMG SUPER", "Mercedes-AMG MBUX Supersport",
    E84_THEME_CAT_CLUSTER, 0xe10600u,
    NULL, t04_bake, t04_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_04; }
