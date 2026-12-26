#include "f1_renderer.h"
#include "f1_font.h"
#include "hal_cic.h"
#include <stdio.h>
#include <string.h>

#define C_BG        RGB32(0x00, 0x00, 0x00)
#define C_CARD_BG   RGB32(0x0A, 0x0C, 0x10)
#define C_BORDER    RGB32(0x48, 0x4F, 0x58)
#define C_GEAR_BDR  RGB32(0xD1, 0xD5, 0xDB)
#define C_WHITE     RGB32(0xFF, 0xFF, 0xFF)
#define C_MUTED     RGB32(0xC9, 0xD1, 0xD9)
#define C_DIM       RGB32(0x6E, 0x76, 0x81)
#define C_SEG_OFF   RGB32(0x30, 0x35, 0x3E)
#define C_LIME      RGB32(0x65, 0xFF, 0x2E)
#define C_RED       RGB32(0xFF, 0x2E, 0x2E)
#define C_BRK_ON    RGB32(0xEF, 0x44, 0x44)
#define C_BRK_OFF   RGB32(0x26, 0x29, 0x30)
#define C_AMBER     RGB32(0xF5, 0x9E, 0x0B)
#define C_COLD      RGB32(0x38, 0xBD, 0xF8)
#define C_YELLOW    RGB32(0xFA, 0xCC, 0x15)
#define C_GRID      RGB32(0x38, 0xBD, 0xF8)

void f1_renderer_init(f1_renderer_t *r) {
    if (!r) return;
    memset(r, 0, sizeof(*r));
    r->last_rpm_lit = -1;
}

static void draw_static_card(cic_rect_t r, uint32_t border_col) {
    cic_gfx_fill_round_rect(r.x, r.y, r.w, r.h, 8, C_CARD_BG);
    cic_gfx_draw_rect_border(r.x, r.y, r.w, r.h, 2, border_col);
}

static void draw_static_wheel_icon(int32_t x, int32_t y) {
    /* Static F1 steering wheel vector icon (drawn ONCE at init, 0 fps) */
    cic_gfx_fill_round_rect(x, y, 84, 46, 12, RGB32(0x18, 0x1C, 0x22));
    cic_gfx_draw_rect_border(x, y, 84, 46, 2, C_MUTED);
    cic_gfx_fill_rect(x + 25, y + 12, 34, 22, C_BG);
    cic_gfx_draw_rect_border(x + 25, y + 12, 34, 22, 1, C_DIM);
    cic_gfx_fill_circle(x + 42, y + 6, 3, C_YELLOW);
    cic_gfx_fill_circle(x + 13, y + 16, 3, C_COLD);
    cic_gfx_fill_circle(x + 13, y + 32, 3, C_RED);
    cic_gfx_fill_circle(x + 71, y + 16, 3, C_LIME);
    cic_gfx_fill_circle(x + 71, y + 32, 3, C_LIME);
}

static void draw_overscan_calibration(const f1_config_t *cfg) {
    cic_rect_t sb = f1_idrive_safe_bounds(cfg);
    char label[64];
    int32_t arm = 26;

    /* Outer 1280x480 physical LVDS edge corner brackets (red) to spot aftermarket cropping */
    cic_gfx_fill_rect(0, 0, arm, 3, C_RED);
    cic_gfx_fill_rect(0, 0, 3, arm, C_RED);
    cic_gfx_fill_rect(CIC_SCREEN_W - arm, 0, arm, 3, C_RED);
    cic_gfx_fill_rect(CIC_SCREEN_W - 3, 0, 3, arm, C_RED);
    cic_gfx_fill_rect(0, CIC_SCREEN_H - 3, arm, 3, C_RED);
    cic_gfx_fill_rect(0, CIC_SCREEN_H - arm, 3, arm, C_RED);
    cic_gfx_fill_rect(CIC_SCREEN_W - arm, CIC_SCREEN_H - 3, arm, 3, C_RED);
    cic_gfx_fill_rect(CIC_SCREEN_W - 3, CIC_SCREEN_H - arm, 3, arm, C_RED);

    /* Inner active Safe-Area frame (cyan dashed) */
    cic_gfx_draw_rect_dashed(sb.x - 2, sb.y - 2, sb.w + 4, sb.h + 4, 8, C_GRID);
    snprintf(label, sizeof(label), "SAFE %dx%d  L:%u R:%u T:%u B:%u",
             (int)sb.w, (int)sb.h,
             (unsigned)cfg->safe_margin_left, (unsigned)cfg->safe_margin_right,
             (unsigned)cfg->safe_margin_top, (unsigned)cfg->safe_margin_bottom);
    f1_draw_text_center(CIC_SCREEN_W / 2, (sb.y >= 16) ? (sb.y - 14) : 4, label, 1, C_AMBER);
}

