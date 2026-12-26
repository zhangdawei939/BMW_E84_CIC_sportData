#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DIAL_SEGS 24
#define SEG_RPM 0
#define SEG_TRQ DIAL_SEGS

static void bake_gtr_dial(const e84_host_api_t *api, double cx, double cy, double r,
                          const char *title, const char *unit, double red_frac, uint32_t accent) {
    double a0 = M_PI * 0.78, a1 = M_PI * 2.22;
    api->bg_radial_disc(cx, cy, r, E84_HEX(0x0d1016), E84_HEX(0x0a0c10), E84_HEX(0x0a0c10));
    api->bg_aa_arc(cx, cy, r, 0.0, M_PI * 2.0, 2.0, E84_HEX(0xffffff), 64u);
    api->bg_aa_arc(cx, cy, r - 11.0, a0, a1, 8.0, E84_HEX(0xffffff), 24u);
    if (red_frac >= 0.0)
        api->bg_glow_arc(cx, cy, r - 11.0, a0 + red_frac * (a1 - a0), a1, 8.0, E84_HEX(0xe60012));
    api->bake_arc_segs(cx, cy, r - 15.0, r - 7.0, a0, a1, DIAL_SEGS, 0.015, E84_HEX(0xffffff), 8u);
    api->bg_ticks(cx, cy, r - 4.0, a0, a1, 8, 2, red_frac, false, E84_HEX(0xe2e8f0), E84_HEX(0xe60012), 24.0);
    api->text_center(api->buf->bg, E84_GFX_W, (int32_t)llround(cx), (int32_t)llround(cy - 28.0), E84_FONT_11B, title, E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, (int32_t)llround(cx), (int32_t)llround(cy + 38.0), E84_FONT_11B, unit, accent);
}

static void t10_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    int32_t hx = E84_SAFE_X + 6, hy = E84_SAFE_Y + 4;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x090b0f), E84_HEX(0x030406), true);
    api->fill_rr(api->buf->bg, E84_GFX_W, hx, hy, 196, 26, 3, E84_HEX(0xe60012), 255u, 0u, 0u, 0);
    api->text_center(api->buf->bg, E84_GFX_W, hx + 98, hy + 13, E84_FONT_11B, "CUSTOM MFD ` TRACK", E84_HEX(0xffffff));
    api->fill_rr(api->buf->bg, E84_GFX_W, hx + 204, hy, 146, 26, 3, E84_HEX(0xffffff), 20u, E84_HEX(0xffffff), 52u, 1);
    api->bg_oem_badge(slot_idx, slot_total, "10", "GTR MFD", E84_HEX(0xe60012), true);
    api->fill_rect_a(api->buf->bg, E84_GFX_W, hx, hy + 34, E84_SAFE_W - 12, 2, E84_HEX(0xffffff), 56u);

    bake_gtr_dial(api, 186.0, 198.0, 96.0, "ENGINE RPM", "1/min", 7000.0 / 8000.0, E84_HEX(0xffffff));
    bake_gtr_dial(api, 406.0, 198.0, 96.0, "TORQUE", "Nm", -1.0, E84_HEX(0xf59e0b));

    api->fill_rect_a(api->buf->bg, E84_GFX_W, 536, 86, 1, 346, E84_HEX(0xffffff), 36u);
    api->text_left(api->buf->bg, E84_GFX_W, 562, 108, E84_FONT_11B, "SPEED", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 748, 188, E84_FONT_13B, "KM/H", E84_HEX(0x94a3b8));
    api->fill_rr(api->buf->bg, E84_GFX_W, 790, 102, 104, 104, 4, E84_HEX(0xe60012), 255u, E84_HEX(0xffffff), 255u, 2);
    api->text_center(api->buf->bg, E84_GFX_W, 842, 120, E84_FONT_11B, "GEAR", E84_HEX(0xf1f5f9));

    api->text_left(api->buf->bg, E84_GFX_W, 562, 246, E84_FONT_11B, "WATER TEMP", E84_HEX(0xcbd5e1));
    api->text_left(api->buf->bg, E84_GFX_W, 562, 308, E84_FONT_11B, "OIL TEMP", E84_HEX(0xcbd5e1));
    api->text_left(api->buf->bg, E84_GFX_W, 562, 370, E84_FONT_11B, "INTAKE IAT", E84_HEX(0xcbd5e1));

    api->fill_rect_a(api->buf->bg, E84_GFX_W, 924, 86, 1, 346, E84_HEX(0xffffff), 36u);
    api->text_center(api->buf->bg, E84_GFX_W, 1072, 108, E84_FONT_11B, "ACCELERATION G", E84_HEX(0xffffff));
    api->bg_gplot(1072, 232, 98, E84_HEX(0xffffff), 82u);
    api->fill_rr(api->buf->bg, E84_GFX_W, 982, 386, 180, 30, 4, E84_HEX(0xe60012), 42u, E84_HEX(0xe60012), 255u, 1);
    api->reset_and_blit_bg(canvas, stride);
}

