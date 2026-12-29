#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DIAL_CX 428
#define DIAL_CY 244
#define DIAL_R  186
#define ARC_SEGS 40
#define LFA_PX0 (DIAL_CX - DIAL_R - 12)
#define LFA_PY0 (DIAL_CY - DIAL_R - 12)
#define LFA_PW  ((DIAL_R + 12) * 2)
#define LFA_PH  ((DIAL_R + 12) * 2)
static uint32_t g_lfa_patch_norm[LFA_PW * LFA_PH];
static uint32_t g_lfa_patch_red[LFA_PW * LFA_PH];
static int g_lfa_cached = 0;
static void lfa_save_patch(const e84_host_api_t *api, uint32_t *dst) {
    for (int y = 0; y < LFA_PH; ++y)
        memcpy(dst + y * LFA_PW, api->buf->bg + (LFA_PY0 + y) * E84_GFX_W + LFA_PX0, LFA_PW * 4u);
}
static void lfa_load_patch(const e84_host_api_t *api, const uint32_t *src) {
    for (int y = 0; y < LFA_PH; ++y)
        memcpy(api->buf->bg + (LFA_PY0 + y) * E84_GFX_W + LFA_PX0, src + y * LFA_PW, LFA_PW * 4u);
}

static void bake_lfa_internal(const e84_host_api_t *api, bool is_red, int32_t slot_idx, int32_t slot_total) {
    static const double bp[7] = {0.0, 0.18, 0.34, 0.52, 0.70, 0.88, 1.0};
    static const uint32_t bc[7] = {
        E84_HEX(0xc2ccd8), E84_HEX(0xf8fafc), E84_HEX(0x4b5563),
        E84_HEX(0x9ca3af), E84_HEX(0xf1f5f9), E84_HEX(0x374151), E84_HEX(0xc2ccd8)
    };
    double a0 = M_PI * 0.72, a1 = M_PI * 2.28;
    uint32_t accent = is_red ? E84_HEX(0xef4444) : E84_HEX(0x38bdf8);

    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0a0e16), E84_HEX(0x020408), false);
    api->bg_glow(DIAL_CX, DIAL_CY, 260.0, accent, is_red ? 0.34 : 0.18);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 12, E84_SAFE_Y + 18, E84_FONT_13B, "LFA  `  SPORT", E84_HEX(0xcbd5e1));
    api->bg_oem_badge(slot_idx, slot_total, "08", "LFA BEZEL", accent, true);

    api->fill_rr(api->buf->bg, E84_GFX_W, 560, 84, 650, 320, 14,
                 E84_HEX(0x0d121c), 220u, E84_HEX(0x94a3b8), 56u, 2);
    api->text_left(api->buf->bg, E84_GFX_W, 648, 122, E84_FONT_11B, "TORQUE", E84_HEX(0x94a3b8));
    api->fill_rect_a(api->buf->bg, E84_GFX_W, 648, 294, 520, 1, E84_HEX(0xffffff), 26u);
    api->text_left(api->buf->bg, E84_GFX_W, 648, 322, E84_FONT_11B, "COOLANT", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 828, 322, E84_FONT_11B, "ENGINE OIL", E84_HEX(0x94a3b8));
    api->text_left(api->buf->bg, E84_GFX_W, 1008, 322, E84_FONT_11B, "INTAKE IAT", E84_HEX(0x94a3b8));
    api->text_center(api->buf->bg, E84_GFX_W, 1054, 122, E84_FONT_11B, "G-FORCE", E84_HEX(0x94a3b8));
    api->bg_gplot(1054, 194, 56, E84_HEX(0x94a3b8), 82u);

    if (is_red) api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x440b12), E84_HEX(0x190508), E84_HEX(0x080203));
    else        api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x141d2b), E84_HEX(0x090d14), E84_HEX(0x030508));
    api->bg_metallic_bezel(DIAL_CX, DIAL_CY, DIAL_R, 16.0, bp, bc, 7);
    api->bg_glow_arc(DIAL_CX, DIAL_CY, DIAL_R - 24.0, a0 + (7000.0 / 8000.0) * (a1 - a0), a1, 9.0, E84_HEX(0xef4444));
    api->bg_ticks(DIAL_CX, DIAL_CY, DIAL_R - 16.0, a0, a1, 8, 5, 7000.0 / 8000.0, true, E84_HEX(0xf1f5f9), E84_HEX(0xff3b30), 38.0);
    api->bake_arc_segs(DIAL_CX, DIAL_CY, DIAL_R - 28.0, DIAL_R - 20.0, a0, a1, ARC_SEGS, 0.012, E84_HEX(0xffffff), 12u);
    api->bake_needle_lut(a0, a1);
    api->fill_rect(api->buf->bg, E84_GFX_W, DIAL_CX - 46, DIAL_CY + 8, 92, 2, accent);
    api->buf->red_state = is_red ? 1 : 0;
}