/* R2-20: Fit hero digits strictly inside dyn rect (zero border/Safe-Area overflow) */
static void draw_fitted_hero_right(cic_rect_t dyn, const char *buf,
                                   int32_t max_w, int32_t max_h, int32_t max_thick, int32_t max_gap,
                                   uint32_t col) {
    int32_t hh = max_h;
    int32_t hw = max_w;
    int32_t th = max_thick;
    int32_t gp = max_gap;
    int32_t avail_h = dyn.h - 4;
    int32_t avail_w = dyn.w - 4;
    int32_t tw, x, y;
    if (avail_h < 14) avail_h = 14;
    if (avail_w < 16) avail_w = 16;

    if (hh > avail_h) {
        hh = avail_h;
        hw = (max_w * hh) / max_h;
        if (hw < 10) hw = 10;
        th = (max_thick * hh) / max_h;
        if (th < 3) th = 3;
        gp = (max_gap * hh) / max_h;
        if (gp < 3) gp = 3;
    }
    tw = f1_hero_width(buf, hw, gp);
    if (tw > avail_w && tw > 0) {
        hw = (hw * avail_w) / tw;
        if (hw < 8) hw = 8;
        gp = (gp * avail_w) / tw;
        if (gp < 2) gp = 2;
        if (th > hw / 3) th = hw / 3;
        if (th < 2) th = 2;
        tw = f1_hero_width(buf, hw, gp);
    }
    x = dyn.x + dyn.w - tw - 2;
    if (x < dyn.x + 2) x = dyn.x + 2;
    y = dyn.y + (dyn.h - hh) / 2;
    if (y < dyn.y + 1) y = dyn.y + 1;
    f1_draw_hero(x, y, buf, hw, hh, th, gp, col);
}

/*
 * STATIC LAYER (0 fps during driving):
 * Draws all card borders, metric titles, rulers, and F1 wheel icon ONCE inside Safe-Area.
 */
