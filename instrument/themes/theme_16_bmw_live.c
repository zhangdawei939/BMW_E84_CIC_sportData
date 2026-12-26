#include "e84_theme_abi.h"
#include <stdio.h>

static void t16_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    int32_t y0 = 76, h0 = 348, w = 374, gap = 18;
    int32_t x0 = E84_SAFE_X + 4, x1 = x0 + w + gap, x2 = x1 + w + gap;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b101b), E84_HEX(0x04060b), false);
    api->bg_m_stripes(E84_SAFE_X + 8.0, E84_SAFE_Y + 8.0, 9.0, 17.0, 5.0);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 48, E84_SAFE_Y + 17, E84_FONT_13B,
                   "LIVE VEHICLE  `  M PERFORMANCE DATA", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "16", "BMW LIVE", E84_HEX(0x00a0e9), true);

    api->fill_rr(api->buf->bg, E84_GFX_W, x0, y0, w, h0, 14, E84_HEX(0x0f1624), 224u, E84_HEX(0x00a0e9), 72u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 20, y0 + 26, E84_FONT_11B, "POWERTRAIN", E84_HEX(0x00a0e9));
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 20, y0 + 174, E84_FONT_11B, "ENGINE SPEED", E84_HEX(0x94a3b8));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, x0 + 20, y0 + 230, w - 40, 1, E84_HEX(0xffffff), 20u);
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 20, y0 + 258, E84_FONT_11B, "VEHICLE SPEED", E84_HEX(0x94a3b8));
    api->bg_m_stripes((double)(x0 + 20), (double)(y0 + h0 - 24), 22.0, 6.0, 4.0);

    api->fill_rr(api->buf->bg, E84_GFX_W, x1, y0, w, h0, 14, E84_HEX(0x0f1624), 224u, E84_HEX(0xffffff), 36u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x1 + 20, y0 + 26, E84_FONT_11B, "CHASSIS & INPUTS", E84_HEX(0x00a0e9));
    api->bg_gplot(x1 + w / 2, y0 + 114, 62, E84_HEX(0x00a0e9), 102u);

    api->fill_rr(api->buf->bg, E84_GFX_W, x2, y0, w, h0, 14, E84_HEX(0x0f1624), 224u, E84_HEX(0xffffff), 36u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 20, y0 + 26, E84_FONT_11B, "THERMAL HEALTH", E84_HEX(0x00a0e9));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 20, y0 + 72, E84_FONT_11B, "ENGINE OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 20, y0 + 164, E84_FONT_11B, "COOLANT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 20, y0 + 256, E84_FONT_11B, "INTAKE IAT", E84_HEX(0x94a3b8));
    api->reset_and_blit_bg(canvas, stride);
}

static void bmw_live_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t x2, int32_t w, int32_t ty, int32_t val, int32_t vmin, int32_t vmax,
                          int32_t hot, int32_t warm, int32_t cold, bool valid) {
    char b[16];
    uint32_t c = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf8fafc)) : E84_HEX(0x475569);
    const char *badge = !valid ? "N/A" : (val >= hot ? "HOT" : (val <= cold ? "COLD" : "OK"));
    api->restore_box(fb, stride, dl, x2 + 126, ty - 2, 232, 34);
    api->fill_rr(fb, stride, x2 + 128, ty, 52, 20, 10, E84_HEX(0xffffff), 20u, c, 255u, 1);
    api->text_center(fb, stride, x2 + 154, ty + 10, E84_FONT_11B, badge, c);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    api->text_right(fb, stride, x2 + w - 20, ty + 14, E84_FONT_30B, b, c);
    api->restore_box(fb, stride, dl, x2 + 20, ty + 40, w - 40, 12);
    api->fill_rr(fb, stride, x2 + 20, ty + 42, w - 40, 8, 4, E84_HEX(0xffffff), 20u, 0u, 0u, 0);
    if (valid) {
        int32_t fw = ((w - 40) * (val - vmin)) / (vmax - vmin);
        if (fw < 16) fw = 16;
        if (fw > w - 40) fw = w - 40;
        api->fill_rr(fb, stride, x2 + 20, ty + 42, fw, 8, 4, c, 255u, 0u, 0u, 0);
    }
}