static void gtr_temp_row(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                         int32_t y, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    uint32_t col = valid ? api->temp_col(val, hot, warm, E84_HEX(0xffffff)) : E84_HEX(0x475569);
    api->restore_box(fb, stride, dl, 760, y - 15, 136, 30);
    if (valid) snprintf(b, sizeof(b), "%d ~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    api->text_right(fb, stride, 894, y, E84_FONT_24B, b, col);
    api->restore_box(fb, stride, dl, 562, y + 17, 332, 9);
    api->fill_rr(fb, stride, 562, y + 18, 332, 7, 2, E84_HEX(0xffffff), 22u, 0u, 0u, 0);
    if (valid) {
        int32_t fw = (332 * (val - vmin)) / (vmax - vmin);
        if (fw < 16) fw = 16;
        if (fw > 332) fw = 332;
        api->fill_rr(fb, stride, 562, y + 18, fw, 7, 2, col, 255u, 0u, 0u, 0);
    }
}

static void t10_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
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
    int32_t hx = E84_SAFE_X + 6, hy = E84_SAFE_Y + 4;
    (void)st;

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        api->restore_box(canvas, stride, dl, hx + 206, hy + 2, 142, 22);
        api->fill_rr(canvas, stride, hx + 204, hy, 146, 26, 3, E84_HEX(0xffffff), 20u, E84_HEX(0xffffff), 52u, 1);
        api->text_center(canvas, stride, hx + 277, hy + 13, E84_FONT_11B,
                         (ctx->bus_mode == (uint32_t)BUS_MODE_HYBRID_UDS) ? "CAN ` UDS 1Hz" : "PASSIVE K-CAN",
                         E84_HEX(0xcbd5e1));
    }
    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        uint32_t rc = shift_on ? E84_HEX(0xe60012) : E84_HEX(0xffffff);
        lit = s->rpm_valid ? (int32_t)((s->rpm * DIAL_SEGS + 4000u) / 8000u) : 0;
        if (lit > DIAL_SEGS) lit = DIAL_SEGS;
        for (i = 0; i < DIAL_SEGS; ++i)
            api->update_seg(canvas, stride, dl, SEG_RPM + i, (i < lit) ? rc : 0u);
        api->restore_box(canvas, stride, dl, 128, 190, 116, 36);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 186, 206, E84_FONT_30B, buf, s->rpm_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        lit = (s->torque_valid && trq_k > 0) ? (int32_t)((trq_k * DIAL_SEGS + trq_max / 2) / trq_max) : 0;
        if (lit > DIAL_SEGS) lit = DIAL_SEGS;
        for (i = 0; i < DIAL_SEGS; ++i)
            api->update_seg(canvas, stride, dl, SEG_TRQ + i, (i < lit) ? E84_HEX(0xf59e0b) : 0u);
        api->restore_box(canvas, stride, dl, 348, 190, 116, 36);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 406, 206, E84_FONT_30B, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    api->render_pedals(canvas, stride, dl, 84, 326, 424, s, E84_HEX(0xffffff), E84_HEX(0xe60012), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 84, 396, 424, s, E84_HEX(0xe60012), E84_HEX(0x94a3b8));

    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 558, 122, 184, 86);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 562, 166, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 796, 134, 92, 62);
        api->fill_rect(canvas, stride, 796, 134, 92, 62, E84_HEX(0xe60012));
        api->text_center(canvas, stride, 842, 164, E84_FONT_52I, gtxt, E84_HEX(0xffffff));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt)
            gtr_temp_row(api, canvas, stride, dl, 246, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->oil != oil)
            gtr_temp_row(api, canvas, stride, dl, 308, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            gtr_temp_row(api, canvas, stride, dl, 370, iat, 0, 80, 50, 42, s->iat.valid);
    }

    api->render_gplot(canvas, stride, dl, 1072, 232, 98, s, E84_HEX(0xe60012));
    if (!b->primed || ctx->force_full || b->g_lat_x100 != s->g_lat_x100 || b->g_lon_x100 != s->g_lon_x100) {
        api->restore_box(canvas, stride, dl, 948, 348, 248, 28);
        if (s->g_valid) {
            snprintf(buf, sizeof(buf), "LAT %+.2fG", (double)s->g_lat_x100 / 100.0);
            api->text_left(canvas, stride, 956, 362, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
            snprintf(buf, sizeof(buf), "LON %+.2fG", (double)s->g_lon_x100 / 100.0);
            api->text_right(canvas, stride, 1188, 362, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
        } else {
            api->text_left(canvas, stride, 956, 362, E84_FONT_13B, "LAT --", E84_HEX(0x64748b));
            api->text_right(canvas, stride, 1188, 362, E84_FONT_13B, "LON --", E84_HEX(0x64748b));
        }
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 986, 390, 172, 22);
        api->fill_rr(canvas, stride, 982, 386, 180, 30, 4, E84_HEX(0xe60012), 42u, E84_HEX(0xe60012), 255u, 1);
        if (s->g_valid) snprintf(buf, sizeof(buf), "PEAK %.2f G", (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "PEAK --");
        api->text_center(canvas, stride, 1072, 402, E84_FONT_13B, buf, E84_HEX(0xffffff));
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_10 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "10", "nissan_gtr_mfd", "GTR MFD", "Nissan GT-R R35 Polyphony MFD",
    E84_THEME_CAT_AUX, 0xe60012u,
    NULL, t10_bake, t10_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_10; }