static void draw_static_background(const f1_config_t *cfg, const f1_idrive_t *ui) {
    cic_rect_t full = {0, 0, CIC_SCREEN_W, CIC_SCREEN_H};
    cic_rect_t r;
    int i;

    cic_gfx_mark_dirty(full);
    cic_gfx_fill_rect(0, 0, CIC_SCREEN_W, CIC_SCREEN_H, C_BG);

    /* Top RPM Static Label & Ruler (1000..7000) */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_RPM_BAR);
    f1_draw_text(r.x, r.y + 10, "RPM", 2, C_WHITE);
    {
        const char *marks[7] = {"1000","2000","3000","4000","5000","6000","7000"};
        int32_t bar_x = r.x + 52;
        int32_t bar_w = r.w - 52;
        for (i = 0; i < 7; i++) {
            int32_t mx = bar_x + (bar_w * i) / 6;
            /* R2-20: Keep rightmost 2px tick strictly inside r.x + r.w (Safe-Area) */
            if (mx > r.x + r.w - 2) mx = r.x + r.w - 2;
            cic_gfx_fill_rect(mx, r.y + 39, 2, 6, C_MUTED);
            if (i == 0) f1_draw_text(mx, r.y + 49, marks[i], 2, C_MUTED);
            else if (i == 6) f1_draw_text_right(bar_x + bar_w, r.y + 49, marks[i], 2, C_MUTED);
            else f1_draw_text_center(mx, r.y + 49, marks[i], 2, (i == 2 || i == 4) ? C_WHITE : C_MUTED);
        }
    }

    /* SPEED Card */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_SPEED);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 9, "SPEED", 2, C_MUTED);
    f1_draw_text(r.x + 10, r.y + r.h - 22, "KMH", 2, C_MUTED);

    /* G-FORCE Card */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_GFORCE);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 9, "G-FORCE", 2, C_MUTED);

    /* THR / BRK Combined Card */
    {
        cic_rect_t rt = f1_idrive_effective_rect(ui, cfg, DZONE_THR);
        cic_rect_t rb = f1_idrive_effective_rect(ui, cfg, DZONE_BRK);
        cic_rect_t comb = { rt.x, rt.y, rt.w, (rb.y + rb.h) - rt.y };
        draw_static_card(comb, C_BORDER);
        f1_draw_text(rt.x + 12, rt.y + (rt.h - 14) / 2, "THR", 2, C_WHITE);
        f1_draw_text(rb.x + 12, rb.y + (rb.h - 14) / 2, "BRK", 2, C_WHITE);
    }

    /* STEER Card */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_STEER);
    draw_static_card(r, C_BORDER);
    draw_static_wheel_icon(r.x + 12, r.y + (r.h - 46) / 2);
    f1_draw_text(r.x + 108, r.y + 8, "STEER", 2, C_MUTED);

    /* GEAR Center Card */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_GEAR);
    draw_static_card(r, C_GEAR_BDR);
    f1_draw_text_center(r.x + r.w / 2, r.y + 12, "GEAR", 2, C_WHITE);
    cic_gfx_fill_rect(r.x + 22, r.y + r.h - 76, r.w - 44, 2, C_BORDER);

    /* TORQUE Card (default 0-350 or configurable 0-500) */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_TORQUE);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 12, r.y + 9, "TORQUE", 2, C_WHITE);
    f1_draw_text_right(r.x + r.w - 12, r.y + 9, "N.m", 2, C_MUTED);
    {
        int steps = (cfg->torque_max_nm == 350u) ? 7 : 10;
        int inc   = 50;
        int32_t bx = r.x + 12, bw = r.w - 24;
        int32_t ty = r.y + r.h - 36;
        /* R2-20: Use scale 1 when narrow Safe-Area so 300/350 tick labels never collide */
        int32_t lbl_scale = (bw < 430) ? 1 : 2;
        for (i = 0; i <= steps; i++) {
            char lb[16];
            int32_t mx = bx + (bw * i) / steps;
            bool show_lbl = (cfg->torque_max_nm == 350u) || (i % 2 == 0);
            if (mx > bx + bw - 2) mx = bx + bw - 2;
            snprintf(lb, sizeof(lb), "%d", i * inc);
            cic_gfx_fill_rect(mx, ty, 2, show_lbl ? 6 : 4, show_lbl ? C_MUTED : C_DIM);
            if (show_lbl) {
                if (i == 0) f1_draw_text(mx, ty + 10, lb, lbl_scale, C_MUTED);
                else if (i == steps) f1_draw_text_right(bx + bw, ty + 10, lb, lbl_scale, C_MUTED);
                else f1_draw_text_center(mx, ty + 10, lb, lbl_scale, C_MUTED);
            }
        }
    }

    /* COOLANT / OIL / IAT / RPM Bottom-Right 2x2 Cards */
    r = f1_idrive_effective_rect(ui, cfg, DZONE_COOLANT);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 8, "COOLANT", 2, C_MUTED);
    f1_draw_text(r.x + 10, r.y + r.h - 20, "oC", 2, C_MUTED);

    r = f1_idrive_effective_rect(ui, cfg, DZONE_OIL);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 8, "OIL", 2, C_MUTED);
    f1_draw_text(r.x + 10, r.y + r.h - 20, "oC", 2, C_MUTED);

    r = f1_idrive_effective_rect(ui, cfg, DZONE_IAT);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 8, "IAT", 2, C_MUTED);
    f1_draw_text(r.x + 10, r.y + r.h - 20, "oC", 2, C_MUTED);

    r = f1_idrive_effective_rect(ui, cfg, DZONE_RPM_NUM);
    draw_static_card(r, C_BORDER);
    f1_draw_text(r.x + 10, r.y + 8, "RPM", 2, C_MUTED);

    if (cfg->show_design_grid) {
        draw_overscan_calibration(cfg);
    }
    if (ui && ui->mode != UI_MODE_DRIVING) {
        cic_rect_t fr = f1_idrive_effective_rect(ui, cfg, ui->focused);
        uint32_t fc = (ui->mode == UI_MODE_ADJUST_ZONE) ? C_AMBER : C_GRID;
        cic_gfx_draw_rect_dashed(fr.x, fr.y, fr.w, fr.h, 8, fc);
        cic_gfx_draw_rect_dashed(fr.x + 1, fr.y + 1, fr.w - 2, fr.h - 2, 8, fc);
        if (ui->mode == UI_MODE_ADJUST_ZONE) {
            char hud[48];
            int32_t pw, px, py;
            snprintf(hud, sizeof(hud), "ADJ dx:%+d dy:%+d",
                     (int)ui->offsets[ui->focused].dx, (int)ui->offsets[ui->focused].dy);
            pw = f1_text_width(hud, 1) + 10;
            px = fr.x + (fr.w - pw) / 2;
            py = fr.y + fr.h - 15;
            cic_gfx_fill_rect(px, py, pw, 12, RGB32(0x16, 0x1B, 0x22));
            f1_draw_text(px + 5, py + 3, hud, 1, C_AMBER);
        }
    }
}

