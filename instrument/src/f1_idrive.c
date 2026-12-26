#include "f1_idrive.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

cic_rect_t f1_idrive_safe_bounds(const f1_config_t *cfg) {
    int32_t ml = cfg ? (int32_t)cfg->safe_margin_left   : 56;
    int32_t mr = cfg ? (int32_t)cfg->safe_margin_right  : 56;
    int32_t mt = cfg ? (int32_t)cfg->safe_margin_top    : 32;
    int32_t mb = cfg ? (int32_t)cfg->safe_margin_bottom : 32;
    int32_t sw = CIC_SCREEN_W - ml - mr;
    int32_t sh = CIC_SCREEN_H - mt - mb;
    if (sw < 960) sw = 960;
    if (sh < 336) sh = 336;
    return (cic_rect_t){ ml, mt, sw, sh };
}

cic_rect_t f1_idrive_base_card_rect(const f1_config_t *cfg, f1_zone_id_t z) {
    cic_rect_t sb = f1_idrive_safe_bounds(cfg);
    int32_t gx = 10, gy = 10;
    int32_t rpm_h = 66;
    int32_t body_y = sb.y + rpm_h + gy;
    int32_t body_h = sb.h - rpm_h - gy;

    int32_t gear_w  = (sb.w * 19) / 100;
    int32_t left_w  = (sb.w - gear_w - 2 * gx) / 2;
    int32_t right_w = sb.w - gear_w - left_w - 2 * gx;
    int32_t gear_x  = sb.x + left_w + gx;
    int32_t right_x = gear_x + gear_w + gx;

    int32_t half_l1 = (left_w - gx) / 2;
    int32_t half_l2 = left_w - gx - half_l1;
    int32_t half_r1 = (right_w - gx) / 2;
    int32_t half_r2 = right_w - gx - half_r1;

    int32_t top_h   = (body_h * 38) / 100;
    int32_t mid_h   = (body_h * 30) / 100;
    int32_t bot_h   = body_h - top_h - mid_h - 2 * gy;
    int32_t mid_y   = body_y + top_h + gy;
    int32_t bot_y   = mid_y + mid_h + gy;
    int32_t thr_h   = mid_h / 2;
    int32_t brk_h   = mid_h - thr_h;

    cic_rect_t r = {0, 0, 0, 0};
    switch (z) {
        case DZONE_RPM_BAR: r = (cic_rect_t){ sb.x,                   sb.y,   sb.w,    rpm_h }; break;
        case DZONE_SPEED:   r = (cic_rect_t){ sb.x,                   body_y, half_l1, top_h }; break;
        case DZONE_GFORCE:  r = (cic_rect_t){ sb.x + half_l1 + gx,    body_y, half_l2, top_h }; break;
        case DZONE_THR:     r = (cic_rect_t){ sb.x,                   mid_y,  left_w,  thr_h }; break;
        case DZONE_BRK:     r = (cic_rect_t){ sb.x,                   mid_y + thr_h, left_w, brk_h }; break;
        case DZONE_STEER:   r = (cic_rect_t){ sb.x,                   bot_y,  left_w,  bot_h }; break;
        case DZONE_GEAR:    r = (cic_rect_t){ gear_x,                 body_y, gear_w,  body_h }; break;
        case DZONE_TORQUE:  r = (cic_rect_t){ right_x,                body_y, right_w, top_h }; break;
        case DZONE_COOLANT: r = (cic_rect_t){ right_x,                mid_y,  half_r1, mid_h }; break;
        case DZONE_OIL:     r = (cic_rect_t){ right_x + half_r1 + gx, mid_y,  half_r2, mid_h }; break;
        case DZONE_IAT:     r = (cic_rect_t){ right_x,                bot_y,  half_r1, bot_h }; break;
        case DZONE_RPM_NUM: r = (cic_rect_t){ right_x + half_r1 + gx, bot_y,  half_r2, bot_h }; break;
        default: break;
    }
    return r;
}

void f1_idrive_init(f1_idrive_t *ui) {
    if (!ui) return;
    memset(ui, 0, sizeof(*ui));
    ui->mode            = UI_MODE_DRIVING;
    ui->focused         = DZONE_GEAR;
    ui->step_px         = 4;
    ui->layout_dirty    = true;
    ui->safe_preset_idx = 0u;
}

static bool rects_overlap(cic_rect_t a, cic_rect_t b) {
    return (a.x < b.x + b.w) && (a.x + a.w > b.x) &&
           (a.y < b.y + b.h) && (a.y + a.h > b.y);
}

