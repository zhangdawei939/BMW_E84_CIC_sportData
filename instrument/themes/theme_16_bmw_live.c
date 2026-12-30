#include "e84_theme_abi.h"
#include <stdio.h>

extern void e84_fast_bg_boost_trace(int32_t gx, int32_t gy, int32_t gw, int32_t gh);
extern void e84_fast_render_boost_trace(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                        int32_t gx, int32_t gy, int32_t gw, int32_t gh,
                                        const telemetry_snapshot_t *s, uint32_t col, uint32_t hot_col);

#define C_L3_FILL E84_HEX(0x5b6472)

/*
 * #16 BMW iDrive 8.5 M Live Data × #07 M Cyan Boost Trace inside 3-card layout
 */
static void t16_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    int32_t y0 = 76, h0 = 352, w = 374, gap = 18;
    int32_t x0 = E84_SAFE_X + 4, x1 = x0 + w + gap, x2 = x1 + w + gap;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b101b), E84_HEX(0x04060b), false);
    api->bg_glow(640.0, 240.0, 520.0, E84_HEX(0x00a0e9), 0.10);
    api->bg_m_stripes(E84_SAFE_X + 8.0, E84_SAFE_Y + 8.0, 9.0, 17.0, 5.0);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 48, E84_SAFE_Y + 17, E84_FONT_13B,
                   "LIVE VEHICLE  `  M PERFORMANCE DATA", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "16", "BMW LIVE", E84_HEX(0x00a0e9), true);

    /* Card 1: THERMAL HEALTH */
    api->fill_rr(api->buf->bg, E84_GFX_W, x0, y0, w, h0, 14, E84_HEX(0x0f1624), 228u, E84_HEX(0x00a0e9), 88u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 22, y0 + 28, E84_FONT_11B, "THERMAL HEALTH", E84_HEX(0x00a0e9));
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 22, y0 + 78, E84_FONT_11B, "ENGINE OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 22, y0 + 170, E84_FONT_11B, "COOLANT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x0 + 22, y0 + 262, E84_FONT_11B, "INTAKE IAT", E84_HEX(0x94a3b8));
    api->bg_m_stripes((double)(x0 + 22), (double)(y0 + h0 - 26), 24.0, 6.0, 4.0);

    /* Card 2: TURBO & CHASSIS (M Cyan Scrolling Boost Trace) */
    api->fill_rr(api->buf->bg, E84_GFX_W, x1, y0, w, h0, 14, E84_HEX(0x0f1624), 228u, E84_HEX(0xffffff), 38u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x1 + 22, y0 + 28, E84_FONT_11B, "TURBO & CHASSIS", E84_HEX(0x00a0e9));
    api->text_left(api->buf->bg, E84_GFX_W, x1 + 136, y0 + 74, E84_FONT_13B, "BAR", E84_HEX(0x00a0e9));
    api->text_right(api->buf->bg, E84_GFX_W, x1 + w - 22, y0 + 74, E84_FONT_11B, "TRACE", E84_HEX(0x94a3b8));
    e84_fast_bg_boost_trace(x1 + 44, y0 + 98, w - 64, 108);
    api->fill_rect_a(api->buf->bg, E84_GFX_W, x1 + 22, y0 + 222, w - 44, 1, E84_HEX(0xffffff), 24u);

    /* Card 3: POWERTRAIN */
    api->fill_rr(api->buf->bg, E84_GFX_W, x2, y0, w, h0, 14, E84_HEX(0x0f1624), 228u, E84_HEX(0xffffff), 38u, 1);
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 22, y0 + 28, E84_FONT_11B, "POWERTRAIN", E84_HEX(0x00a0e9));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 22, y0 + 61, E84_FONT_11B, "TORQUE", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, x2 + 290, y0 + 61, E84_FONT_11B, "GEAR", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 161, y0 + 132, E84_FONT_16B, "Nm", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 22, y0 + 211, E84_FONT_11B, "ENGINE SPEED", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, x2 + 22, y0 + 274, E84_FONT_11B, "VEHICLE SPEED", E84_HEX(0x94a3b8));
    api->bg_m_stripes((double)(x2 + 22), (double)(y0 + h0 - 26), 24.0, 6.0, 4.0);
    api->reset_and_blit_bg(canvas, stride);
}