/* D20: Delta RPM segment updater (redraws only changed segments when not full/flash transition) */
static void update_d01_rpm_bar(f1_renderer_t *r, const f1_config_t *cfg,
                               const telemetry_snapshot_t *s, const f1_idrive_t *ui,
                               bool flash_off, bool full_bar) {
    cic_rect_t card = f1_idrive_effective_rect(ui, cfg, DZONE_RPM_BAR);
    cic_rect_t dyn  = { card.x + 52, card.y + 2, card.w - 52, 34 };
    int32_t gap = 4;
    int32_t sw  = (dyn.w - (F1_RPM_SEGS - 1) * gap) / F1_RPM_SEGS;
    int32_t lit = 0, i;

    if (s->rpm_valid && s->rpm >= 1000u) {
        lit = (int32_t)(((uint32_t)(s->rpm - 1000u) * F1_RPM_SEGS) / 6000u);
        if (lit > F1_RPM_SEGS) lit = F1_RPM_SEGS;
    }

    if (full_bar || r->last_rpm_lit < 0 || cfg->show_design_grid) {
        cic_gfx_mark_dirty(dyn);
        cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_BG);
        for (i = 0; i < F1_RPM_SEGS; i++) {
            uint32_t col = C_SEG_OFF;
            if (i < lit && !flash_off) col = (i >= 24) ? C_RED : C_LIME;
            cic_gfx_fill_round_rect(dyn.x + i * (sw + gap), dyn.y, sw, dyn.h, 2, col);
        }
        if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
    } else if (lit != r->last_rpm_lit) {
        int32_t lo = (lit < r->last_rpm_lit) ? lit : r->last_rpm_lit;
        int32_t hi = (lit > r->last_rpm_lit) ? lit : r->last_rpm_lit;
        int32_t dx = dyn.x + lo * (sw + gap);
        int32_t dw = (hi - lo) * (sw + gap) - gap;
        if (dw > 0) {
            cic_rect_t sub = { dx, dyn.y, dw, dyn.h };
            cic_gfx_mark_dirty(sub);
            cic_gfx_fill_rect(sub.x, sub.y, sub.w, sub.h, C_BG);
            for (i = lo; i < hi; i++) {
                uint32_t col = C_SEG_OFF;
                if (i < lit && !flash_off) col = (i >= 24) ? C_RED : C_LIME;
                cic_gfx_fill_round_rect(dyn.x + i * (sw + gap), dyn.y, sw, dyn.h, 2, col);
            }
        }
    }
    r->last_rpm_lit = lit;
}

