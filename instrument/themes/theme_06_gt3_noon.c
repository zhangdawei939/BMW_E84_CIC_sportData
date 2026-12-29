#include "e84_theme_abi.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern void e84_fast_bg_boost_tapered(int32_t cx, int32_t cy, int32_t r);
extern void e84_fast_render_boost_tapered(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                                          int32_t cx, int32_t cy, int32_t r,
                                          const telemetry_snapshot_t *s, uint32_t c_lo, uint32_t c_hi);

#define DIAL_CX 640
#define DIAL_CY 246
#define DIAL_R  182
#define BST_CX  966
#define BST_CY  192
#define BST_R   68

/*
 * #06 Porsche 911 (992) GT3 High Noon × #04 Elantra N Tapered Boost Companion Dial
 * Pure center hero dial (kept unique among cluster themes) + Gold->Crimson tapered boost arc.
 */
static void t06_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    static const double bp[5] = {0.0, 0.25, 0.50, 0.75, 1.0};
    static const uint32_t bc[5] = {
        E84_HEX(0x52525b), E84_HEX(0xa1a1aa), E84_HEX(0x27272a), E84_HEX(0xd4d4d8), E84_HEX(0x52525b)
    };
    double a0 = (135.0 * M_PI) / 180.0;
    double a1 = (405.0 * M_PI) / 180.0;
    double tri_x[3] = {DIAL_CX, DIAL_CX - 6.0, DIAL_CX + 6.0};
    double tri_y[3] = {DIAL_CY - DIAL_R + 15.0, DIAL_CY - DIAL_R + 5.0, DIAL_CY - DIAL_R + 5.0};
    int32_t lx = 60, lw = 270;
    int i;
    (void)st;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0c0c0f), E84_HEX(0x050507), false);
    api->bg_glow(DIAL_CX, 220.0, 340.0, E84_HEX(0xd5001c), 0.16);
    api->text_left(api->buf->bg, E84_GFX_W, E84_SAFE_X + 4, E84_SAFE_Y + 14, E84_FONT_11B,
                   "GT3 HIGH NOON  `  BOOST EDITION", E84_HEX(0xb4b4be));
    api->bg_oem_badge(slot_idx, slot_total, "06", "GT3 BOOST", E84_HEX(0xf2c300), true);

    /* Subtle concentric frame brackets flanking center tach (zero text overlap) */
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 212.0, (138.0 * M_PI) / 180.0, (222.0 * M_PI) / 180.0, 1.2, E84_HEX(0xffffff), 36u);
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 212.0, (-42.0 * M_PI) / 180.0, (42.0 * M_PI) / 180.0, 1.2, E84_HEX(0xffffff), 36u);
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 224.0, (148.0 * M_PI) / 180.0, (212.0 * M_PI) / 180.0, 1.0, E84_HEX(0xffffff), 18u);
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 224.0, (-32.0 * M_PI) / 180.0, (32.0 * M_PI) / 180.0, 1.0, E84_HEX(0xffffff), 18u);

    /* Left wing: THERMAL VITALS */
    api->text_left(api->buf->bg, E84_GFX_W, lx, 112, E84_FONT_11B, "THERMAL VITALS", E84_HEX(0x71717a));
    api->text_left(api->buf->bg, E84_GFX_W, lx, 152, E84_FONT_11B, "OIL TEMP", E84_HEX(0xa1a1aa));
    api->text_left(api->buf->bg, E84_GFX_W, lx, 216, E84_FONT_11B, "WATER TEMP", E84_HEX(0xa1a1aa));
    api->text_left(api->buf->bg, E84_GFX_W, lx, 280, E84_FONT_11B, "INTAKE IAT", E84_HEX(0xa1a1aa));
    for (i = 0; i < 3; ++i)
        api->fill_rect_a(api->buf->bg, E84_GFX_W, lx, 176 + i * 64, lw, 1, E84_HEX(0xffffff), 24u);

    /* Right wing: Tapered Boost Companion Dial + Torque */
    api->text_left(api->buf->bg, E84_GFX_W, 898, 108, E84_FONT_11B, "BOOST & TORQUE", E84_HEX(0x71717a));
    e84_fast_bg_boost_tapered(BST_CX, BST_CY, BST_R);
    api->text_left(api->buf->bg, E84_GFX_W, 1062, 152, E84_FONT_11B, "TORQUE", E84_HEX(0xa1a1aa));
    api->text_left(api->buf->bg, E84_GFX_W, 1160, 198, E84_FONT_13B, "Nm", E84_HEX(0xf2c300));

    /* Center hero GT3 Tachometer */
    api->bg_radial_disc(DIAL_CX, DIAL_CY, DIAL_R, E84_HEX(0x16161a), E84_HEX(0x101014), E84_HEX(0x09090d));
    api->bg_metallic_bezel(DIAL_CX, DIAL_CY, DIAL_R, 7.0, bp, bc, 5);
    api->bg_glow_arc(DIAL_CX, DIAL_CY, DIAL_R - 12.0, a0 + (7000.0 / 8000.0) * (a1 - a0), a1, 10.0, E84_HEX(0xd5001c));
    api->bg_ticks(DIAL_CX, DIAL_CY, DIAL_R - 10.0, a0, a1, 8, 5, 7000.0 / 8000.0, true, E84_HEX(0xf4f4f5), E84_HEX(0xff2d20), 34.0);
    api->bg_poly_fill(tri_x, tri_y, 3, E84_HEX(0xf2c300));
    api->bake_needle_lut(a0, a1);
    api->bg_radial_disc(DIAL_CX, DIAL_CY, 15.0, E84_HEX(0x475569), E84_HEX(0x141820), E84_HEX(0x050608));
    api->bg_aa_arc(DIAL_CX, DIAL_CY, 15.0, 0.0, M_PI * 2.0, 1.2, E84_HEX(0xffffff), 72u);
    api->text_center(api->buf->bg, E84_GFX_W, DIAL_CX, DIAL_CY + 84, E84_FONT_11B, "KM/H", E84_HEX(0xa1a1aa));
    api->reset_and_blit_bg(canvas, stride);
}

