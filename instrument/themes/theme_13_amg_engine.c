#include "e84_theme_abi.h"
#include <stdio.h>

static void t13_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    int32_t c1x = E84_SAFE_X + 12, i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0c1017), E84_HEX(0x040507), true);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 10, E84_SAFE_Y + 16, E84_FONT_13B,
                   "AMG PERFORMANCE  `  ENGINE DATA & WARM-UP", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "13", "AMG ENGINE", E84_HEX(0xe10600), true);
    api->fill_rect_a(api->buf->bg, E84_GFX_W, E84_SAFE_X, E84_SAFE_Y + 32, E84_SAFE_W, 2, E84_HEX(0xe10600), 140u);

    api->text_left(api->buf->bg, E84_GFX_W, c1x, 92, E84_FONT_11B, "WARM-UP", E84_HEX(0x94a3b8));
    for (i = 0; i < 3; ++i) {
        int32_t bx = c1x + 18 + i * 108;
        api->fill_rr(api->buf->bg, E84_GFX_W, bx + 20, 126, 26, 210, 13,
                     E84_HEX(0xffffff), 18u, E84_HEX(0xffffff), 36u, 1);
        api->text_center(api->buf->bg, E84_GFX_W, bx + 33, 390, E84_FONT_11B,
                         i == 0 ? "OIL" : (i == 1 ? "CLT" : "IAT"), E84_HEX(0x94a3b8));
    }

    api->fill_rect_a(api->buf->bg, E84_GFX_W, 424, 86, 1, 336, E84_HEX(0xffffff), 30u);
    api->text_left(api->buf->bg, E84_GFX_W, 450, 92, E84_FONT_11B, "ENGINE DATA", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 450, 134, E84_FONT_11B, "TORQUE (PEAK HOLD)", E84_HEX(0xcbd5e1));
    api->text_left(api->buf->bg, E84_GFX_W, 450, 214, E84_FONT_11B, "ENGINE SPEED", E84_HEX(0xcbd5e1));

    api->fill_rect_a(api->buf->bg, E84_GFX_W, 884, 86, 1, 336, E84_HEX(0xffffff), 30u);
    api->text_center(api->buf->bg, E84_GFX_W, 1052, 92, E84_FONT_11B, "G-METER", E84_HEX(0x94a3b8));
    api->bg_gplot(1052, 226, 102, E84_HEX(0xe10600), 115u);
    api->reset_and_blit_bg(canvas, stride);
}

static void draw_therm(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                       int32_t bx, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    uint32_t c = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf8fafc)) : E84_HEX(0x475569);
    api->restore_box(fb, stride, dl, bx + 20, 126, 26, 210);
    api->fill_rr(fb, stride, bx + 20, 126, 26, 210, 13, E84_HEX(0xffffff), 18u, E84_HEX(0xffffff), 36u, 1);
    if (valid) {
        int32_t fh = (202 * (val - vmin)) / (vmax - vmin);
        if (fh < 14) fh = 14;
        if (fh > 202) fh = 202;
        api->fill_rr(fb, stride, bx + 24, 332 - fh, 18, fh, 9, c, 255u, 0u, 0u, 0);
    }
    api->restore_box(fb, stride, dl, bx - 6, 344, 78, 34);
    if (valid) snprintf(b, sizeof(b), "%d~", (int)val);
    else snprintf(b, sizeof(b), "--");
    api->text_center(fb, stride, bx + 33, 362, E84_FONT_24B, b, c);
}