static void lfa_build_red_patch(const e84_host_api_t *api) {
    static const double bp[7] = {0.0, 0.18, 0.34, 0.52, 0.70, 0.88, 1.0};
    static const uint32_t bc[7] = {
        E84_HEX(0xc2ccd8), E84_HEX(0xf8fafc), E84_HEX(0x4b5563),
        E84_HEX(0x9ca3af), E84_HEX(0xf1f5f9), E84_HEX(0x374151), E84_HEX(0xc2ccd8)
    };
    double a0 = M_PI * 0.72, a1 = M_PI * 2.28;
    lfa_save_patch(api, g_lfa_patch_norm);
    api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x440b12), E84_HEX(0x190508), E84_HEX(0x080203));
    api->bg_metallic_bezel(DIAL_CX, DIAL_CY, DIAL_R, 16.0, bp, bc, 7);
    api->bg_glow_arc(DIAL_CX, DIAL_CY, DIAL_R - 24.0, a0 + (7000.0 / 8000.0) * (a1 - a0), a1, 9.0, E84_HEX(0xef4444));
    api->bg_ticks(DIAL_CX, DIAL_CY, DIAL_R - 16.0, a0, a1, 8, 5, 7000.0 / 8000.0, true, E84_HEX(0xf1f5f9), E84_HEX(0xff3b30), 38.0);
    api->buf->seg_n = 0;
    api->buf->span_n = 0;
    api->bake_arc_segs(DIAL_CX, DIAL_CY, DIAL_R - 28.0, DIAL_R - 20.0, a0, a1, ARC_SEGS, 0.012, E84_HEX(0xffffff), 12u);
    api->fill_rect(api->buf->bg, E84_GFX_W, DIAL_CX - 46, DIAL_CY + 8, 92, 2, E84_HEX(0xef4444));
    lfa_save_patch(api, g_lfa_patch_red);
    lfa_load_patch(api, g_lfa_patch_norm);
    g_lfa_cached = 1;
}

static void t08_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    (void)st;
    bake_lfa_internal(api, false, slot_idx, slot_total);
    if (!g_lfa_cached) lfa_build_red_patch(api);
    api->reset_and_blit_bg(canvas, stride);
}