static void update_d02_speed(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_SPEED);
    cic_rect_t dyn = { c.x + 56, c.y + 28, c.w - 64, c.h - 34 };
    char buf[16];

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    if (s->speed_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->speed_kmh);
    else snprintf(buf, sizeof(buf), "--");
    draw_fitted_hero_right(dyn, buf, 34, 58, 8, 7, s->speed_valid ? C_WHITE : C_DIM);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d03_gforce(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_GFORCE);
    cic_rect_t dyn = { c.x + 8, c.y + 26, c.w - 16, c.h - 32 };
    int32_t rad = (dyn.h - 8) / 2;
    int32_t cx, cy;
    int32_t dx = 0, dy = 0;
    char cur_b[16], max_b[20];
    int32_t cur_scale, max_scale;

    if (rad > 34) rad = 34;
    if (rad < 16) rad = 16;
    cx = dyn.x + rad + 6;
    cy = dyn.y + dyn.h / 2;

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);

    cic_gfx_draw_circle_outline(cx, cy, rad, C_BORDER);
    cic_gfx_draw_circle_outline(cx, cy, rad / 2, RGB32(0x30, 0x36, 0x3D));
    cic_gfx_fill_rect(cx, cy - rad - 2, 1, (rad + 2) * 2, C_BORDER);
    cic_gfx_fill_rect(cx - rad - 2, cy, (rad + 2) * 2, 1, C_BORDER);

    if (s->g_valid) {
        int32_t max_off = rad - 4;
        dx = (s->g_lat_x100 * (rad - 6)) / 100;
        dy = -(s->g_lon_x100 * (rad - 6)) / 100;
        if (dx > max_off) dx = max_off;
        if (dx < -max_off) dx = -max_off;
        if (dy > max_off) dy = max_off;
        if (dy < -max_off) dy = -max_off;
        snprintf(cur_b, sizeof(cur_b), "%u.%02u", (unsigned)(s->g_total_x100 / 100u), (unsigned)(s->g_total_x100 % 100u));
        snprintf(max_b, sizeof(max_b), "MAX %u.%02u", (unsigned)(s->g_max_x100 / 100u), (unsigned)(s->g_max_x100 % 100u));
    } else {
        snprintf(cur_b, sizeof(cur_b), "--");
        snprintf(max_b, sizeof(max_b), "MAX --");
    }
    cic_gfx_fill_circle(cx + dx, cy + dy, 5, C_YELLOW);
    cur_scale = (dyn.w < 190) ? 2 : 3;
    max_scale = (dyn.w < 190) ? 1 : 2;
    f1_draw_text_right(dyn.x + dyn.w - 4, cy - (cur_scale * 7) - 4, cur_b, cur_scale, C_WHITE);
    f1_draw_text_right(dyn.x + dyn.w - 4, cy + 6, max_b, max_scale, C_MUTED);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d04_thr(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_THR);
    int32_t h      = (c.h >= 28) ? 24 : (c.h - 4);
    cic_rect_t dyn = { c.x + 64, c.y + (c.h - h) / 2, c.w - 76, h };
    int32_t bar_w  = dyn.w - 78;
    char buf[12];

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    cic_gfx_fill_round_rect(dyn.x, dyn.y + 1, bar_w, h - 2, 4, C_BRK_OFF);
    if (s->thr_valid) {
        int32_t fw = (bar_w * (int32_t)s->thr_pct) / 100;
        if (fw > 0) cic_gfx_fill_round_rect(dyn.x, dyn.y + 1, fw, h - 2, 4, C_LIME);
        snprintf(buf, sizeof(buf), "%u%%", (unsigned)s->thr_pct);
    } else {
        snprintf(buf, sizeof(buf), "--");
    }
    f1_draw_text_right(dyn.x + dyn.w, dyn.y + (h - 14) / 2, buf, 2, C_WHITE);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d05_brk_lamp(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_BRK);
    int32_t h      = (c.h >= 28) ? 24 : (c.h - 4);
    cic_rect_t dyn = { c.x + 64, c.y + (c.h - h) / 2, c.w - 76, h };
    int32_t bar_w  = dyn.w - 78;
    bool on = (s->brk_valid && s->brk_active);

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    cic_gfx_fill_round_rect(dyn.x, dyn.y + 1, bar_w, h - 2, 4, on ? C_BRK_ON : C_BRK_OFF);
    f1_draw_text_center(dyn.x + bar_w / 2, dyn.y + (h - 14) / 2, on ? "BRAKE ACTIVE" : "BRAKE OFF", 2, on ? C_WHITE : C_DIM);
    f1_draw_text_right(dyn.x + dyn.w, dyn.y + (h - 14) / 2, on ? "ON" : "OFF", 2, on ? C_RED : C_DIM);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d06_steer(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_STEER);
    cic_rect_t dyn = { c.x + 108, c.y + 24, c.w - 118, c.h - 28 };
    int32_t tx = dyn.x + 4, tw = dyn.w - 8, ty = dyn.y + 10;
    int32_t thumb_x = tx + tw / 2;
    char buf[16];

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    cic_gfx_fill_rect(tx, ty, tw, 4, C_SEG_OFF);
    cic_gfx_fill_rect(tx + tw / 2, ty - 4, 2, 12, C_DIM);

    if (s->steer_valid) {
        int32_t deg = s->steer_deg_x10 / 10;
        int32_t clamped = deg;
        if (clamped > 450) clamped = 450;
        if (clamped < -450) clamped = -450;
        thumb_x = tx + tw / 2 + (clamped * (tw / 2 - 6)) / 450;
        snprintf(buf, sizeof(buf), "%+do", (int)deg);
    } else {
        snprintf(buf, sizeof(buf), "--o");
    }
    cic_gfx_fill_round_rect(thumb_x - 4, ty - 7, 8, 18, 3, C_WHITE);
    f1_draw_text_right(dyn.x + dyn.w - 2, dyn.y + dyn.h - 15, buf, 2, C_WHITE);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d07_gear(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_GEAR);
    cic_rect_t dyn_top = { c.x + 14, c.y + 34, c.w - 28, c.h - 114 };
    cic_rect_t dyn_bot = { c.x + 28, c.y + c.h - 68, c.w - 56, 50 };
    char big[4] = "--", mode[4] = "-";
    uint32_t mcol = C_DIM;

    cic_gfx_mark_dirty(dyn_top);
    cic_gfx_mark_dirty(dyn_bot);
    cic_gfx_fill_rect(dyn_top.x, dyn_top.y, dyn_top.w, dyn_top.h, C_CARD_BG);
    cic_gfx_fill_rect(dyn_bot.x, dyn_bot.y, dyn_bot.w, dyn_bot.h, C_CARD_BG);

    if (s->gear_valid) {
        switch (s->gear_mode) {
            case GEAR_D: snprintf(big, sizeof(big), "%u", (unsigned)s->gear_num); snprintf(mode, sizeof(mode), "D"); mcol = C_LIME; break;
            case GEAR_S: snprintf(big, sizeof(big), "%u", (unsigned)s->gear_num); snprintf(mode, sizeof(mode), "S"); mcol = C_AMBER; break;
            case GEAR_M: snprintf(big, sizeof(big), "%u", (unsigned)s->gear_num); snprintf(mode, sizeof(mode), "M"); mcol = C_RED; break;
            case GEAR_P: snprintf(big, sizeof(big), "P"); snprintf(mode, sizeof(mode), "P"); mcol = C_MUTED; break;
            case GEAR_R: snprintf(big, sizeof(big), "R"); snprintf(mode, sizeof(mode), "R"); mcol = C_RED; break;
            case GEAR_N: snprintf(big, sizeof(big), "N"); snprintf(mode, sizeof(mode), "N"); mcol = C_MUTED; break;
            default: break;
        }
    }
    {
        int32_t hh = (dyn_top.h - 8 < 124) ? (dyn_top.h - 8) : 124;
        int32_t hw = (72 * hh) / 124;
        int32_t th = (16 * hh) / 124;
        int32_t gp = (10 * hh) / 124;
        int32_t tw;
        if (hh < 40) hh = 40;
        if (hw < 24) hw = 24;
        if (th < 6)  th = 6;
        if (gp < 4)  gp = 4;
        tw = f1_hero_width(big, hw, gp);
        if (tw > dyn_top.w - 8 && tw > 0) {
            hw = (hw * (dyn_top.w - 8)) / tw;
            gp = (gp * (dyn_top.w - 8)) / tw;
            tw = f1_hero_width(big, hw, gp);
        }
        f1_draw_hero(dyn_top.x + (dyn_top.w - tw) / 2, dyn_top.y + (dyn_top.h - hh) / 2, big, hw, hh, th, gp, C_WHITE);
    }
    {
        int32_t bw = dyn_bot.w - 24;
        int32_t bx = dyn_bot.x + 12;
        int32_t mw = f1_hero_width(mode, 20, 4);
        if (bw < 36) { bw = dyn_bot.w - 8; bx = dyn_bot.x + 4; }
        cic_gfx_draw_rect_border(bx, dyn_bot.y + 4, bw, dyn_bot.h - 8, 3, mcol);
        f1_draw_hero(dyn_bot.x + (dyn_bot.w - mw) / 2, dyn_bot.y + 10, mode, 20, 30, 5, 4, mcol);
    }
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn_top.x, dyn_top.y, dyn_top.w, dyn_top.h, 4, C_GRID);
}