static void t13_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[48], gtxt[4];
    int32_t c1x = E84_SAFE_X + 12, c2x = 450, c2w = 406;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    (void)st;

    if (!b->primed || ctx->force_full || trq_k > b->torque_peak) b->torque_peak = (trq_k > 0) ? trq_k : 0;

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_therm(api, canvas, stride, dl, c1x + 18, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_therm(api, canvas, stride, dl, c1x + 126, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_therm(api, canvas, stride, dl, c1x + 234, iat, 0, 80, 50, 42, s->iat.valid);
    }

    if (!b->primed || ctx->force_full || b->gear_key != gk || b->speed != spd_k) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, c2x + 190, 78, 220, 28);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%s  `  %u KM/H", gtxt, (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "%s  `  -- KM/H", gtxt);
        api->text_right(canvas, stride, c2x + c2w, 92, E84_FONT_16B, buf, E84_HEX(0xffffff));
    }

    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, c2x + 210, 114, 200, 38);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d Nm", (int)trq_k);
        else snprintf(buf, sizeof(buf), "-- Nm");
        api->text_right(canvas, stride, c2x + c2w, 134, E84_FONT_30B, buf,
                        (s->torque_valid && trq_k >= 280) ? E84_HEX(0xe10600) : E84_HEX(0xffffff));
        api->restore_box(canvas, stride, dl, c2x, 152, c2w, 34);
        api->fill_rr(canvas, stride, c2x, 158, c2w, 22, 4, E84_HEX(0xffffff), 20u, 0u, 0u, 0);
        if (s->torque_valid && trq_k > 0) {
            int32_t tw = (c2w * trq_k) / trq_max, px;
            if (tw > c2w) tw = c2w;
            for (px = 0; px < tw; ++px) {
                double f = (double)px / (double)c2w;
                uint32_t gc = (f < 0.75) ? api->lerp_col(E84_HEX(0x94a3b8), E84_HEX(0xf8fafc), f / 0.75)
                                         : api->lerp_col(E84_HEX(0xf8fafc), E84_HEX(0xe10600), (f - 0.75) / 0.25);
                api->fill_rect(canvas, stride, c2x + px, 158, 1, 22, gc);
            }
            int32_t pkw = (c2w * b->torque_peak) / trq_max;
            if (pkw > c2w - 4) pkw = c2w - 4;
            api->fill_rect(canvas, stride, c2x + pkw, 153, 4, 32, E84_HEX(0xe10600));
        }
    }

    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        api->restore_box(canvas, stride, dl, c2x + 210, 194, 200, 38);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "-- RPM");
        api->text_right(canvas, stride, c2x + c2w, 214, E84_FONT_30B, buf,
                        shift_on ? E84_HEX(0xe10600) : E84_HEX(0xffffff));
        api->restore_box(canvas, stride, dl, c2x, 236, c2w, 26);
        api->fill_rr(canvas, stride, c2x, 238, c2w, 22, 4, E84_HEX(0xffffff), 20u, 0u, 0u, 0);
        if (s->rpm_valid && s->rpm > 0u) {
            int32_t rw = (c2w * (int32_t)s->rpm) / 8000;
            if (rw > c2w) rw = c2w;
            api->fill_rr(canvas, stride, c2x, 238, rw, 22, 4,
                         shift_on ? E84_HEX(0xe10600) : E84_HEX(0xe2e8f0), 255u, 0u, 0u, 0);
        }
    }

    api->render_pedals(canvas, stride, dl, c2x, 290, c2w, s, E84_HEX(0xe2e8f0), E84_HEX(0xe10600), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, c2x, 366, c2w, s, E84_HEX(0xe10600), E84_HEX(0x94a3b8));
    api->render_gplot(canvas, stride, dl, 1052, 226, 102, s, E84_HEX(0xe10600));

    if (!b->primed || ctx->force_full || b->g_lat_x100 != s->g_lat_x100 || b->g_lon_x100 != s->g_lon_x100) {
        api->restore_box(canvas, stride, dl, 914, 344, 276, 28);
        if (s->g_valid) {
            snprintf(buf, sizeof(buf), "LAT %+.2fG", (double)s->g_lat_x100 / 100.0);
            api->text_left(canvas, stride, 922, 358, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
            snprintf(buf, sizeof(buf), "LON %+.2fG", (double)s->g_lon_x100 / 100.0);
            api->text_right(canvas, stride, 1182, 358, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
        } else {
            api->text_left(canvas, stride, 922, 358, E84_FONT_13B, "LAT --", E84_HEX(0x64748b));
            api->text_right(canvas, stride, 1182, 358, E84_FONT_13B, "LON --", E84_HEX(0x64748b));
        }
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 960, 382, 184, 28);
        if (s->g_valid) snprintf(buf, sizeof(buf), "PEAK  %.2f G", (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "PEAK  --");
        api->text_center(canvas, stride, 1052, 396, E84_FONT_16B, buf, E84_HEX(0xe10600));
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_13 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "13", "amg_mbux_engine", "AMG ENGINE", "Mercedes-AMG MBUX Center Performance",
    E84_THEME_CAT_AUX, 0xe10600u,
    NULL, t13_bake, t13_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_13; }