static bool has_card_collision(const f1_idrive_t *ui, const f1_config_t *cfg, f1_zone_id_t z) {
    cic_rect_t me = f1_idrive_effective_rect(ui, cfg, z);
    int other;
    for (other = 0; other < DZONE_COUNT; other++) {
        if ((f1_zone_id_t)other == z) continue;
        if (rects_overlap(me, f1_idrive_effective_rect(ui, cfg, (f1_zone_id_t)other))) return true;
    }
    return false;
}

static void try_nudge(f1_idrive_t *ui, const f1_config_t *cfg, f1_zone_id_t z, int16_t ddx, int16_t ddy) {
    cic_rect_t sb = f1_idrive_safe_bounds(cfg);
    cic_rect_t b;
    bool coupled = (z == DZONE_THR || z == DZONE_BRK);
    int16_t old_dx = ui->offsets[z].dx;
    int16_t old_dy = ui->offsets[z].dy;
    int16_t old_thr_dx = ui->offsets[DZONE_THR].dx;
    int16_t old_thr_dy = ui->offsets[DZONE_THR].dy;
    int16_t old_brk_dx = ui->offsets[DZONE_BRK].dx;
    int16_t old_brk_dy = ui->offsets[DZONE_BRK].dy;
    int32_t min_dx, max_dx, min_dy, max_dy;
    int32_t ndx, ndy;

    if (coupled) {
        /* R2-14: THR and BRK share a single combined card and move together as one unit */
        cic_rect_t bt = f1_idrive_base_card_rect(cfg, DZONE_THR);
        cic_rect_t bb = f1_idrive_base_card_rect(cfg, DZONE_BRK);
        b = (cic_rect_t){ bt.x, bt.y, bt.w, (bb.y + bb.h) - bt.y };
        old_dx = old_thr_dx;
        old_dy = old_thr_dy;
    } else {
        b = f1_idrive_base_card_rect(cfg, z);
    }

    min_dx = sb.x - b.x;
    max_dx = (sb.x + sb.w) - (b.x + b.w);
    min_dy = sb.y - b.y;
    max_dy = (sb.y + sb.h) - (b.y + b.h);
    ndx = (int32_t)old_dx + ddx;
    ndy = (int32_t)old_dy + ddy;

    if (min_dx < -24) min_dx = -24;
    if (max_dx >  24) max_dx =  24;
    if (min_dy < -24) min_dy = -24;
    if (max_dy >  24) max_dy =  24;
    if (ndx < min_dx) ndx = min_dx;
    if (ndx > max_dx) ndx = max_dx;
    if (ndy < min_dy) ndy = min_dy;
    if (ndy > max_dy) ndy = max_dy;

    if (coupled) {
        ui->offsets[DZONE_THR].dx = (int16_t)ndx;
        ui->offsets[DZONE_THR].dy = (int16_t)ndy;
        ui->offsets[DZONE_BRK].dx = (int16_t)ndx;
        ui->offsets[DZONE_BRK].dy = (int16_t)ndy;
        if (has_card_collision(ui, cfg, DZONE_THR) || has_card_collision(ui, cfg, DZONE_BRK)) {
            ui->offsets[DZONE_THR].dx = old_thr_dx;
            ui->offsets[DZONE_THR].dy = old_thr_dy;
            ui->offsets[DZONE_BRK].dx = old_brk_dx;
            ui->offsets[DZONE_BRK].dy = old_brk_dy;
        }
    } else {
        ui->offsets[z].dx = (int16_t)ndx;
        ui->offsets[z].dy = (int16_t)ndy;
        /* Reject move if it would collide with any neighboring card (D13 / R2-14) */
        if (has_card_collision(ui, cfg, z)) {
            ui->offsets[z].dx = old_dx;
            ui->offsets[z].dy = old_dy;
        }
    }
}

cic_rect_t f1_idrive_effective_rect(const f1_idrive_t *ui, const f1_config_t *cfg, f1_zone_id_t z) {
    cic_rect_t r = f1_idrive_base_card_rect(cfg, z);
    if (ui && z < DZONE_COUNT) {
        r.x += ui->offsets[z].dx;
        r.y += ui->offsets[z].dy;
    }
    return r;
}

static void apply_safe_preset(f1_config_t *cfg, uint8_t idx) {
    if (idx == 0u) {
        cfg->safe_margin_left = 56u; cfg->safe_margin_right = 56u;
        cfg->safe_margin_top  = 32u; cfg->safe_margin_bottom = 32u;
    } else if (idx == 1u) {
        cfg->safe_margin_left = 72u; cfg->safe_margin_right = 72u;
        cfg->safe_margin_top  = 48u; cfg->safe_margin_bottom = 36u;
    } else {
        cfg->safe_margin_left = 24u; cfg->safe_margin_right = 24u;
        cfg->safe_margin_top  = 16u; cfg->safe_margin_bottom = 16u;
    }
}

