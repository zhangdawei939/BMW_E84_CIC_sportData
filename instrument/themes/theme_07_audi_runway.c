#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

extern void e84_fast_bg_boost_hud(int32_t x, int32_t y, int32_t w, int32_t h);
extern void e84_fast_render_boost_hud(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t x, int32_t y, int32_t w, int32_t h,
                                      const telemetry_snapshot_t *s, uint32_t c_norm, uint32_t c_hot);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);

#define RW_ROWS 14
#define HUD_X   988
#define HUD_Y   96
#define HUD_W   236
#define HUD_H   184

/*
 * #07 Audi Virtual Cockpit RS Runway × #08 Koenigsegg Fighter-Jet HUD Vertical Boost Tape
 * Narrowed runway (hw 310..148) gives clean flanks for Torque/Steer (left) and HUD/Thermals (right).
 */
static void t07_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    double r1x[4] = {60.0, 70.0, 64.0, 54.0}, r1y[4] = {38.0, 38.0, 54.0, 54.0};
    double r2x[4] = {73.0, 83.0, 77.0, 67.0}, r2y[4] = {38.0, 38.0, 54.0, 54.0};
    double vx = 640.0;
    int i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0b0c10), E84_HEX(0x040507), false);
    api->bg_glow(640.0, 200.0, 320.0, E84_HEX(0xe60012), 0.14);
    api->bg_poly_fill(r1x, r1y, 4, E84_HEX(0xe60012));
    api->bg_poly_fill(r2x, r2y, 4, E84_HEX(0xf8fafc));
    api->text_left(api->buf->bg, E84_GFX_W, 92, E84_SAFE_Y + 14, E84_FONT_13B, "RS RUNWAY  `  HUD BOOST", E84_HEX(0xe2e8f0));
    api->bg_oem_badge(slot_idx, slot_total, "07", "RS RUNWAY", E84_HEX(0xe60012), true);

    /* Narrowed perspective rails: bottom ±320 (320..960), top ±156 (484..796) */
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

    /* Left flank headers */
    api->text_left(api->buf->bg, E84_GFX_W, 56, 114, E84_FONT_11B, "TORQUE", E84_HEX(0x94a3b8));

    /* Right flank HUD Boost + compact aligned thermal strip (100% clear of runway!) */
    e84_fast_bg_boost_hud(HUD_X, HUD_Y, HUD_W, HUD_H);
    api->text_left(api->buf->bg, E84_GFX_W, HUD_X + 4, 312, E84_FONT_11B, "CLT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, HUD_X + 4, 350, E84_FONT_11B, "OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, HUD_X + 4, 388, E84_FONT_11B, "IAT", E84_HEX(0x94a3b8));
    for (i = 0; i < 3; ++i)
        api->fill_rect_a(api->buf->bg, E84_GFX_W, HUD_X + 4, 330 + i * 38, HUD_W - 8, 1, E84_HEX(0xffffff), 24u);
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
        uint32_t cols[RW_ROWS * 2];
        lit = s->rpm_valid ? (int32_t)((s->rpm * RW_ROWS + 4000u) / 8000u) : 0;
        if (lit > RW_ROWS) lit = RW_ROWS;
        for (i = 0; i < RW_ROWS; ++i) {
            uint32_t col = (i >= lit) ? 0u :
                           ((i >= 11) ? E84_HEX(0xe60012) :
                           ((i >= 10) ? E84_HEX(0xf59e0b) : E84_HEX(0xe8ecf4)));
            cols[i * 2] = col;
            cols[i * 2 + 1] = col;
        }
        e84_fast_update_seg_group(canvas, stride, dl, 0, RW_ROWS * 2, cols);
        api->restore_box(canvas, stride, dl, 550, 338, 180, 24);
        api->repaint_segs_in_box(canvas, stride, 550, 338, 180, 24);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "KM/H  `  %u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "KM/H  `  -- RPM");
        api->text_center(canvas, stride, 640, 350, E84_FONT_13B, buf, E84_HEX(0x94a3b8));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->red_state != (shift_on ? 1 : 0)) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 582, 147, 118, 62);
        api->repaint_segs_in_box(canvas, stride, 582, 147, 118, 62);
        api->text_center(canvas, stride, 640, 178, E84_FONT_72I, gtxt,
                         s->gear_valid ? (shift_on ? E84_HEX(0xe60012) : E84_HEX(0xffffff)) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 552, 250, 180, 80);
        api->repaint_segs_in_box(canvas, stride, 552, 250, 180, 80);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 640, 290, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 52, 134, 156, 72);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 56, 158, E84_FONT_52I, buf, s->torque_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
        snprintf(buf, sizeof(buf), "Nm / %d", (int)trq_max);
        api->text_left(canvas, stride, 56, 194, E84_FONT_11B, buf, E84_HEX(0xe60012));
    }
    api->render_pedals(canvas, stride, dl, 56, 244, 224, s, E84_HEX(0x38bdf8), E84_HEX(0xe60012), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 56, 342, 224, s, E84_HEX(0xe60012), E84_HEX(0x94a3b8));

    e84_fast_render_boost_hud(canvas, stride, dl, HUD_X, HUD_Y, HUD_W, HUD_H, s, E84_HEX(0x38bdf8), E84_HEX(0xe60012));

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, HUD_X + 100, 296, 134, 30);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, HUD_X + HUD_W - 4, 312, E84_FONT_24B, buf,
                            s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, HUD_X + 100, 334, 134, 30);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, HUD_X + HUD_W - 4, 350, E84_FONT_24B, buf,
                            s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, HUD_X + 100, 372, 134, 30);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, HUD_X + HUD_W - 4, 388, E84_FONT_24B, buf,
                            s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_07 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "07", "audi_rs_runway", "RS RUNWAY", "Audi RS Runway HUD Boost",
    E84_THEME_CAT_CLUSTER, 0xe60012u,
    NULL, t07_bake, t07_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_07; }