static void t08_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[40], gtxt[4];
    bool is_red = s->rpm_valid && (b->red_state ? (s->rpm >= (ctx->rpm_shift_flash - 200u)) : (s->rpm >= ctx->rpm_shift_flash));
    bool force = ctx->force_full || !b->primed;
    uint32_t accent = is_red ? E84_HEX(0xef4444) : E84_HEX(0x38bdf8);
    int32_t i, lit;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t gk = api->gear_key(s);
    int32_t trq_max = ctx->torque_max_nm ? (int32_t)ctx->torque_max_nm : 350;
    (void)st;

    if (b->primed && ((b->red_state != 0) != is_red) && g_lfa_cached) {
        lfa_load_patch(api, is_red ? g_lfa_patch_red : g_lfa_patch_norm);
        api->restore_box(canvas, stride, dl, LFA_PX0, LFA_PY0, LFA_PW, LFA_PH);
        force = true;
    }
    if (force || b->rpm != rpm_k) {
        uint32_t sc = is_red ? E84_HEX(0xff2d20) : E84_HEX(0x38bdf8);
        lit = s->rpm_valid ? (int32_t)((s->rpm * ARC_SEGS + 4000u) / 8000u) : 0;
        if (lit > ARC_SEGS) lit = ARC_SEGS;
        for (i = 0; i < ARC_SEGS; ++i)
            api->update_seg(canvas, stride, dl, i, (i < lit) ? sc : 0u);
        if (s->rpm_valid) {
            int32_t step = (int32_t)((s->rpm * E84_NEEDLE_STEPS) / 8000u);
            api->update_needle(canvas, stride, dl, DIAL_CX, DIAL_CY, 96, DIAL_R - 22, step,
                               is_red ? E84_HEX(0xffffff) : E84_HEX(0x38bdf8), E84_HEX(0xffffff));
        }
        api->restore_box(canvas, stride, dl, DIAL_CX - 94, DIAL_CY + 74, 188, 22);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "KM/H  `  %u RPM", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "KM/H  `  -- RPM");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 86, E84_FONT_11B, buf, E84_HEX(0xcbd5e1));
    }
    if (force || b->gear_key != gk) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, DIAL_CX - 64, DIAL_CY - 70, 128, 66);
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY - 36, E84_FONT_72I, gtxt, s->gear_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
    }
    if (force || b->speed != spd_k) {
        api->restore_box(canvas, stride, dl, DIAL_CX - 70, DIAL_CY + 22, 140, 50);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 48, E84_FONT_52I, buf, s->speed_valid ? E84_HEX(0xf8fafc) : E84_HEX(0x475569));
    }
    if (force || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 748, 106, 152, 32);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d Nm", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_right(canvas, stride, 898, 122, E84_FONT_24B, buf, s->torque_valid ? E84_HEX(0xffffff) : E84_HEX(0x475569));
        api->restore_box(canvas, stride, dl, 648, 141, 250, 10);
        api->fill_rr(canvas, stride, 648, 142, 250, 8, 4, E84_HEX(0xffffff), 22u, 0u, 0u, 0);
        if (s->torque_valid && trq_k > 0) {
            int32_t fw = (250 * trq_k) / trq_max;
            if (fw > 250) fw = 250;
            api->fill_rr(canvas, stride, 648, 142, fw, 8, 4, accent, 255u, 0u, 0u, 0);
        }
    }
    api->render_pedals(canvas, stride, dl, 648, 178, 250, s, E84_HEX(0x38bdf8), E84_HEX(0xef4444), E84_HEX(0x94a3b8));
    api->render_steer(canvas, stride, dl, 648, 250, 250, s, E84_HEX(0x38bdf8), E84_HEX(0x94a3b8));
    api->render_gplot(canvas, stride, dl, 1054, 194, 56, s, accent);
    if (force || b->g_max_x100 != s->g_max_x100) {
        api->restore_box(canvas, stride, dl, 992, 254, 124, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "MAX %.2fG", (double)s->g_max_x100 / 100.0);
        else snprintf(buf, sizeof(buf), "MAX --");
        api->text_center(canvas, stride, 1054, 266, E84_FONT_13B, buf, E84_HEX(0xcbd5e1));
    }
    if (force || ctx->do_slow) {
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (force || b->clt != clt) {
            api->restore_box(canvas, stride, dl, 648, 336, 120, 36);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_left(canvas, stride, 648, 354, E84_FONT_24B, buf,
                           s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (force || b->oil != oil) {
            api->restore_box(canvas, stride, dl, 828, 336, 120, 36);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_left(canvas, stride, 828, 354, E84_FONT_24B, buf,
                           s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
        if (force || b->iat != iat) {
            api->restore_box(canvas, stride, dl, 1008, 336, 120, 36);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_left(canvas, stride, 1008, 354, E84_FONT_24B, buf,
                           s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xf8fafc)) : E84_HEX(0x475569));
        }
    }

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
    b->red_state = is_red ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_08 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "08", "lexus_lfa_bezel", "LFA BEZEL", "Lexus LFA Moving CNC Bezel",
    E84_THEME_CAT_CLUSTER, 0x38bdf8u,
    NULL, t08_bake, t08_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_08; }
