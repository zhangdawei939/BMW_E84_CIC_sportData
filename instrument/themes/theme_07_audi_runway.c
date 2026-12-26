#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#define RW_ROWS 16

/*
 * #07 Audi Virtual Cockpit - RS Runway
 * User-verified fix preserved: tight erase boxes (557,252,166,76) & (586,149,108,58)
 * PLUS repaint_segs_in_box() immediately after restore_box() so trapezoid inner edges
 * NEVER notch when digits redraw.
 */
static void t07_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    double px[4] = {E84_SAFE_X + 14.0, E84_SAFE_X + 30.0, E84_SAFE_X + 22.0, E84_SAFE_X + 6.0};
    double py[4] = {E84_SAFE_Y + 8.0, E84_SAFE_Y + 8.0, E84_SAFE_Y + 24.0, E84_SAFE_Y + 24.0};
    double vx = 640.0;
    int i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0a0d14), E84_HEX(0x030407), false);
    api->bg_glow(640.0, 120.0, 320.0, E84_HEX(0xe60012), 0.16);
    api->bg_poly_fill(px, py, 4, E84_HEX(0xe60012));
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 38, E84_SAFE_Y + 17, E84_FONT_13B, "RS  RUNWAY", E84_HEX(0xf8fafc));
    api->bg_oem_badge(slot_idx, slot_total, "07", "RS RUNWAY", E84_HEX(0xe60012), true);

    api->bg_aa_line(320.0, 428.0, 548.0, 86.0, 0.9, E84_HEX(0xffffff), 56u);
    api->bg_aa_line(960.0, 428.0, 732.0, 86.0, 0.9, E84_HEX(0xffffff), 56u);

    for (i = 0; i < RW_ROWS; ++i) {
        double f0 = (double)i / (double)RW_ROWS;
        double f1 = ((double)i + 0.72) / (double)RW_ROWS;
        double p0 = pow(f0, 0.85), p1 = pow(f1, 0.85);
        double y0 = 420.0 - p0 * 324.0, y1 = 420.0 - p1 * 324.0;
        double hw0 = 296.0 - p0 * 204.0, hw1 = 296.0 - p1 * 204.0;
        double gap0 = hw0 * 0.48, gap1 = hw1 * 0.48;
        double lx[4] = {vx - hw0, vx - gap0, vx - gap1, vx - hw1};
        double ly[4] = {y0, y0, y1, y1};
        double rx[4] = {vx + gap0, vx + hw0, vx + hw1, vx + gap1};
        double ry[4] = {y0, y0, y1, y1};
        (void)api->bake_quad_seg(lx, ly, E84_HEX(0xffffff), 16u);
        (void)api->bake_quad_seg(rx, ry, E84_HEX(0xffffff), 16u);
        if ((i & 1) == 0) {
            char lb[16];
            bool in_red = (f0 >= 7000.0 / 8000.0 - 0.02);
            uint32_t lc = in_red ? E84_HEX(0xe60012) : E84_HEX(0x94a3b8);
            snprintf(lb, sizeof(lb), "%d", i / 2);
            api->text_right(api->buf->bg, E84_GFX_W, (int32_t)llround(vx - hw0 - 18.0), (int32_t)llround((y0 + y1) * 0.5), E84_FONT_13B, lb, lc);
            api->text_left(api->buf->bg, E84_GFX_W, (int32_t)llround(vx + hw0 + 18.0), (int32_t)llround((y0 + y1) * 0.5), E84_FONT_13B, lb, lc);
        }
    }

    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 14, 118, E84_FONT_11B, "TORQUE", E84_HEX(0x94a3b8));
    api->bg_gplot(1106, 162, 50, E84_HEX(0xe60012), 108u);
    api->text_left(api->buf->bg, E84_GFX_W, 1004, 270, E84_FONT_11B, "CLT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 1004, 310, E84_FONT_11B, "OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 1004, 350, E84_FONT_11B, "IAT", E84_HEX(0x94a3b8));
    api->reset_and_blit_bg(canvas, stride);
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
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k) {
        lit = s->rpm_valid ? (int32_t)((s->rpm * RW_ROWS + 4000u) / 8000u) : 0;
        if (lit > RW_ROWS) lit = RW_ROWS;
        for (i = 0; i < RW_ROWS; ++i) {
            double f0 = (double)i / (double)RW_ROWS;
            uint32_t col = (i >= lit) ? 0u :
                           (f0 >= (double)ctx->rpm_redline / 8000.0 - 0.02 ? E84_HEX(0xe60012) :
                           (f0 >= (double)ctx->rpm_shift_flash / 8000.0 - 0.02 ? E84_HEX(0xf59e0b) : E84_HEX(0xe2e8f0)));
            api->update_seg(canvas, stride, dl, i * 2, col);
            api->update_seg(canvas, stride, dl, i * 2 + 1, col);
        }
        api->restore_box(canvas, stride, dl, 550, 340, 180, 24);
        api->repaint_segs_in_box(canvas, stride, 550, 340, 180, 24);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "KM/H  `  %u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "KM/H  `  -- RPM");
        api->text_center(canvas, stride, 640, 352, E84_FONT_13B, buf, E84_HEX(0x94a3b8));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->red_state != (shift_on ? 1 : 0)) {
        api->fmt_gear(s, gtxt);
        /* Tight box + structural segment protection (covers italic overhang, 0 notch!) */
        api->restore_box(canvas, stride, dl, 582, 147, 118, 62);
        api->repaint_segs_in_box(canvas, stride, 582, 147, 118, 62);
        api->text_center(canvas, stride, 640, 178, E84_FONT_72I, gtxt,
                         s->gear_valid ? (shift_on ? E84_HEX(0xe60012) : E84_HEX(0xffffff)) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        /* Tight box + structural segment protection (covers italic overhang, 0 notch!) */
        api->restore_box(canvas, stride, dl, 552, 250, 180, 80);
        api->repaint_segs_in_box(canvas, stride, 552, 250, 180, 80);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 640, 290, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, E84_SAFE_X + 10, 134, 150, 72);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, E84_SAFE_X + 14, 158, E84_FONT_52I, buf, s->torque_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
        snprintf(buf, sizeof(buf), "Nm / %d", (int)trq_max);
        api->text_left(canvas, stride, E84_SAFE_X + 14, 194, E84_FONT_11B, buf, E84_HEX(0xe60012));
    }
    api->render_pedals(canvas, stride, dl, E84_SAFE_X + 14, 238, 210, s, E84_HEX(0x38bdf8), E84_HEX(0xe60012), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, E84_SAFE_X + 14, 326, 210, s, E84_HEX(0xe60012), E84_HEX(0x94a3b8));
    api->render_gplot(canvas, stride, dl, 1106, 162, 50, s, E84_HEX(0xe60012));
    if (!b->primed || ctx->force_full || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 1044, 214, 124, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "MAX %.2fG", (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "MAX --");
        api->text_center(canvas, stride, 1106, 226, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, 1094, 254, 118, 30);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, 1210, 270, E84_FONT_24B, buf,
                            s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, 1094, 294, 118, 30);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, 1210, 310, E84_FONT_24B, buf,
                            s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, 1094, 334, 118, 30);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, 1210, 350, E84_FONT_24B, buf,
                            s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_07 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "07", "audi_rs_runway", "RS RUNWAY", "Audi Virtual Cockpit RS Runway",
    E84_THEME_CAT_CLUSTER, 0xe60012u,
    NULL, t07_bake, t07_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_07; }