/* D17: Render BOTH segmented torque bar AND real-time numeric readout */
static void update_d08_torque(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_TORQUE);
    cic_rect_t dyn = { c.x + 12, c.y + 30, c.w - 24, c.h - 70 };
    cic_rect_t num = { c.x + c.w - 134, c.y + 6, 76, 20 };
    int32_t gap = 4, sw = (dyn.w - (F1_TORQUE_SEGS - 1) * gap) / F1_TORQUE_SEGS;
    int32_t bh = (dyn.h > 8) ? (dyn.h - 6) : dyn.h;
    int32_t lit = 0, i;
    char nbuf[16];

    cic_gfx_mark_dirty(num);
    cic_gfx_fill_rect(num.x, num.y, num.w, num.h, C_CARD_BG);
    if (s->torque_valid) {
        int32_t nm = (s->torque_ema_x10 >= 0) ? ((s->torque_ema_x10 + 5) / 10) : ((s->torque_ema_x10 - 5) / 10);
        snprintf(nbuf, sizeof(nbuf), "%d", (int)nm);
        if (cfg->torque_max_nm > 0u) {
            lit = (nm * F1_TORQUE_SEGS) / (int32_t)cfg->torque_max_nm;
            if (lit > F1_TORQUE_SEGS) lit = F1_TORQUE_SEGS;
            if (lit < 0) lit = 0;
        }
    } else {
        snprintf(nbuf, sizeof(nbuf), "---");
    }
    f1_draw_text_right(num.x + num.w - 2, c.y + 9, nbuf, 2, s->torque_valid ? C_WHITE : C_DIM);

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    for (i = 0; i < F1_TORQUE_SEGS; i++) {
        uint32_t col = C_SEG_OFF;
        if (i < lit) col = (i >= 16) ? C_RED : C_LIME;
        cic_gfx_fill_round_rect(dyn.x + i * (sw + gap), dyn.y + 3, sw, bh, 2, col);
    }
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

