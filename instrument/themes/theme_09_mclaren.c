#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

extern void e84_fast_bg_boost_brow(int32_t fx, int32_t fy, int32_t fw, int32_t fh);
extern void e84_fast_render_boost_brow(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                       int32_t fx, int32_t fy, int32_t fw, int32_t fh,
                                       const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_mid, uint32_t c_hot);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);

#define MC_CELLS 34
#define BROW_X   456
#define BROW_Y   344
#define BROW_W   416
#define BROW_H   104

/*
 * #09 McLaren 720S Folding Track Strip × #09 Ferrari SF90 Sweeping 24-Seg Boost Brow
 */
static void t09_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    double rx = (double)(E84_SAFE_X + 4);
    double rw = (double)(E84_SAFE_W - 8);
    double yb = 124.0;
    double sp = rw / (double)MC_CELLS;
    int i, m;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x090a0d), E84_HEX(0x050608), true);
    api->bg_glow(640.0, 120.0, 420.0, E84_HEX(0xff8000), 0.10);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 4, E84_SAFE_Y + 14, E84_FONT_11B,
                   "TRACK MODE  `  SLIM TELEMETRY", E84_HEX(0xff8000));
    api->bg_oem_badge(slot_idx, slot_total, "09", "MCLAREN", E84_HEX(0xff8000), true);

    for (i = 0; i < MC_CELLS; ++i) {
        double f = (double)i / (double)(MC_CELLS - 1);
        double h_cell = 18.0 + f * 22.0;
        double x0 = rx + (double)i * sp;
        double x1 = x0 + sp - 4.0;
        double px[4] = {x0, x1, x1, x0};
        double py[4] = {yb - h_cell, yb - h_cell, yb, yb};
        (void)api->bake_quad_seg(px, py, E84_HEX(0xffffff), 24u);
    }
    for (m = 0; m <= 8; ++m) {
        char b[16];
        int32_t mx = (int32_t)llround(rx + ((double)m / 8.0) * rw);
        uint32_t col = (m >= 7) ? E84_HEX(0xff2d20) : E84_HEX(0xa0a8b4);
        snprintf(b, sizeof(b), "%d", m);
        if (m == 0) api->text_left(api->buf->bg, E84_GFX_W, mx, (int32_t)(yb + 16.0), E84_FONT_11B, b, col);
        else if (m == 8) api->text_right(api->buf->bg, E84_GFX_W, mx, (int32_t)(yb + 16.0), E84_FONT_11B, b, col);
        else api->text_center(api->buf->bg, E84_GFX_W, mx, (int32_t)(yb + 16.0), E84_FONT_11B, b, col);
    }

    api->text_center(api->buf->bg, E84_GFX_W, 315, 302, E84_FONT_13B, "KM/H", E84_HEX(0x94a3b8));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, E84_SAFE_X + 4, 332, E84_SAFE_W - 8, 2, E84_HEX(0xff8000), 110u);

    e84_fast_bg_boost_brow(BROW_X, BROW_Y, BROW_W, BROW_H);

    api->text_center(api->buf->bg, E84_GFX_W, 938, 372, E84_FONT_11B, "CLT", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 1048, 372, E84_FONT_11B, "OIL", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 1158, 372, E84_FONT_11B, "IAT", E84_HEX(0x94a3b8));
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
        uint32_t cols[MC_CELLS];
        int32_t red_thr = (int32_t)ctx->rpm_redline * (MC_CELLS - 1);
        int32_t shf_thr = (int32_t)ctx->rpm_shift_flash * (MC_CELLS - 1);
        lit = s->rpm_valid ? (int32_t)((s->rpm * MC_CELLS + 4000u) / 8000u) : 0;
        if (lit > MC_CELLS) lit = MC_CELLS;
        for (i = 0; i < MC_CELLS; ++i) {
            int32_t irpm = i * 8000;
            cols[i] = (i >= lit) ? 0u :
                      ((irpm >= red_thr) ? E84_HEX(0xff2d20) :
                      ((irpm >= shf_thr) ? E84_HEX(0xffb000) : E84_HEX(0xff8000)));
        }
        e84_fast_update_seg_group(canvas, stride, dl, 0, MC_CELLS, cols);
        api->restore_box(canvas, stride, dl, 825, 188, 280, 92);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 965, 234, E84_FONT_96I, buf,
                         shift_on ? E84_HEX(0xff2d20) : E84_HEX(0xe2e8f0));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 835, 288, 260, 28);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "RPM  `  TRQ %d Nm", (int)trq_k);
        else snprintf(buf, sizeof(buf), "RPM  `  TRQ -- Nm");
        api->text_center(canvas, stride, 965, 302, E84_FONT_13B, buf, E84_HEX(0xff8000));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 175, 184, 280, 104);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 315, 234, E84_FONT_96I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x3f4754));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 540, 158, 200, 154);
        api->fill_rr(canvas, stride, 542, 160, 196, 150, 10,
                     flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000),
                     flash ? 56u : 28u,
                     flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000), 255u, 3);
        api->text_center(canvas, stride, 640, 236, E84_FONT_96I, gtxt,
                         s->gear_valid ? (flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000)) : E84_HEX(0x3f4754));
    }

    api->render_pedals(canvas, stride, dl, 60, 354, 186, s, E84_HEX(0xff8000), E84_HEX(0xff2d20), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 264, 374, 172, s, E84_HEX(0xff8000), E84_HEX(0x94a3b8));
    e84_fast_render_boost_brow(canvas, stride, dl, BROW_X, BROW_Y, BROW_W, BROW_H, s,
                               E84_HEX(0xff8000), E84_HEX(0xffb000), E84_HEX(0xff2d20));

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, 892, 388, 92, 32);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 938, 404, E84_FONT_24B, buf,
                             s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, 1002, 388, 92, 32);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 1048, 404, E84_FONT_24B, buf,
                             s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, 1112, 388, 92, 32);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_center(canvas, stride, 1158, 404, E84_FONT_24B, buf,
                             s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xffffff)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_09 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "09", "mclaren_720s", "MCLAREN", "McLaren 720S Sweeping Boost Brow",
    E84_THEME_CAT_CLUSTER, 0xff8000u,
    NULL, t09_bake, t09_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_09; }
