#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern void e84_fast_bg_boost_trace(int32_t gx, int32_t gy, int32_t gw, int32_t gh);
extern void e84_fast_render_boost_trace(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                        int32_t gx, int32_t gy, int32_t gw, int32_t gh,
                                        const telemetry_snapshot_t *s, uint32_t col, uint32_t hot_col);
extern int32_t e84_fast_get_map_mbar(void);
extern int32_t e84_fast_get_baro_mbar(void);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);

static int32_t g_t10_last_map = -1, g_t10_last_baro = -1;

#define DIAL_SEGS 28
#define SEG_RPM   0
#define SEG_TRQ   DIAL_SEGS
#define TX 876
#define TY 84
#define TW 348
#define TH 344
#define GX (TX + 38)
#define GY (TY + 104)
#define GW (TW - 54)
#define GH 184

static void bake_gtr_dial(const e84_host_api_t *api, double cx, double cy, double r,
                          const char *title, const char *unit, double red_frac, uint32_t accent) {
    double a0 = (135.0 * M_PI) / 180.0, a1 = (405.0 * M_PI) / 180.0;
    api->bg_radial_disc(cx, cy, r, E84_HEX(0x0d1016), E84_HEX(0x0a0c10), E84_HEX(0x0a0c10));
    api->bg_aa_arc(cx, cy, r, 0.0, M_PI * 2.0, 2.5, E84_HEX(0x919baa), 175u);
    api->bake_arc_segs(cx, cy, r - 14.0, r - 6.0, a0, a1, DIAL_SEGS, 0.025, E84_HEX(0xffffff), 24u);
    (void)red_frac;
    api->text_center(api->buf->bg, E84_GFX_W, (int32_t)llround(cx), (int32_t)llround(cy - 28.0), E84_FONT_11B, title, E84_HEX(0xb4becd));
    api->text_center(api->buf->bg, E84_GFX_W, (int32_t)llround(cx), (int32_t)llround(cy + 32.0), E84_FONT_11B, unit, accent);
}

static void t10_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    int32_t hx = E84_SAFE_X + 4, hy = E84_SAFE_Y + 4;
    (void)st;
    api->reset_buf_state();
    g_t10_last_map = -1;
    g_t10_last_baro = -1;
    api->bg_backdrop(E84_HEX(0x0c0e13), E84_HEX(0x050608), true);
    api->bg_glow(640.0, 240.0, 480.0, E84_HEX(0xe60012), 0.06);
    api->fill_rr(api->buf->bg, E84_GFX_W, hx, hy, 206, 26, 3, E84_HEX(0xe60012), 255u, 0u, 0u, 0);
    api->text_center(api->buf->bg, E84_GFX_W, hx + 103, hy + 13, E84_FONT_11B, "CUSTOM MFD ` BOOST TRACE", E84_HEX(0xffffff));
    api->fill_rr(api->buf->bg, E84_GFX_W, hx + 214, hy, 140, 26, 3, E84_HEX(0xffffff), 18u, E84_HEX(0xffffff), 48u, 1);
    api->text_center(api->buf->bg, E84_GFX_W, hx + 284, hy + 13, E84_FONT_11B, "CAN ` LIVE", E84_HEX(0xcbd5e1));
    api->bg_oem_badge(slot_idx, slot_total, "10", "GTR MFD", E84_HEX(0xe60012), true);

    bake_gtr_dial(api, 170.0, 192.0, 86.0, "ENGINE RPM", "1/min", 7000.0 / 8000.0, E84_HEX(0xf8fafc));
    bake_gtr_dial(api, 382.0, 192.0, 86.0, "TORQUE", "Nm", -1.0, E84_HEX(0xf59e0b));

    api->text_left(api->buf->bg, E84_GFX_W, 520, 114, E84_FONT_11B, "SPEED", E84_HEX(0xb4becd));
    api->text_left(api->buf->bg, E84_GFX_W, 696, 188, E84_FONT_11B, "KM/H", E84_HEX(0xb4becd));
    api->fill_rr(api->buf->bg, E84_GFX_W, 746, 102, 104, 104, 4, E84_HEX(0xe60012), 255u, E84_HEX(0xffffff), 255u, 2);
    api->text_center(api->buf->bg, E84_GFX_W, 798, 120, E84_FONT_11B, "GEAR", E84_HEX(0xf1f5f9));

    api->text_left(api->buf->bg, E84_GFX_W, 520, 248, E84_FONT_11B, "WATER TEMP", E84_HEX(0xcbd5e1));
    api->text_left(api->buf->bg, E84_GFX_W, 520, 310, E84_FONT_11B, "OIL TEMP", E84_HEX(0xcbd5e1));
    api->text_left(api->buf->bg, E84_GFX_W, 520, 372, E84_FONT_11B, "INTAKE IAT", E84_HEX(0xcbd5e1));

    /* Full-height dedicated Haltech/LogR Boost Trace Card */
    api->fill_rr(api->buf->bg, E84_GFX_W, TX, TY, TW, TH, 8, E84_HEX(0x090b10), 242u, E84_HEX(0xe60012), 165u, 2);
    api->text_left(api->buf->bg, E84_GFX_W, TX + 16, TY + 22, E84_FONT_11B, "TURBO BOOST TRACE", E84_HEX(0xcbd5e1));
    api->text_right(api->buf->bg, E84_GFX_W, TX + TW - 16, TY + 22, E84_FONT_11B, "12:224205", E84_HEX(0x64748b));
    api->text_left(api->buf->bg, E84_GFX_W, TX + 148, TY + 74, E84_FONT_13B, "BAR", E84_HEX(0xe60012));
    api->fill_rr(api->buf->bg, E84_GFX_W, TX + TW - 114, TY + 46, 98, 38, 5, E84_HEX(0xe60012), 48u, E84_HEX(0xe60012), 220u, 1);
    api->text_center(api->buf->bg, E84_GFX_W, TX + TW - 65, TY + 58, E84_FONT_11B, "PEAK", E84_HEX(0xfacc15));
    e84_fast_bg_boost_trace(GX, GY, GW, GH);
    api->reset_and_blit_bg(canvas, stride);
}