/* D18 + R2-20: Format negative temperatures AND strictly contain digits within card bounds */
static void update_temp_card(const f1_config_t *cfg, f1_zone_id_t z, const temp_slot_t *t, int kind, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, z);
    cic_rect_t dyn = { c.x + 48, c.y + 24, c.w - 56, c.h - 28 };
    char buf[16];
    uint32_t col = C_WHITE;

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    if (t->valid) {
        int v = (int)t->value_c;
        if (v < 0) {
            int av = -v;
            if (av > 99) av = 99;
            snprintf(buf, sizeof(buf), "-%02d", av);
        } else {
            if (v > 999) v = 999;
            snprintf(buf, sizeof(buf), "%03d", v);
        }
        if (kind == 0)      col = (t->value_c < 60) ? C_COLD : (t->value_c >= 110) ? C_RED : C_WHITE;
        else if (kind == 1) col = (t->value_c < 70) ? C_COLD : (t->value_c >= 125) ? C_RED : C_WHITE;
        else                col = (t->value_c < 0)  ? C_COLD : (t->value_c >= 55) ? C_AMBER : C_WHITE;
    } else {
        snprintf(buf, sizeof(buf), "---");
        col = C_DIM;
    }
    draw_fitted_hero_right(dyn, buf, 28, 46, 6, 6, col);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

static void update_d12_rpm_num(const f1_config_t *cfg, const telemetry_snapshot_t *s, const f1_idrive_t *ui) {
    cic_rect_t c   = f1_idrive_effective_rect(ui, cfg, DZONE_RPM_NUM);
    cic_rect_t dyn = { c.x + 16, c.y + 24, c.w - 24, c.h - 28 };
    char buf[16];

    cic_gfx_mark_dirty(dyn);
    cic_gfx_fill_rect(dyn.x, dyn.y, dyn.w, dyn.h, C_CARD_BG);
    if (s->rpm_valid) snprintf(buf, sizeof(buf), "%u", (unsigned)s->rpm);
    else snprintf(buf, sizeof(buf), "----");
    draw_fitted_hero_right(dyn, buf, 26, 44, 6, 5,
                           (s->rpm_valid && s->rpm >= cfg->rpm_shift_flash) ? C_RED : C_WHITE);
    if (cfg->show_design_grid) cic_gfx_draw_rect_dashed(dyn.x, dyn.y, dyn.w, dyn.h, 4, C_GRID);
}