bool f1_idrive_handle(f1_idrive_t *ui, f1_config_t *cfg, idrive_ev_t ev) {
    if (!ui || ev == IDRIVE_NONE) return false;

    if (ev == IDRIVE_OPTION) {
        if (cfg) cfg->show_design_grid = !cfg->show_design_grid;
        ui->layout_dirty = true;
        return true;
    }

    if (ui->mode == UI_MODE_DRIVING) {
        if (ev == IDRIVE_LONG_PUSH || ev == IDRIVE_BACK) {
            ui->gmax_reset_triggered = true;
            return true;
        }
        if (ev == IDRIVE_UP || ev == IDRIVE_DOWN || ev == IDRIVE_LEFT ||
            ev == IDRIVE_RIGHT || ev == IDRIVE_PUSH) {
            ui->mode = UI_MODE_SELECT_ZONE;
            ui->layout_dirty = true;
            return true;
        }
        return false;
    }

    if (ui->mode == UI_MODE_SELECT_ZONE) {
        if (ev == IDRIVE_BACK) {
            ui->mode = UI_MODE_DRIVING;
            ui->layout_dirty = true;
            return true;
        }
        if (ev == IDRIVE_PUSH) {
            ui->mode = UI_MODE_ADJUST_ZONE;
            ui->layout_dirty = true;
            return true;
        }
        if (ev == IDRIVE_CW || ev == IDRIVE_RIGHT || ev == IDRIVE_DOWN) {
            ui->focused = (f1_zone_id_t)((ui->focused + 1) % DZONE_COUNT);
            ui->layout_dirty = true;
            return true;
        }
        if (ev == IDRIVE_CCW || ev == IDRIVE_LEFT || ev == IDRIVE_UP) {
            ui->focused = (f1_zone_id_t)((ui->focused + DZONE_COUNT - 1) % DZONE_COUNT);
            ui->layout_dirty = true;
            return true;
        }
        return false;
    }

    /* UI_MODE_ADJUST_ZONE */
    if (ev == IDRIVE_PUSH) {
        ui->mode = UI_MODE_SELECT_ZONE;
        ui->layout_dirty = true;
        return true;
    }
    if (ev == IDRIVE_BACK) {
        /* R2-14: Collision-checked reset so BACK can never overlap a nudged neighbor */
        if (ui->focused == DZONE_THR || ui->focused == DZONE_BRK) {
            int16_t ot_dx = ui->offsets[DZONE_THR].dx, ot_dy = ui->offsets[DZONE_THR].dy;
            int16_t ob_dx = ui->offsets[DZONE_BRK].dx, ob_dy = ui->offsets[DZONE_BRK].dy;
            ui->offsets[DZONE_THR].dx = 0; ui->offsets[DZONE_THR].dy = 0;
            ui->offsets[DZONE_BRK].dx = 0; ui->offsets[DZONE_BRK].dy = 0;
            if (has_card_collision(ui, cfg, DZONE_THR) || has_card_collision(ui, cfg, DZONE_BRK)) {
                ui->offsets[DZONE_THR].dx = ot_dx; ui->offsets[DZONE_THR].dy = ot_dy;
                ui->offsets[DZONE_BRK].dx = ob_dx; ui->offsets[DZONE_BRK].dy = ob_dy;
            }
        } else {
            int16_t old_dx = ui->offsets[ui->focused].dx;
            int16_t old_dy = ui->offsets[ui->focused].dy;
            ui->offsets[ui->focused].dx = 0;
            ui->offsets[ui->focused].dy = 0;
            if (has_card_collision(ui, cfg, ui->focused)) {
                ui->offsets[ui->focused].dx = old_dx;
                ui->offsets[ui->focused].dy = old_dy;
            }
        }
        ui->mode = UI_MODE_SELECT_ZONE;
        ui->layout_dirty = true;
        return true;
    }
    if (ev == IDRIVE_UP)    { try_nudge(ui, cfg, ui->focused, 0, (int16_t)-ui->step_px); ui->layout_dirty = true; return true; }
    if (ev == IDRIVE_DOWN)  { try_nudge(ui, cfg, ui->focused, 0,  ui->step_px);         ui->layout_dirty = true; return true; }
    if (ev == IDRIVE_LEFT)  { try_nudge(ui, cfg, ui->focused, (int16_t)-ui->step_px, 0); ui->layout_dirty = true; return true; }
    if (ev == IDRIVE_RIGHT) { try_nudge(ui, cfg, ui->focused,  ui->step_px, 0);         ui->layout_dirty = true; return true; }
    if ((ev == IDRIVE_CW || ev == IDRIVE_CCW) && cfg) {
        if (ui->focused == DZONE_RPM_BAR) {
            ui->safe_preset_idx = (uint8_t)((ui->safe_preset_idx + ((ev == IDRIVE_CW) ? 1u : 2u)) % 3u);
            apply_safe_preset(cfg, ui->safe_preset_idx);
            memset(ui->offsets, 0, sizeof(ui->offsets));
            ui->layout_dirty = true;
            return true;
        }
        if (ui->focused == DZONE_RPM_NUM) {
            /* Independent shift-flash threshold control: 5500..7000 RPM step 100 (D14) */
            int32_t v = (int32_t)cfg->rpm_shift_flash + ((ev == IDRIVE_CW) ? 100 : -100);
            if (v < 5500) v = 5500;
            if (v > 7000) v = 7000;
            cfg->rpm_shift_flash = (uint16_t)v;
            ui->layout_dirty = true;
            return true;
        }
        if (ui->focused == DZONE_TORQUE) {
            cfg->torque_max_nm = (cfg->torque_max_nm == 350u) ? 500u : 350u;
            ui->layout_dirty = true;
            return true;
        }
        if (ui->focused == DZONE_IAT || ui->focused == DZONE_COOLANT || ui->focused == DZONE_OIL) {
            /* Signal main/UI loop to toggle collector's atomic bus_mode safely (D05 / R2-16) */
            ui->bus_mode_toggle_triggered = true;
            ui->layout_dirty = true;
            return true;
        }
    }
    return false;
}

