#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define HEX_SEGS 24
#define HEX_OFF_SPD 0
#define HEX_OFF_RPM HEX_SEGS

static void hex_sample(int side, double f, double *ox, double *oy, double *onx, double *ony) {
    double cx = (side < 0) ? 305.0 : 975.0;
    double px[5] = {
        cx - side * 50.0, cx + side * 145.0, cx + side * 238.0,
        cx + side * 145.0, cx - side * 50.0
    };
    double py[5] = {404.0, 404.0, 240.0, 76.0, 76.0};
    double lens[4], total = 0.0;
    int i;
    for (i = 0; i < 4; ++i) {
        double dx = px[i + 1] - px[i], dy = py[i + 1] - py[i];
        lens[i] = sqrt(dx * dx + dy * dy);
        total += lens[i];
    }
    if (f < 0.0) f = 0.0;
    if (f > 1.0) f = 1.0;
    double target = f * total, acc = 0.0;
    for (i = 0; i < 4; ++i) {
        if (acc + lens[i] >= target || i == 3) {
            double t = (lens[i] > 1e-6) ? ((target - acc) / lens[i]) : 0.0;
            double dx = px[i + 1] - px[i], dy = py[i + 1] - py[i];
            double nx = -dy / lens[i] * ((side < 0) ? -1.0 : 1.0);
            double ny =  dx / lens[i] * ((side < 0) ? -1.0 : 1.0);
            *ox = px[i] + dx * t;
            *oy = py[i] + dy * t;
            *onx = nx;
            *ony = ny;
            return;
        }
        acc += lens[i];
    }
}

static void bake_hex(const e84_host_api_t *api, int side, const int *ticks, int nticks, double red_frac) {
    double cx = (side < 0) ? 305.0 : 975.0;
    double px[5] = {
        cx - side * 50.0, cx + side * 145.0, cx + side * 238.0,
        cx + side * 145.0, cx - side * 50.0
    };
    double py[5] = {404.0, 404.0, 240.0, 76.0, 76.0};
    int i;
    for (i = 0; i < 4; ++i) {
        api->bg_aa_line(px[i], py[i], px[i + 1], py[i + 1], 7.0, E84_HEX(0xffffff), 18u);
        api->bg_aa_line(px[i], py[i], px[i + 1], py[i + 1], 2.0,
                        (i == 0 || i == 3) ? E84_HEX(0xc8d2e0) : E84_HEX(0x7c8798), 255u);
    }
    for (i = 0; i < HEX_SEGS; ++i) {
        double f0 = (double)i / (double)HEX_SEGS + 0.004;
        double f1 = (double)(i + 1) / (double)HEX_SEGS - 0.004;
        double x0, y0, nx0, ny0, x1, y1, nx1, ny1;
        hex_sample(side, f0, &x0, &y0, &nx0, &ny0);
        hex_sample(side, f1, &x1, &y1, &nx1, &ny1);
        double qx[4] = {x0 + nx0 * 5.0, x0 + nx0 * 14.0, x1 + nx1 * 14.0, x1 + nx1 * 5.0};
        double qy[4] = {y0 + ny0 * 5.0, y0 + ny0 * 14.0, y1 + ny1 * 14.0, y1 + ny1 * 5.0};
        (void)api->bake_quad_seg(qx, qy, E84_HEX(0xffffff), 12u);
    }
    for (i = 0; i < nticks; ++i) {
        double tf = (double)i / (double)(nticks - 1);
        double tx, ty, nx, ny;
        bool in_red = (red_frac >= 0.0 && tf >= red_frac - 0.001);
        char b[8];
        hex_sample(side, tf, &tx, &ty, &nx, &ny);
        api->bg_aa_line(tx + nx * 3.0, ty + ny * 3.0, tx + nx * 15.0, ty + ny * 15.0,
                        1.0, in_red ? E84_HEX(0xff2a2a) : E84_HEX(0xdce3ed), 255u);
        snprintf(b, sizeof(b), "%d", ticks[i]);
        api->text_center(api->buf->bg, E84_GFX_W, (int32_t)llround(tx + nx * 31.0),
                         (int32_t)llround(ty + ny * 31.0), E84_FONT_16B, b,
                         in_red ? E84_HEX(0xff3b30) : E84_HEX(0xcbd5e1));
    }
}

