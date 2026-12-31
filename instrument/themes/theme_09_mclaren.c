#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

extern void e84_fast_bg_boost_arc_mcl(int32_t cx, int32_t cy, int32_t r);
extern void e84_fast_render_boost_arc_mcl(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                          const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hot);
extern void e84_fast_bg_gball(int32_t cx, int32_t cy, int32_t r, bool show_axes);
extern void e84_fast_render_gball(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                  int32_t cx, int32_t cy, int32_t r, uint32_t accent);
extern void e84_fast_update_seg_group(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                      int32_t first, int32_t count, const uint32_t *cols);

/*
 * #09 McLaren 720S — Refined Track Layout
 *   - Top sweeping orange RPM strip (34 cells, 0..8)
 *   - Left wing: 3 segmented temperature bars ONLY (OIL / CLT / IAT)
 *   - Center-left: orange-bordered GEAR box + SPEED KM/H
 *   - Center-right: big TORQUE / Nm + orange segmented upward BOOST arc
 *   - Right wing: orange G-FORCE / 0.6 G ball (0x500 passive)
 *   - Zero THR / BRK / STEER widgets
 */
#define MC_CELLS 34
#define GBL_CX   1076
#define GBL_CY   317
#define GBL_R    108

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

    /* Top RPM strip */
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

    /* Left wing: OIL / CLT / IAT labels + empty segmented slots */
    static const char *const t_lbl[3] = {"OIL", "CLT", "IAT"};
    for (i = 0; i < 3; ++i) {
        int32_t ty = 217 + 79 * i;
        api->text_left(api->buf->bg, E84_GFX_W, 61, ty, E84_FONT_13B, t_lbl[i], E84_HEX(0x9daaba));
        for (int j = 0; j < 20; ++j)
            api->fill_rect(api->buf->bg, E84_GFX_W, 61 + j * 12, ty + 19, 9, 10,
                           (j < 17) ? E84_HEX(0x262933) : E84_HEX(0x4b2227));
    }
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 329, 170, 1, 269, E84_HEX(0xff8000), 85u);

    /* Center-left: Gear box frame + KM/H label */
    api->fill_rr(api->buf->bg, E84_GFX_W, 369, 187, 180, 146, 10,
                 E84_HEX(0x201306), 255u, E84_HEX(0xff8000), 255u, 2);
    api->text_left(api->buf->bg, E84_GFX_W, 488, 409, E84_FONT_11B, "KM/H", E84_HEX(0x9daaba));

    /* Center-right: Torque label + orange segmented boost arc */
    api->text_center(api->buf->bg, E84_GFX_W, 745, 188, E84_FONT_13B, "TORQUE   /   Nm", E84_HEX(0x9daaba));
    e84_fast_bg_boost_arc_mcl(745, 535, 217);
    api->text_center(api->buf->bg, E84_GFX_W, 745, 375, E84_FONT_13B, "BOOST   /   BAR", E84_HEX(0xff8000));

    /* Right wing: G-FORCE ball */
    api->text_center(api->buf->bg, E84_GFX_W, GBL_CX, 179, E84_FONT_13B, "G-FORCE   /   0.6 G", E84_HEX(0x9daaba));
    e84_fast_bg_gball(GBL_CX, GBL_CY, GBL_R, true);

    api->reset_and_blit_bg(canvas, stride);
}

static void draw_mcl_temp(const e84_host_api_t *api, uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t ty, int32_t val, int32_t vmin, int32_t vmax, int32_t hot, int32_t warm, bool valid) {
    char b[16];
    api->restore_box(fb, stride, dl, 200, ty - 14, 106, 28);
    if (valid) snprintf(b, sizeof(b), "%d~C", (int)val);
    else snprintf(b, sizeof(b), "--");
    uint32_t tc = valid ? api->temp_col(val, hot, warm, E84_HEX(0xf5f7fb)) : E84_HEX(0x52525b);
    api->text_right(fb, stride, 298, ty, E84_FONT_16B, b, tc);

    api->restore_box(fb, stride, dl, 60, ty + 18, 242, 12);
    int32_t lit = 0;
    if (valid) {
        lit = ((val - vmin) * 20) / (vmax - vmin);
        if (lit < 1) lit = 1;
        if (lit > 20) lit = 20;
    }
    for (int j = 0; j < 20; ++j) {
        uint32_t col;
        if (j < lit) col = (j >= 17) ? E84_HEX(0xff2d20) : (valid && val >= warm ? E84_HEX(0xffb000) : E84_HEX(0x5b6472));
        else col = (j < 17) ? E84_HEX(0x262933) : E84_HEX(0x4b2227);
        api->fill_rect(fb, stride, 61 + j * 12, ty + 19, 9, 10, col);
    }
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
    }

    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil)
            draw_mcl_temp(api, canvas, stride, dl, 217, oil, 50, 150, 128, 115, s->oil.valid);
        if (!b->primed || ctx->force_full || b->clt != clt)
            draw_mcl_temp(api, canvas, stride, dl, 296, clt, 40, 130, 108, 100, s->coolant.valid);
        if (!b->primed || ctx->force_full || b->iat != iat)
            draw_mcl_temp(api, canvas, stride, dl, 375, iat, 0, 80, 55, 45, s->iat.valid);
    }

    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, 374, 192, 170, 136);
        e84_font_id_t gfid = (gtxt[1] != 0) ? E84_FONT_72I : E84_FONT_96I;
        api->text_center(canvas, stride, 459, 260, gfid, gtxt,
                         s->gear_valid ? (flash ? E84_HEX(0xff2d20) : E84_HEX(0xff8000)) : E84_HEX(0x3f4754));
    }
    if (!b->primed || ctx->force_full || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, 358, 368, 126, 58);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, 480, 398, E84_FONT_52I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x3f4754));
    }
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 620, 206, 250, 88);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, 745, 250, E84_FONT_96I, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x3f4754));
    }

    e84_fast_render_boost_arc_mcl(canvas, stride, dl, s, E84_HEX(0xff8000), E84_HEX(0xff2d20));
    e84_fast_render_gball(canvas, stride, dl, GBL_CX, GBL_CY, GBL_R, E84_HEX(0xff8000));

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_09 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "09", "mclaren_720s", "MCLAREN", "McLaren 720S Track Refined",
    E84_THEME_CAT_CLUSTER, 0xff8000u,
    NULL, t09_bake, t09_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_09; }
