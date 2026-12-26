#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#define MC_CELLS 44

static void t09_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    double rx = (double)(E84_SAFE_X + 8);
    double rw = (double)(E84_SAFE_W - 16);
    double ry = 82.0;
    double cw = (rw - (double)(MC_CELLS - 1) * 4.0) / (double)MC_CELLS;
    int i, m;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b0c10), E84_HEX(0x030406), true);
    api->bg_glow(640.0, 125.0, 420.0, E84_HEX(0xff8000), 0.12);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 8, E84_SAFE_Y + 14, E84_FONT_11B,
                   "TRACK MODE  `  SLIM TELEMETRY", E84_HEX(0xff8000));
    api->bg_oem_badge(slot_idx, slot_total, "09", "MCLAREN", E84_HEX(0xff8000), true);

    for (i = 0; i < MC_CELLS; ++i) {
        double f = (double)i / (double)(MC_CELLS - 1);
        double h_cell = 18.0 + pow(f, 1.8) * 26.0;
        double x0 = rx + (double)i * (cw + 4.0);
        double y0 = ry + 44.0 - h_cell;
        double px[4] = {x0, x0 + cw, x0 + cw, x0};
        double py[4] = {y0, y0, ry + 44.0, ry + 44.0};
        (void)api->bake_quad_seg(px, py, E84_HEX(0xffffff), 20u);
    }
    for (m = 0; m <= 8; ++m) {
        char b[16];
        int32_t mx = (int32_t)llround(rx + ((double)m / 8.0) * rw);
        uint32_t col = (m >= 7) ? E84_HEX(0xff2d20) : E84_HEX(0x94a3b8);
        snprintf(b, sizeof(b), "%d", m);
        if (m == 0) api->text_left(api->buf->bg, E84_GFX_W, mx, (int32_t)(ry + 58.0), E84_FONT_11B, b, col);
        else if (m == 8) api->text_right(api->buf->bg, E84_GFX_W, mx, (int32_t)(ry + 58.0), E84_FONT_11B, b, col);
        else api->text_center(api->buf->bg, E84_GFX_W, mx, (int32_t)(ry + 58.0), E84_FONT_11B, b, col);
    }

    api->text_center(api->buf->bg, E84_GFX_W, 315, 304, E84_FONT_13B, "KM/H", E84_HEX(0x94a3b8));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, E84_SAFE_X + 8, 338, E84_SAFE_W - 16, 2, E84_HEX(0xff8000), 90u);
    api->bg_gplot(640, 392, 34, E84_HEX(0xff8000), 102u);
    api->text_center(api->buf->bg, E84_GFX_W, 928, 372, E84_FONT_11B, "CLT", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 1026, 372, E84_FONT_11B, "OIL", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 1124, 372, E84_FONT_11B, "IAT", E84_HEX(0x94a3b8));
    api->reset_and_blit_bg(canvas, stride);
}

static void t09_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[48], gtxt[4];
    int32_t i, lit;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        lit = s->rpm_valid ? (int32_t)((s->rpm * MC_CELLS + 4000u) / 8000u) : 0;
        if (lit > MC_CELLS) lit = MC_CELLS;
        for (i = 0; i < MC_CELLS; ++i) {
            double f = (double)i / (double)(MC_CELLS - 1);
            uint32_t col = (i >= lit) ? 0u :
                           (f >= (double)ctx->rpm_redline / 8000.0 ? E84_HEX(0xff2d20) :
                           (f >= (double)ctx->rpm_shift_flash / 8000.0 ? E84_HEX(0xffb000) : E84_HEX(0xff8000)));
            api->update_seg(canvas, stride, dl, i, col);
        }
        api->restore_box(canvas, stride, dl, 825, 190, 280, 92);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 965, 236, E84_FONT_96I, buf,
                         shift_on ? E84_HEX(0xff2d20) : E84_HEX(0xe2e8f0));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 835, 290, 260, 28);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "RPM  `  TRQ %d Nm", (int)trq_k);
        else snprintf(buf, sizeof(buf), "RPM  `  TRQ -- Nm");
        api->text_center(canvas, stride, 965, 304, E84_FONT_13B, buf, E84_HEX(0xff8000));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 175, 184, 280, 104);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 315, 236, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x3f4754));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 540, 160, 200, 156);
        api->fill_rr(canvas, stride, 542, 162, 196, 152, 8,
                     flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000),
                     flash ? 56u : 22u,
                     flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000), 255u, 3);
        api->text_center(canvas, stride, 640, 240, E84_FONT_96I, gtxt,
                         s->gear_valid ? (flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000)) : E84_HEX(0x3f4754));
    }

    api->render_pedals(canvas, stride, dl, E84_SAFE_X + 8, 358, 260, s, E84_HEX(0xff8000), E84_HEX(0xff2d20), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, E84_SAFE_X + 304, 376, 220, s, E84_HEX(0xff8000), E84_HEX(0x94a3b8));
    api->render_gplot(canvas, stride, dl, 640, 392, 34, s, E84_HEX(0xff8000));
    if (!b->primed || ctx->force_full || b->g_tot_x100 != s->g_total_x100 || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 686, 378, 178, 28);
        if (s->g_valid) snprintf(buf, sizeof(buf), "%.2fG / MAX %.2f", (double)s->g_total_x100 / 100.0, (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 775, 392, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, 882, 384, 92, 32);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 928, 400, E84_FONT_24B, buf,
                             s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, 980, 384, 92, 32);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 1026, 400, E84_FONT_24B, buf,
                             s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, 1078, 384, 92, 32);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 1124, 400, E84_FONT_24B, buf,
                             s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_09 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "09", "mclaren_720s", "MCLAREN", "McLaren 720S Folding Track Strip",
    E84_THEME_CAT_CLUSTER, 0xff8000u,
    NULL, t09_bake, t09_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_09; }