static bool box_overlap(const e84_rect_t *a, int32_t bx, int32_t by, int32_t bw, int32_t bh) {
    if (a->w <= 0 || a->h <= 0) return false;
    return !(a->x + a->w <= bx || a->x >= bx + bw || a->y + a->h <= by || a->y >= by + bh);
}

static void t06_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    const telemetry_snapshot_t *s = ctx->snap;
    e84_theme_buf_t *b = api->buf;
    char buf[32], gtxt[4];
    int32_t lx = 60, lw = 270;
    int32_t spd_k = s->speed_valid ? (int32_t)s->speed_kmh : -1;
    int32_t rpm_k = s->rpm_valid ? (int32_t)s->rpm : -1;
    int32_t trq_k = s->torque_valid ? (s->torque_ema_x10 / 10) : -9999;
    int32_t pk_k  = s->g_valid ? (int32_t)s->g_max_x100 : -1;
    int32_t gk = api->gear_key(s);
    bool shift_on = s->rpm_valid && s->rpm >= ctx->rpm_shift_flash;
    int32_t flash = (shift_on && ((ctx->frame_seq & 2u) == 0u)) ? 1 : 0;
    bool need_spd = (!b->primed || ctx->force_full || b->speed != spd_k);
    (void)st;

    if (!b->primed || ctx->force_full || b->rpm != rpm_k || b->shift_flash != flash) {
        if (s->rpm_valid) {
            e84_rect_t old_nb = b->np_box;
            int32_t step = (int32_t)((s->rpm * E84_NEEDLE_STEPS) / 8000u);
            if (api->update_needle(canvas, stride, dl, DIAL_CX, DIAL_CY, 16, DIAL_R - 18, step, E84_HEX(0xf2c300), E84_HEX(0xffffff))) {
                if (box_overlap(&old_nb, DIAL_CX - 64, DIAL_CY + 28, 128, 48) ||
                    box_overlap(&b->np_box, DIAL_CX - 64, DIAL_CY + 28, 128, 48))
                    need_spd = true;
            }
        }
        api->restore_box(canvas, stride, dl, DIAL_CX - 54, DIAL_CY - 72, 108, 28);
        if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY - 58, E84_FONT_24B, buf,
                         shift_on ? (flash ? E84_HEX(0xff2d20) : E84_HEX(0xf2c300)) : E84_HEX(0xd4d4d8));
    }
    if (need_spd) {
        api->restore_box(canvas, stride, dl, DIAL_CX - 64, DIAL_CY + 28, 128, 48);
        if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
        else snprintf(buf, sizeof(buf), "--");
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 54, E84_FONT_52I, buf, s->speed_valid ? E84_HEX(0xffffff) : E84_HEX(0x52525b));
    }
    if (!b->primed || ctx->force_full || b->gear_key != gk || b->shift_flash != flash) {
        api->fmt_gear(s, gtxt);
        api->restore_box(canvas, stride, dl, DIAL_CX - 36, DIAL_CY + 100, 72, 40);
        api->fill_rr(canvas, stride, DIAL_CX - 34, DIAL_CY + 102, 68, 36, 4,
                     flash ? E84_HEX(0xd5001c) : E84_HEX(0x141418), 255u,
                     flash ? E84_HEX(0xffffff) : E84_HEX(0xf2c300), 255u, 2);
        api->text_center(canvas, stride, DIAL_CX, DIAL_CY + 121, E84_FONT_24B, gtxt,
                         s->gear_valid ? (flash ? E84_HEX(0xffffff) : E84_HEX(0xf2c300)) : E84_HEX(0x52525b));
    }
    if (!b->primed || ctx->force_full || ctx->do_slow) {
        int32_t oil = s->oil.valid ? (int32_t)s->oil.value_c : -999;
        int32_t clt = s->coolant.valid ? (int32_t)s->coolant.value_c : -999;
        int32_t iat = s->iat.valid ? (int32_t)s->iat.value_c : -999;
        if (!b->primed || ctx->force_full || b->oil != oil) {
            api->restore_box(canvas, stride, dl, lx + 146, 134, 128, 34);
            if (s->oil.valid) snprintf(buf, sizeof(buf), "%d ~C", (int)oil);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, lx + lw, 152, E84_FONT_24B, buf,
                            s->oil.valid ? api->temp_col(oil, 128, 115, E84_HEX(0xf4f4f5)) : E84_HEX(0x52525b));
        }
        if (!b->primed || ctx->force_full || b->clt != clt) {
            api->restore_box(canvas, stride, dl, lx + 146, 198, 128, 34);
            if (s->coolant.valid) snprintf(buf, sizeof(buf), "%d ~C", (int)clt);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, lx + lw, 216, E84_FONT_24B, buf,
                            s->coolant.valid ? api->temp_col(clt, 108, 100, E84_HEX(0xf4f4f5)) : E84_HEX(0x52525b));
        }
        if (!b->primed || ctx->force_full || b->iat != iat) {
            api->restore_box(canvas, stride, dl, lx + 146, 262, 128, 34);
            if (s->iat.valid) snprintf(buf, sizeof(buf), "%d ~C", (int)iat);
            else snprintf(buf, sizeof(buf), "--");
            api->text_right(canvas, stride, lx + lw, 280, E84_FONT_24B, buf,
                            s->iat.valid ? api->temp_col(iat, 50, 42, E84_HEX(0xf4f4f5)) : E84_HEX(0x52525b));
        }
    }
    api->render_steer(canvas, stride, dl, lx, 354, lw, s, E84_HEX(0xf2c300), E84_HEX(0xa1a1aa));

    e84_fast_render_boost_tapered(canvas, stride, dl, BST_CX, BST_CY, BST_R, s, E84_HEX(0xf2c300), E84_HEX(0xd5001c));
    if (!b->primed || ctx->force_full || b->torque != trq_k) {
        api->restore_box(canvas, stride, dl, 1058, 166, 98, 42);
        if (s->torque_valid) snprintf(buf, sizeof(buf), "%d", (int)trq_k);
        else snprintf(buf, sizeof(buf), "--");
        api->text_left(canvas, stride, 1062, 188, E84_FONT_42I, buf, s->torque_valid ? E84_HEX(0xf4f4f5) : E84_HEX(0x52525b));
    }
    if (!b->primed || ctx->force_full || b->g_max_x100 != pk_k) {
        api->restore_box(canvas, stride, dl, 1058, 218, 150, 24);
        if (s->g_valid) snprintf(buf, sizeof(buf), "PEAK %d.%02d BAR", (int)(s->g_max_x100 / 100u), (int)(s->g_max_x100 % 100u));
        else snprintf(buf, sizeof(buf), "PEAK --");
        api->text_left(canvas, stride, 1062, 230, E84_FONT_11B, buf, E84_HEX(0xf2c300));
    }
    api->render_pedals(canvas, stride, dl, 898, 298, 322, s, E84_HEX(0xf2c300), E84_HEX(0xd5001c), E84_HEX(0xa1a1aa));

    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, true);
    b->shift_flash = flash;
    b->red_state = shift_on ? 1 : 0;
}

static const e84_theme_plugin_v1_t g_theme_06 = {
    E84_THEME_ABI_VERSION, (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "06", "porsche_992_gt3", "GT3 BOOST", "Porsche 911 (992) GT3 Boost Edition",
    E84_THEME_CAT_CLUSTER, 0xf2c300u,
    NULL, t06_bake, t06_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_theme_06; }