static void gtr_temp_row(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                         int32_t y, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    uint32_t col = valid ? api->temp_col(val, hot, warm, E84_HEX(0xffffff)) : E84_HEX(0x475569);
    api->restore_box(fb, stride, dl, 718, y - 15, 134, 30);
    if (valid) snprintf(b, sizeof(b), "%d ~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    api->text_right(fb, stride, 850, y, E84_FONT_24B, b, col);
    api->restore_box(fb, stride, dl, 520, y + 17, 330, 9);
    api->fill_rr(fb, stride, 520, y + 18, 330, 7, 2, E84_HEX(0xffffff), 24u, 0u, 0u, 0);
    if (valid) {
        int32_t fw = (330 * (val - vmin)) / (vmax - vmin);
        if (fw < 14) fw = 14;
        if (fw > 330) fw = 330;
        api->fill_rr(fb, stride, 520, y + 18, fw, 7, 2, col, 255u, 0u, 0u, 0);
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
    int32_t tot_k = s->g_valid ? (int32_t)s->g_total_x100 : -1;
    int32_t pk_k  = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        uint32_t cols[DIAL_SEGS];
        uint32_t rc = shift_on ? E84_HEX(0xe60012) : E84_HEX(0xf8fafc);
        lit = s->rpm_valid ? (int32_t)((s->rpm * DIAL_SEGS + 4000u) / 8000u) : 0;
        if (lit > DIAL_SEGS) lit = DIAL_SEGS;
        for (i = 0; i < DIAL_SEGS; ++i)
            cols[i] = (i < lit) ? ((i >= 24) ? E84_HEX(0xe60012) : rc) : 0u;
        e84_fast_update_seg_group(canvas, stride, dl, SEG_RPM, DIAL_SEGS, cols);
        api->restore_box(canvas, stride, dl, 114, 180, 112, 34);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 170, 196, E84_FONT_30B, buf, s->rpm_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        uint32_t cols[DIAL_SEGS];
        lit = (s->torque_valid && trq_k > 0) ? (int32_t)((trq_k * DIAL_SEGS + trq_max / 2) / trq_max) : 0;
        if (lit > DIAL_SEGS) lit = DIAL_SEGS;
        for (i = 0; i < DIAL_SEGS; ++i)
            cols[i] = (i < lit) ? E84_HEX(0xf59e0b) : 0u;
        e84_fast_update_seg_group(canvas, stride, dl, SEG_TRQ, DIAL_SEGS, cols);
        api->restore_box(canvas, stride, dl, 326, 180, 112, 34);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 382, 196, E84_FONT_30B, buf, s->torque_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
    }
    api->render_pedals(canvas, stride, dl, 68, 324, 404, s, E84_HEX(0xf8fafc), E84_HEX(0xe60012), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 68, 396, 404, s, E84_HEX(0xe60012), E84_HEX(0x94a3b8));

    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 516, 124, 178, 86);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 520, 166, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 752, 134, 92, 62);
        api->fill_rect(canvas, stride, 752, 134, 92, 62, E84_HEX(0xe60012));
        api->text_center(canvas, stride, 798, 166, E84_FONT_52I, gtxt, E84_HEX(0xf8fafc));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt)
            gtr_temp_row(api, canvas, stride, dl, 248, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->oil != oil)
            gtr_temp_row(api, canvas, stride, dl, 310, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            gtr_temp_row(api, canvas, stride, dl, 372, iat, 0, 80, 50, 42, s->iat.valid);
    }

    if (!b->primed || ctx->force_full || b->g_tot_x100 != tot_k) {
        api->restore_box(canvas, stride, dl, TX + 14, TY + 40, 132, 50);
        if (s->g_valid) snprintf(buf, sizeof(buf), "%d.%02d", (int)(s->g_total_x100 / 100u), (int)(s->g_total_x100 % 100u));
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, TX + 16, TY + 64, E84_FONT_52I, buf,
                       !s->g_valid ? E84_HEX(0x64748b) : (s->g_total_x100 >= 110 ? E84_HEX(0xff463a) : E84_HEX(0xf8fafc)));

        api->restore_box(canvas, stride, dl, TX + 14, TY + 320, TW - 28, 10);
        api->fill_rect_a(canvas, stride, TX + 16, TY + 322, TW - 32, 6, E84_HEX(0xffffff), 22u);
        if (s->g_valid && s->g_total_x100 > 0) {
            int32_t bw = ((TW - 32) * (int32_t)s->g_total_x100) / 150;
            if (bw > TW - 32) bw = TW - 32;
            api->fill_rect(canvas, stride, TX + 16, TY + 322, bw, 6, E84_HEX(0xe60012));
        }
    }
    {
        int32_t mm = s->g_valid ? e84_fast_get_map_mbar() : -1;
        int32_t bm = s->g_valid ? e84_fast_get_baro_mbar() : -1;
        if (!b->primed || ctx->force_full || g_t10_last_map != mm || g_t10_last_baro != bm) {
            g_t10_last_map = mm;
            g_t10_last_baro = bm;
            api->restore_box(canvas, stride, dl, TX + 14, TY + 294, TW - 28, 22);
            if (s->g_valid) {
                snprintf(buf, sizeof(buf), "MAP %d mbar", (int)mm);
                api->text_left(canvas, stride, TX + 16, TY + 306, E84_FONT_11B, buf, E84_HEX(0xcbd5e1));
                snprintf(buf, sizeof(buf), "BARO %d mbar", (int)bm);
                api->text_right(canvas, stride, TX + TW - 16, TY + 306, E84_FONT_11B, buf, E84_HEX(0x94a3b8));
            } else {
                api->text_left(canvas, stride, TX + 16, TY + 306, E84_FONT_11B, "MAP --", E84_HEX(0x64748b));
            }
        }
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, TX + TW - 110, TY + 64, 90, 18);
        if (s->g_valid) snprintf(buf, sizeof(buf), "%d.%02d BAR", (int)(s->g_max_x100 / 100u), (int)(s->g_max_x100 % 100u));
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, TX + TW - 65, TY + 73, E84_FONT_11B, buf, E84_HEX(0xf8fafc));
    }

    e84_fast_render_boost_trace(canvas, stride, dl, GX, GY, GW, GH, s, E84_HEX(0xe60012), E84_HEX(0xff5541));

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_10 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "10", "nissan_gtr_mfd", "GTR MFD", "Nissan GT-R R35 MFD Boost Trace",
    E84_THEME_CAT_AUX, 0xe60012u,
    NULL, t10_bake, t10_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_10; }