static void t01_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const int spd_ticks[7] = {0, 40, 80, 120, 160, 200, 240};
    static const int rpm_ticks[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0d1018), E84_HEX(0x040509), false);
    api->bg_glow(270.0, 260.0, 250.0, E84_HEX(0xff4400), 0.16);
    api->bg_glow(1010.0, 260.0, 250.0, E84_HEX(0xe11d2e), 0.18);
    api->bg_m_stripes(E84_SAFE_X + 8.0, E84_SAFE_Y + 8.0, 9.0, 17.0, 5.0);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 48, E84_SAFE_Y + 17, E84_FONT_13B, "SPORT PLUS", E84_HEX(0xff7b3a));
    api->bg_oem_badge(slot_idx, slot_total, "01", "BMW iD7", E84_HEX(0xff5500), false);

    bake_hex(api, -1, spd_ticks, 7, -1.0);
    bake_hex(api,  1, rpm_ticks, 9, 7000.0 / 8000.0);

    api->text_center(api->buf->bg, E84_GFX_W, 265, 272, E84_FONT_13B, "KM/H", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 640, 96, E84_FONT_11B, "G-FORCE", E84_HEX(0x94a3b8));
    api->bg_gplot(640, 166, 52, E84_HEX(0xff6428), 90u);
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 510, 252, 260, 1, E84_HEX(0xffffff), 26u);
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 510, 362, 260, 1, E84_HEX(0xffffff), 26u);
    api->text_center(api->buf->bg, E84_GFX_W, 555, 380, E84_FONT_11B, "CLT", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 640, 380, E84_FONT_11B, "OIL", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 725, 380, E84_FONT_11B, "IAT", E84_HEX(0x94a3b8));
    api->reset_and_blit_bg(canvas, stride);
}

static void t01_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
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
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    (void)st;

    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        lit = s->speed_valid ? (int32_t)((s->speed_kmh * HEX_SEGS + 120u) / 240u) : 0;
        if (lit > HEX_SEGS) lit = HEX_SEGS;
        for (i = 0; i < HEX_SEGS; ++i)
            api->update_seg(canvas, stride, dl, HEX_OFF_SPD + i, (i < lit) ? E84_HEX(0xff5a14) : 0u);
        api->restore_box(canvas, stride, dl, 175, 186, 180, 74);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 265, 224, E84_FONT_72I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 185, 290, 160, 34);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d Nm", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 265, 308, E84_FONT_24B, buf, s->torque_valid ? E84_HEX(0xff5a14) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        uint32_t rc = shift_on ? E84_HEX(0xff1e27) : E84_HEX(0xe11d2e);
        lit = s->rpm_valid ? (int32_t)((s->rpm * HEX_SEGS + 4000u) / 8000u) : 0;
        if (lit > HEX_SEGS) lit = HEX_SEGS;
        for (i = 0; i < HEX_SEGS; ++i)
            api->update_seg(canvas, stride, dl, HEX_OFF_RPM + i, (i < lit) ? rc : 0u);
        api->restore_box(canvas, stride, dl, 922, 258, 186, 26);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "GEAR  `  %u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "GEAR  `  -- RPM");
        api->text_center(canvas, stride, 1015, 272, E84_FONT_13B, buf, E84_HEX(0x94a3b8));
        api->restore_box(canvas, stride, dl, 945, 292, 140, 30);
        api->text_center(canvas, stride, 1015, 308, E84_FONT_24B,
                         shift_on ? (flash ? "SHIFT !" : "SHIFT") : "x1000", rc);
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 935, 186, 160, 74);
        api->text_center(canvas, stride, 1015, 224, E84_FONT_72I, gtxt, s->gear_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }

    api->render_gplot(canvas, stride, dl, 640, 166, 52, s, E84_HEX(0xff5500));
    if (!b->primed || ctx->force_full || b->g_tot_x100 != s->g_total_x100 || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 535, 222, 210, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "%.2fG / MAX %.2f", (double)s->g_total_x100 / 100.0, (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 640, 234, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }
    api->render_pedals(canvas, stride, dl, 514, 268, 252, s, E84_HEX(0xff6b1a), E84_HEX(0xff2a2a), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 514, 326, 252, s, E84_HEX(0xff6b1a), E84_HEX(0x94a3b8));

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, 518, 386, 74, 24);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 555, 398, E84_FONT_16B, buf,
                             s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, 603, 386, 74, 24);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 640, 398, E84_FONT_16B, buf,
                             s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, 688, 386, 74, 24);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 725, 398, E84_FONT_16B, buf,
                             s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_01 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "01", "bmw_id7_hex", "BMW iD7", "BMW iDrive 7 Live Cockpit Sport",
    E84_THEME_CAT_CLUSTER, 0xff5500u,
    NULL, t01_bake, t01_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_01; }