bool f1_idrive_save_layout(const f1_idrive_t *ui, const f1_config_t *cfg, const char *path) {
    FILE *fp;
    int i;
    int ferr, flush_rc, close_rc;
    if (!ui || !cfg || !path) return false;
    fp = fopen(path, "wb");
    if (!fp) return false;
    fprintf(fp, "safe=%u,%u,%u,%u\n",
            (unsigned)cfg->safe_margin_left, (unsigned)cfg->safe_margin_right,
            (unsigned)cfg->safe_margin_top, (unsigned)cfg->safe_margin_bottom);
    fprintf(fp, "rpm_shift_flash=%u\n", (unsigned)cfg->rpm_shift_flash);
    fprintf(fp, "torque_max_nm=%u\n", (unsigned)cfg->torque_max_nm);
    for (i = 0; i < DZONE_COUNT; i++) {
        fprintf(fp, "offset_%d=%d,%d\n", i, (int)ui->offsets[i].dx, (int)ui->offsets[i].dy);
    }
    /* R2-15: Always call fclose(fp) even when fflush(fp) fails (e.g. /dev/full) to prevent FD leak */
    ferr     = ferror(fp);
    flush_rc = fflush(fp);
    close_rc = fclose(fp);
    if (ferr != 0 || flush_rc != 0 || close_rc != 0) return false;
    return true;
}

bool f1_idrive_load_layout(f1_idrive_t *ui, f1_config_t *cfg, const char *path) {
    FILE *fp;
    char line[128];
    if (!ui || !cfg || !path) return false;
    fp = fopen(path, "rb");
    if (!fp) return false;
    while (fgets(line, sizeof(line), fp)) {
        unsigned l, r, t, b, uval;
        int idx, dx, dy;
        if (sscanf(line, "safe=%u,%u,%u,%u", &l, &r, &t, &b) == 4) {
            if (l <= 140u && r <= 140u && t <= 72u && b <= 72u) {
                cfg->safe_margin_left = (uint16_t)l; cfg->safe_margin_right = (uint16_t)r;
                cfg->safe_margin_top  = (uint16_t)t; cfg->safe_margin_bottom = (uint16_t)b;
            }
        } else if (sscanf(line, "rpm_shift_flash=%u", &uval) == 1) {
            if (uval >= 4500u && uval <= 7500u) cfg->rpm_shift_flash = (uint16_t)uval;
        } else if (sscanf(line, "torque_max_nm=%u", &uval) == 1) {
            cfg->torque_max_nm = (uval >= 450u) ? 500u : 350u;
        } else if (sscanf(line, "offset_%d=%d,%d", &idx, &dx, &dy) == 3) {
            if (idx >= 0 && idx < DZONE_COUNT && dx >= -24 && dx <= 24 && dy >= -24 && dy <= 24) {
                if ((f1_zone_id_t)idx == DZONE_THR || (f1_zone_id_t)idx == DZONE_BRK) {
                    ui->offsets[DZONE_THR].dx = 0; ui->offsets[DZONE_THR].dy = 0;
                    ui->offsets[DZONE_BRK].dx = 0; ui->offsets[DZONE_BRK].dy = 0;
                } else {
                    ui->offsets[idx].dx = 0; ui->offsets[idx].dy = 0;
                }
                try_nudge(ui, cfg, (f1_zone_id_t)idx, (int16_t)dx, (int16_t)dy);
            }
        }
    }
    fclose(fp);
    ui->layout_dirty = true;
    return true;
}