static void t16_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[48], gtxt[4];
    int32_t y0 = 76, w = 374, gap = 18;
    int32_t x0 = E84_SAFE_X + 4, x1 = x0 + w + gap, x2 = x1 + w + gap;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, x0 + w - 82, y0 + 14, 66, 28);
        api->text_right(canvas, stride, x0 + w - 20, y0 + 28, E84_FONT_24B, gtxt,
                        flash ? E84_HEX(0xe2231a) : E84_HEX(0xffffff));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        int32_t px;
        api->restore_box(canvas, stride, dl, x0 + 18, y0 + 56, 250, 62);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, x0 + 20, y0 + 88, E84_FONT_52I, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
        snprintf(buf, sizeof(buf), "Nm  /  %d", (int)trq_max);
        api->text_left(canvas, stride, x0 + 150, y0 + 100, E84_FONT_13B, buf, E84_HEX(0x94a3b8));

        api->restore_box(canvas, stride, dl, x0 + 20, y0 + 128, w - 40, 16);
        api->fill_rr(canvas, stride, x0 + 20, y0 + 130, w - 40, 12, 6, E84_HEX(0xffffff), 20u, 0u, 0u, 0);
        if (s->torque_valid && trq_k > 0) {
            int32_t bw = ((w - 40) * trq_k) / trq_max;
            if (bw > w - 40) bw = w - 40;
            for (px = 0; px < bw; ++px) {
                double f = (double)px / (double)(w - 40);
                uint32_t gc = (f < 0.7) ? api->lerp_col(E84_HEX(0x00a0e9), E84_HEX(0x1d3c8f), f / 0.7)
                                        : api->lerp_col(E84_HEX(0x1d3c8f), E84_HEX(0xe2231a), (f - 0.7) / 0.3);
                api->fill_rect(canvas, stride, x0 + 20 + px, y0 + 130, 1, 12, gc);
            }
        }
    }
    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        api->restore_box(canvas, stride, dl, x0 + 180, y0 + 158, 178, 30);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "-- RPM");
        api->text_right(canvas, stride, x0 + w - 20, y0 + 174, E84_FONT_24B, buf,
                        shift_on ? E84_HEX(0xe2231a) : E84_HEX(0xf8fafc));
        api->restore_box(canvas, stride, dl, x0 + 20, y0 + 194, w - 40, 14);
        api->fill_rr(canvas, stride, x0 + 20, y0 + 196, w - 40, 10, 5, E84_HEX(0xffffff), 20u, 0u, 0u, 0);
        if (s->rpm_valid && s->rpm > 0u) {
            int32_t bw = ((w - 40) * (int32_t)s->rpm) / 8000;
            if (bw > w - 40) bw = w - 40;
            api->fill_rr(canvas, stride, x0 + 20, y0 + 196, bw, 10, 5,
                         shift_on ? E84_HEX(0xe2231a) : E84_HEX(0x00a0e9), 255u, 0u, 0u, 0);
        }
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, x0 + 170, y0 + 242, 188, 36);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u km/h", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "-- km/h");
        api->text_right(canvas, stride, x0 + w - 20, y0 + 260, E84_FONT_30B, buf, E84_HEX(0xf8fafc));
    }

    api->render_gplot(canvas, stride, dl, x1 + w / 2, y0 + 114, 62, s, E84_HEX(0x00a0e9));
    if (!b->primed || ctx->force_full || b->g_tot_x100 != s->g_total_x100 || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, x1 + 20, y0 + 182, w - 40, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "CUR %.2fG  `  MAX %.2fG",
                                 (double)s->g_total_x100 / 100.0, (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "G --");
        api->text_center(canvas, stride, x1 + w / 2, y0 + 194, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }
    api->render_pedals(canvas, stride, dl, x1 + 22, y0 + 222, w - 44, s, E84_HEX(0x00a0e9), E84_HEX(0xe2231a), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, x1 + 22, y0 + 296, w - 44, s, E84_HEX(0x00a0e9), E84_HEX(0x94a3b8));

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            bmw_live_temp(api, canvas, stride, dl, x2, w, y0 + 62, oil, 50, 150, 128, 115, 78, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            bmw_live_temp(api, canvas, stride, dl, x2, w, y0 + 154, clt, 40, 130, 108, 100, 72, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            bmw_live_temp(api, canvas, stride, dl, x2, w, y0 + 246, iat, 0, 80, 50, 42, 10, s->iat.valid);
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_16 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "16", "bmw_id85_live", "BMW LIVE", "BMW iDrive 8.5 M Live Vehicle Data",
    E84_THEME_CAT_AUX, 0x00a0e9u,
    NULL, t16_bake, t16_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_16; }