static void bmw_live_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t x2, int32_t w, int32_t ty, int32_t val, int32_t vmin, int32_t vmax,
                          int32_t hot, int32_t warm, int32_t cold, bool valid) {
    char b[16];
    uint32_t c = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf8fafc)) : E84_HEX(0x475569);
    const char *badge = !valid ? "N/A" : (val >= hot ? "HOT" : (val <= cold ? "COLD" : "OK"));
    api->restore_box(fb, stride, dl, x2 + 126, ty - 15, 239, 32);
    api->fill_rr(fb, stride, x2 + 128, ty - 9, 46, 18, 9, E84_HEX(0xffffff), 16u, c, 200u, 1);
    api->text_center(fb, stride, x2 + 151, ty, E84_FONT_11B, badge, c);
    if (valid) {
        snprintf(b, sizeof(b), "%d", (int)val);
        api->text_right(fb, stride, x2 + w - 33, ty, E84_FONT_30B, b, c);
        api->text_right(fb, stride, x2 + w - 12, ty - 4, E84_FONT_16B, "~C", c);
    } else {
        api->text_right(fb, stride, x2 + w - 33, ty, E84_FONT_30B, "--", c);
    }
    api->restore_box(fb, stride, dl, x2 + 22, ty + 26, w - 44, 12);
    api->fill_rr(fb, stride, x2 + 22, ty + 28, w - 44, 8, 4, E84_HEX(0xffffff), 26u, 0u, 0u, 0);
    if (valid) {
        int32_t fw = ((w - 44) * (val - vmin)) / (vmax - vmin);
        if (fw < 14) fw = 14;
        if (fw > w - 44) fw = w - 44;
        api->fill_rr(fb, stride, x2 + 22, ty + 28, fw, 8, 4, c, 255u, 0u, 0u, 0);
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

    if (!b->primed || ctx->force_full) {
        api->restore_box(canvas, stride, dl, x2 + 230, y0 + 177, 126, 20);
        snprintf(buf, sizeof(buf), "SCALE  %d Nm", (int)trq_max);
        api->text_right(canvas, stride, x2 + w - 22, y0 + 187, E84_FONT_11B, buf, E84_HEX(0x94a3b8));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, x2 + 224, y0 + 71, 132, 84);
        api->fill_rr(canvas, stride, x2 + 228, y0 + 75, 124, 76, 9,
                     flash ? E84_HEX(0x2a0d12) : E84_HEX(0x0b1320), 255u,
                     flash ? E84_HEX(0xe2231a) : E84_HEX(0x00a0e9), 255u, 2);
        int32_t gcx = (gtxt[0] == 'P' && gtxt[1] == 'N') ? (x2 + 284) : (x2 + 286);
        api->text_center(canvas, stride, gcx, y0 + 113, E84_FONT_72I, gtxt,
                         !s->gear_valid ? E84_HEX(0x475569) : (flash ? E84_HEX(0xe2231a) : E84_HEX(0xf8fafc)));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, x2 + 18, y0 + 80, 140, 66);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        e84_font_id_t tfid = (buf[0] != 0 && buf[1] != 0 && buf[2] != 0 && buf[3] != 0) ? E84_FONT_52I : E84_FONT_72I;
        api->text_left(canvas, stride, x2 + 22, y0 + 113, tfid, buf,
                       s->torque_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));

        api->restore_box(canvas, stride, dl, x2 + 20, y0 + 163, 334, 14);
        api->fill_rr(canvas, stride, x2 + 22, y0 + 165, 330, 10, 5, E84_HEX(0xffffff), 26u, 0u, 0u, 0);
        if (s->torque_valid && trq_k > 0) {
            int32_t bw = (330 * trq_k) / trq_max;
            if (bw > 330) bw = 330;
            api->fill_rr(canvas, stride, x2 + 22, y0 + 165, bw < 10 ? 10 : bw, 10, 5, E84_HEX(0x00a0e9), 255u, 0u, 0u, 0);
        }
    }
    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        api->restore_box(canvas, stride, dl, x2 + 198, y0 + 197, 158, 28);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, x2 + 306, y0 + 211, E84_FONT_24B, buf,
                        shift_on ? E84_HEX(0xe2231a) : E84_HEX(0xf8fafc));
        api->text_right(canvas, stride, x2 + w - 22, y0 + 213, E84_FONT_16B, "RPM", E84_HEX(0x94a3b8));
        api->restore_box(canvas, stride, dl, x2 + 20, y0 + 230, 334, 11);
        api->fill_rr(canvas, stride, x2 + 22, y0 + 232, 330, 7, 3, E84_HEX(0xffffff), 26u, 0u, 0u, 0);
        if (s->rpm_valid && s->rpm > 0u) {
            int32_t bw = (330 * (int32_t)s->rpm) / 8000;
            if (bw > 330) bw = 330;
            api->fill_rr(canvas, stride, x2 + 22, y0 + 232, bw < 7 ? 7 : bw, 7, 3,
                         shift_on ? E84_HEX(0xe2231a) : C_L3_FILL, 255u, 0u, 0u, 0);
        }
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, x2 + 198, y0 + 260, 158, 28);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, x2 + 306, y0 + 274, E84_FONT_24B, buf, E84_HEX(0xf8fafc));
        api->text_right(canvas, stride, x2 + w - 22, y0 + 276, E84_FONT_16B, "km/h", E84_HEX(0x94a3b8));
        api->restore_box(canvas, stride, dl, x2 + 20, y0 + 293, 334, 11);
        api->fill_rr(canvas, stride, x2 + 22, y0 + 295, 330, 7, 3, E84_HEX(0xffffff), 26u, 0u, 0u, 0);
        if (s->speed_valid && s->speed_kmh > 0u) {
            int32_t bw = (330 * (int32_t)s->speed_kmh) / 260;
            if (bw > 330) bw = 330;
            api->fill_rr(canvas, stride, x2 + 22, y0 + 295, bw < 7 ? 7 : bw, 7, 3, C_L3_FILL, 255u, 0u, 0u, 0);
        }
    }

    int32_t tot_k = s->g_valid ? (int32_t)s->g_total_x100 : -1;
    int32_t pk_k  = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    if (!b->primed || ctx->force_full || b->g_tot_x100 != tot_k) {
        api->restore_box(canvas, stride, dl, x1 + 18, y0 + 44, 114, 44);
        if (s->g_valid) snprintf(buf, sizeof(buf), "%d.%02d", (int)(s->g_total_x100 / 100u), (int)(s->g_total_x100 % 100u));
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, x1 + 22, y0 + 66, E84_FONT_42I, buf,
                       !s->g_valid ? E84_HEX(0x64748b) : (s->g_total_x100 >= 110 ? E84_HEX(0xff5541) : E84_HEX(0xf8fafc)));
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, x1 + w - 134, y0 + 18, 114, 22);
        if (s->g_valid) snprintf(buf, sizeof(buf), "PK %d.%02d BAR", (int)(s->g_max_x100 / 100u), (int)(s->g_max_x100 % 100u));
        else snprintf(buf, sizeof(buf), "PK --");
        api->text_right(canvas, stride, x1 + w - 22, y0 + 28, E84_FONT_11B, buf, E84_HEX(0xfacc15));
    }
    e84_fast_render_boost_trace(canvas, stride, dl, x1 + 44, y0 + 98, w - 64, 108, s,
                                E84_HEX(0x00a0e9), E84_HEX(0xff5541));

    api->render_pedals(canvas, stride, dl, x1 + 22, y0 + 240, w - 44, s, E84_HEX(0x00a0e9), E84_HEX(0xe2231a), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, x1 + 22, y0 + 308, w - 44, s, E84_HEX(0x00a0e9), E84_HEX(0x94a3b8));

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            bmw_live_temp(api, canvas, stride, dl, x0, w, y0 + 78, oil, 50, 150, 128, 115, 78, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            bmw_live_temp(api, canvas, stride, dl, x0, w, y0 + 170, clt, 40, 130, 108, 100, 72, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            bmw_live_temp(api, canvas, stride, dl, x0, w, y0 + 262, iat, 0, 80, 50, 42, 10, s->iat.valid);
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_16 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "16", "bmw_id85_live", "BMW LIVE", "BMW iDrive 8.5 M Live Boost Trace",
    E84_THEME_CAT_AUX, 0x00a0e9u,
    NULL, t16_bake, t16_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_16; }