void f1_renderer_render(f1_renderer_t *r, const f1_config_t *cfg,
                        const telemetry_snapshot_t *s, f1_idrive_t *ui, bool force_full) {
    bool should_yield;
    bool full;
    bool flash_off = false;
    bool flash_changed;
    if (!r || !cfg || !s) return;

    r->frame_idx++;
    cic_gfx_begin_frame();

    /* D01 + R2-03: Real Carmine display-layer yield on PDC, Reverse gear, OR latched Reverse */
    should_yield = s->pdc_active || s->reverse_latched || (s->gear_valid && s->gear_mode == GEAR_R);
    if (should_yield) {
        if (!r->last_yielded) {
            cic_gfx_release_layer();
        }
        r->last_yielded = true;
        r->static_drawn = false;
        r->last_rpm_lit = -1;
        if (ui) ui->layout_dirty = false;
        cic_gfx_end_frame();
        return;
    }

    if (r->last_yielded) {
        cic_gfx_resume_layer();
        r->last_yielded = false;
        force_full = true;
    }

    full = force_full || !r->static_drawn ||
           (r->last_grid != cfg->show_design_grid) ||
           (r->last_torque_max_nm != cfg->torque_max_nm) ||
           (r->last_ml != cfg->safe_margin_left) ||
           (r->last_mr != cfg->safe_margin_right) ||
           (r->last_mt != cfg->safe_margin_top) ||
           (r->last_mb != cfg->safe_margin_bottom) ||
           (ui && ui->layout_dirty);

    if (full) {
        draw_static_background(cfg, ui);
        r->static_drawn       = true;
        r->static_draw_count++;
        r->last_grid          = cfg->show_design_grid;
        r->last_torque_max_nm = cfg->torque_max_nm;
        r->last_ml            = cfg->safe_margin_left;
        r->last_mr            = cfg->safe_margin_right;
        r->last_mt            = cfg->safe_margin_top;
        r->last_mb            = cfg->safe_margin_bottom;
        r->last_rpm_lit       = -1;
    }

    if (s->rpm_valid && s->rpm >= cfg->rpm_shift_flash) {
        flash_off = ((r->frame_idx / 3u) % 2u == 1u);
    }
    /* D16: Detect both false->true AND true->false flash state transitions */
    flash_changed = (flash_off != r->last_flash_off);

    if (full || s->rpm != r->prev.rpm || s->rpm_valid != r->prev.rpm_valid || flash_changed) {
        update_d01_rpm_bar(r, cfg, s, ui, flash_off, full || flash_changed);
        update_d12_rpm_num(cfg, s, ui);
    }
    r->last_flash_off = flash_off;

    if (full || s->speed_kmh != r->prev.speed_kmh || s->speed_valid != r->prev.speed_valid) {
        update_d02_speed(cfg, s, ui);
    }
    if (full || s->g_lat_x100 != r->prev.g_lat_x100 || s->g_lon_x100 != r->prev.g_lon_x100 ||
        s->g_max_x100 != r->prev.g_max_x100 || s->g_valid != r->prev.g_valid) {
        update_d03_gforce(cfg, s, ui);
    }
    if (full || s->thr_pct != r->prev.thr_pct || s->thr_valid != r->prev.thr_valid) {
        update_d04_thr(cfg, s, ui);
    }
    if (full || s->brk_active != r->prev.brk_active || s->brk_valid != r->prev.brk_valid) {
        update_d05_brk_lamp(cfg, s, ui);
    }
    if (full || s->steer_deg_x10 != r->prev.steer_deg_x10 || s->steer_valid != r->prev.steer_valid) {
        update_d06_steer(cfg, s, ui);
    }
    if (full || s->gear_mode != r->prev.gear_mode || s->gear_num != r->prev.gear_num || s->gear_valid != r->prev.gear_valid) {
        update_d07_gear(cfg, s, ui);
    }
    if (full || s->torque_ema_x10 != r->prev.torque_ema_x10 || s->torque_valid != r->prev.torque_valid) {
        update_d08_torque(cfg, s, ui);
    }
    if (full || s->coolant.value_c != r->prev.coolant.value_c || s->coolant.valid != r->prev.coolant.valid) {
        update_temp_card(cfg, DZONE_COOLANT, &s->coolant, 0, ui);
    }
    if (full || s->oil.value_c != r->prev.oil.value_c || s->oil.valid != r->prev.oil.valid) {
        update_temp_card(cfg, DZONE_OIL, &s->oil, 1, ui);
    }
    if (full || s->iat.value_c != r->prev.iat.value_c || s->iat.valid != r->prev.iat.valid) {
        update_temp_card(cfg, DZONE_IAT, &s->iat, 2, ui);
    }

    r->prev = *s;
    if (ui) ui->layout_dirty = false;
    cic_gfx_end_frame();
}
