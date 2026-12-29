#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "f1_menu.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static int32_t menu_item_count(e84_menu_page_t page, const e84_theme_mgr_t *mgr) {
    switch (page) {
        case MENU_ROOT:          return 4;
        case MENU_THEMES:        return (mgr ? mgr->count : 0) + 1; /* +1 = RESCAN */
        case MENU_DISPLAY:       return 6;
        case MENU_BUS_DIAG:      return 2; /* toggle bus + reset gmax (rest is read-only sensor table) */
        case MENU_MAINT:         return 5;
        case MENU_PLUGIN_HEALTH: return 1;
        default:                 return 0;
    }
}

void f1_menu_init(e84_menu_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->page = MENU_CLOSED;
}

bool f1_menu_is_open(const e84_menu_t *m) {
    return m && m->page != MENU_CLOSED;
}

void f1_menu_toast(e84_menu_t *m, const char *msg, uint32_t now_ms, uint32_t duration_ms) {
    if (!m || !msg) return;
    snprintf(m->toast, sizeof(m->toast), "%s", msg);
    m->toast_until_ms = now_ms + duration_ms;
}

static void close_menu(e84_menu_t *m, e84_menu_actions_t *act) {
    m->page = MENU_CLOSED;
    m->cursor = 0;
    m->scroll = 0;
    m->dirty = false;
    act->full_redraw_needed = true;
}

static void step_safe_preset(f1_config_t *cfg, int dir) {
    int cur = 0;
    if (cfg->safe_margin_left >= 70u) cur = 1;
    else if (cfg->safe_margin_left <= 30u) cur = 2;
    cur = (cur + dir + 3) % 3;
    if (cur == 0)      { cfg->safe_margin_left = 56; cfg->safe_margin_right = 56; cfg->safe_margin_top = 32; cfg->safe_margin_bottom = 32; }
    else if (cur == 1) { cfg->safe_margin_left = 72; cfg->safe_margin_right = 72; cfg->safe_margin_top = 48; cfg->safe_margin_bottom = 36; }
    else               { cfg->safe_margin_left = 24; cfg->safe_margin_right = 24; cfg->safe_margin_top = 16; cfg->safe_margin_bottom = 16; }
}

void f1_menu_handle_key(e84_menu_t *m, idrive_ev_t ev, f1_config_t *cfg,
                        const e84_theme_mgr_t *mgr, uint32_t now_ms, e84_menu_actions_t *act) {
    if (!m || !cfg || !act || ev == IDRIVE_NONE) return;
    memset(act, 0, sizeof(*act));

    /* --- DRIVING MODE (L1-2 Option B: conservative anti-accidental-touch!) --- */
    if (m->page == MENU_CLOSED) {
        if (ev == IDRIVE_CW || ev == IDRIVE_CCW) {
            /* Strictly NO-OP while driving so bumps/accidental knob brush cannot switch themes! */
            return;
        }
        if (ev == IDRIVE_OPTION || ev == IDRIVE_PUSH) {
            m->page = MENU_ROOT;
            m->cursor = 0;
            m->scroll = 0;
            m->last_activity_ms = now_ms;
            m->dirty = true;
            m->was_open = true;
            return;
        }
        if (ev == IDRIVE_LONG_PUSH) {
            act->request_gmax_reset = true;
            f1_menu_toast(m, "G-MAX RESET", now_ms, 1800u);
            return;
        }
        if (ev == IDRIVE_BACK) {
            act->request_yield_oem = true;
            return;
        }
        return;
    }

    /* --- MENU OPEN --- */
    m->last_activity_ms = now_ms;
    m->dirty = true;

    if (ev == IDRIVE_OPTION) {
        close_menu(m, act);
        return;
    }
    if (ev == IDRIVE_BACK) {
        if (m->page == MENU_ROOT) close_menu(m, act);
        else if (m->page == MENU_PLUGIN_HEALTH) { m->page = MENU_MAINT; m->cursor = 0; }
        else { m->page = MENU_ROOT; m->cursor = 0; m->scroll = 0; }
        return;
    }

    int32_t n = menu_item_count(m->page, mgr);
    if (ev == IDRIVE_CW || ev == IDRIVE_DOWN || ev == IDRIVE_RIGHT) {
        if (n > 0) m->cursor = (m->cursor + 1) % n;
        if (m->page == MENU_THEMES && mgr && m->cursor < mgr->count) {
            act->theme_changed = true;
            act->new_theme_idx = m->cursor;
        }
        return;
    }
    if (ev == IDRIVE_CCW || ev == IDRIVE_UP || ev == IDRIVE_LEFT) {
        if (n > 0) m->cursor = (m->cursor + n - 1) % n;
        if (m->page == MENU_THEMES && mgr && m->cursor < mgr->count) {
            act->theme_changed = true;
            act->new_theme_idx = m->cursor;
        }
        return;
    }

    if (ev == IDRIVE_PUSH) {
        switch (m->page) {
            case MENU_ROOT:
                if (m->cursor == 0) {
                    m->page = MENU_THEMES;
                    m->cursor = mgr ? mgr->active_idx : 0;
                } else if (m->cursor == 1) { m->page = MENU_DISPLAY; m->cursor = 0; }
                else if (m->cursor == 2)   { m->page = MENU_BUS_DIAG; m->cursor = 0; }
                else                       { m->page = MENU_MAINT; m->cursor = 0; }
                break;

            case MENU_THEMES:
                if (mgr && m->cursor == mgr->count) {
                    act->rescan_themes = true;
                    f1_menu_toast(m, "THEMES RESCANNED", now_ms, 2000u);
                } else if (mgr && m->cursor < mgr->count) {
                    act->theme_changed = true;
                    act->new_theme_idx = m->cursor;
                    act->save_user_conf = true;
                    f1_menu_toast(m, "THEME SAVED", now_ms, 1800u);
                }
                break;

            case MENU_DISPLAY:
                if (m->cursor == 0) cfg->target_fps = (cfg->target_fps == 60u) ? 30u : 60u;
                else if (m->cursor == 1) {
                    if (cfg->slow_period_ms == 1000u) cfg->slow_period_ms = 2000u;
                    else if (cfg->slow_period_ms == 2000u) cfg->slow_period_ms = 500u;
                    else cfg->slow_period_ms = 1000u;
                } else if (m->cursor == 2) step_safe_preset(cfg, 1);
                else if (m->cursor == 3) {
                    cfg->rpm_shift_flash = (uint16_t)(cfg->rpm_shift_flash + 100u);
                    if (cfg->rpm_shift_flash > 7200u) cfg->rpm_shift_flash = 5500u;
                } else if (m->cursor == 4) cfg->torque_max_nm = (cfg->torque_max_nm == 350u) ? 500u : 350u;
                else if (m->cursor == 5) { cfg->show_perf_hud = !cfg->show_perf_hud; act->full_redraw_needed = true; }
                act->save_user_conf = true;
                break;

            case MENU_BUS_DIAG:
                if (m->cursor == 0) act->request_bus_toggle = true;
                else act->request_gmax_reset = true;
                break;

            case MENU_MAINT:
                if (m->cursor == 0) { m->page = MENU_PLUGIN_HEALTH; m->cursor = 0; }
                else if (m->cursor == 1) { cfg->show_design_grid = !cfg->show_design_grid; act->full_redraw_needed = true; }
                else if (m->cursor == 2) { act->request_export_diag = true; f1_menu_toast(m, "DIAG EXPORTED", now_ms, 2000u); }
                else if (m->cursor == 3) { act->request_restore_defaults = true; f1_menu_toast(m, "DEFAULTS RESTORED", now_ms, 2000u); }
                else { close_menu(m, act); act->request_yield_oem = true; }
                break;

            case MENU_PLUGIN_HEALTH:
                m->page = MENU_MAINT; m->cursor = 0;
                break;

            default:
                break;
        }
    }
}

void f1_menu_tick(e84_menu_t *m, uint32_t now_ms, e84_menu_actions_t *act) {
    if (!m || !act) return;
    if (m->page != MENU_CLOSED && now_ms > m->last_activity_ms &&
        (now_ms - m->last_activity_ms) >= E84_MENU_AUTO_CLOSE_MS) {
        close_menu(m, act);
    }
}

static void draw_row(const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                     int32_t y, const char *left, const char *right,
                     bool focused, bool active_dot, uint32_t accent) {
    if (focused) {
        api->fill_rr(fb, stride, E84_MENU_X + 10, y - 14, E84_MENU_W - 20, 28, 5,
                     accent, 52u, accent, 210u, 1);
    }
    if (active_dot) {
        api->fill_rect(fb, stride, E84_MENU_X + 16, y - 3, 6, 6, accent);
    }
    api->text_left(fb, stride, E84_MENU_X + (active_dot ? 28 : 20), y, E84_FONT_13B,
                   left, focused ? E84_HEX(0xffffff) : E84_HEX(0xcbd5e1));
    if (right && right[0]) {
        api->text_right(fb, stride, E84_MENU_X + E84_MENU_W - 18, y, E84_FONT_11B,
                        right, focused ? E84_HEX(0xffffff) : E84_HEX(0x94a3b8));
    }
}

void f1_menu_render(e84_menu_t *m, const e84_host_api_t *api, uint32_t *canvas, int32_t stride_px,
                    const e84_theme_mgr_t *mgr, const f1_config_t *cfg,
                    const e84_telemetry_read_t *tread, double fps, double draw_ms,
                    double blit_pct, uint32_t now_ms, e84_dirty_list_t *dl) {
    char b[64];
    if (!m || !api || !canvas || !cfg) return;

    /* Optional compact performance HUD chip (0 overhead when OFF) */
    if (cfg->show_perf_hud && m->page == MENU_CLOSED) {
        api->restore_box(canvas, stride_px, dl, E84_SAFE_X + 4, E84_GFX_H - 26, 290, 20);
        api->repaint_segs_in_box(canvas, stride_px, E84_SAFE_X + 4, E84_GFX_H - 26, 290, 20);
        api->fill_rr(canvas, stride_px, E84_SAFE_X + 4, E84_GFX_H - 26, 290, 20, 6,
                     E84_HEX(0x090d14), 220u, E84_HEX(0x38bdf8), 120u, 1);
        snprintf(b, sizeof(b), "%.0f FPS ` Draw %.1fms ` Blit %.1f%% ` PID %u",
                 fps, draw_ms, blit_pct, tread ? (unsigned)tread->backend_pid : 0u);
        api->text_left(canvas, stride_px, E84_SAFE_X + 12, E84_GFX_H - 16, E84_FONT_11B, b, E84_HEX(0x38bdf8));
    }

    /* Optional transient toast pill (cleans up cleanly on expiration) */
    if (m->toast[0] && m->page == MENU_CLOSED) {
        api->restore_box(canvas, stride_px, dl, 520, E84_GFX_H - 36, 240, 24);
        api->repaint_segs_in_box(canvas, stride_px, 520, E84_GFX_H - 36, 240, 24);
        if (now_ms < m->toast_until_ms) {
            api->fill_rr(canvas, stride_px, 520, E84_GFX_H - 36, 240, 24, 12,
                         E84_HEX(0x0d121c), 235u, E84_HEX(0x38bdf8), 210u, 1);
            api->text_center(canvas, stride_px, 640, E84_GFX_H - 24, E84_FONT_11B, m->toast, E84_HEX(0xffffff));
        } else {
            m->toast[0] = '\0';
        }
    }

    if (m->page == MENU_CLOSED) return;

    /* Restore underlying static background + active segments before drawing translucent drawer
     * so row/submenu changes never leave ghost text or darken alpha across frames. */
    api->restore_box(canvas, stride_px, dl, E84_MENU_X - 2, E84_MENU_Y - 2, E84_MENU_W + 4, E84_MENU_H + 4);
    api->repaint_segs_in_box(canvas, stride_px, E84_MENU_X - 2, E84_MENU_Y - 2, E84_MENU_W + 4, E84_MENU_H + 4);

    /* Right-side BMW CIC OPTION Drawer (364x416) */
    uint32_t accent = E84_HEX(0x00a0e9);
    const e84_loaded_theme_t *act_t = f1_theme_mgr_active(mgr);
    if (act_t && act_t->plugin) accent = E84_HEX(act_t->plugin->accent_rgb);

    api->fill_rr(canvas, stride_px, E84_MENU_X, E84_MENU_Y, E84_MENU_W, E84_MENU_H, 10,
                 E84_HEX(0x0a0e16), 240u, accent, 170u, 1);
    api->fill_rect(canvas, stride_px, E84_MENU_X + 2, E84_MENU_Y + 8, 4, 28, accent);

    const char *hdr = "MENU ` OPTION";
    if (m->page == MENU_THEMES)        hdr = "1. THEMES (HOT-PLUG .SO)";
    else if (m->page == MENU_DISPLAY)  hdr = "2. DISPLAY & PERF";
    else if (m->page == MENU_BUS_DIAG) hdr = "3. BUS & 11 SENSORS";
    else if (m->page == MENU_MAINT)    hdr = "4. MAINTENANCE";
    else if (m->page == MENU_PLUGIN_HEALTH) hdr = "PLUGIN HEALTH LIST";
    api->text_left(canvas, stride_px, E84_MENU_X + 16, E84_MENU_Y + 22, E84_FONT_13B, hdr, E84_HEX(0xffffff));
    api->fill_rect_a(canvas, stride_px, E84_MENU_X + 12, E84_MENU_Y + 42, E84_MENU_W - 24, 1, E84_HEX(0xffffff), 40u);

    int32_t y0 = E84_MENU_Y + 64;

    if (m->page == MENU_ROOT) {
        char tc[24];
        snprintf(tc, sizeof(tc), "%d loaded >", mgr ? (int)mgr->count : 0);
        draw_row(api, canvas, stride_px, y0 + 0 * 36,  "1. Themes",        tc,        m->cursor == 0, false, accent);
        draw_row(api, canvas, stride_px, y0 + 1 * 36,  "2. Display & Perf",">",       m->cursor == 1, false, accent);
        draw_row(api, canvas, stride_px, y0 + 2 * 36,  "3. Bus & Sensors", ">",       m->cursor == 2, false, accent);
        draw_row(api, canvas, stride_px, y0 + 3 * 36,  "4. Maintenance",   ">",       m->cursor == 3, false, accent);

        api->fill_rect_a(canvas, stride_px, E84_MENU_X + 12, y0 + 160, E84_MENU_W - 24, 1, E84_HEX(0xffffff), 28u);
        snprintf(b, sizeof(b), "KNOB: LOCKED (Option B Anti-Touch)");
        api->text_left(canvas, stride_px, E84_MENU_X + 18, y0 + 186, E84_FONT_11B, b, E84_HEX(0x94a3b8));
        snprintf(b, sizeof(b), "SHM PID:%u  SEQ:%u",
                 tread ? (unsigned)tread->backend_pid : 0u,
                 tread ? (unsigned)tread->seq : 0u);
        api->text_left(canvas, stride_px, E84_MENU_X + 18, y0 + 208, E84_FONT_11B, b, E84_HEX(0x38bdf8));
        snprintf(b, sizeof(b), "FPS %.0f ` Draw %.1fms ` Blit %.1f%%", fps, draw_ms, blit_pct);
        api->text_left(canvas, stride_px, E84_MENU_X + 18, y0 + 230, E84_FONT_11B, b, E84_HEX(0xcbd5e1));
    } else if (m->page == MENU_THEMES) {
        int32_t total = (mgr ? mgr->count : 0) + 1;
        int32_t max_vis = 10;
        int32_t start = clamp_i(m->cursor - max_vis + 1, 0, total > max_vis ? total - max_vis : 0);
        for (int32_t vi = 0; vi < max_vis && (start + vi) < total; ++vi) {
            int32_t idx = start + vi;
            int32_t ry = y0 + vi * 30;
            if (mgr && idx < mgr->count) {
                const e84_loaded_theme_t *lt = &mgr->themes[idx];
                char lbl[48];
                snprintf(lbl, sizeof(lbl), "#%s %s", lt->plugin->id_str, lt->plugin->short_name);
                const char *tag = lt->is_builtin ? "BUILTIN" :
                                  (lt->plugin->category == E84_THEME_CAT_AUX ? "AUX" : "CLUSTER");
                draw_row(api, canvas, stride_px, ry, lbl, tag, m->cursor == idx, mgr->active_idx == idx, accent);
            } else {
                draw_row(api, canvas, stride_px, ry, "[ RESCAN themes/ ]", "HOTLOAD", m->cursor == idx, false, accent);
            }
        }
    } else if (m->page == MENU_DISPLAY) {
        snprintf(b, sizeof(b), "%u Hz", (unsigned)cfg->target_fps);
        draw_row(api, canvas, stride_px, y0 + 0 * 34, "Target FPS", b, m->cursor == 0, false, accent);
        snprintf(b, sizeof(b), "%.1f Hz", 1000.0 / (double)(cfg->slow_period_ms ? cfg->slow_period_ms : 1000u));
        draw_row(api, canvas, stride_px, y0 + 1 * 34, "Temp Refresh", b, m->cursor == 1, false, accent);
        snprintf(b, sizeof(b), "%u/%u/%u/%u", cfg->safe_margin_left, cfg->safe_margin_right,
                 cfg->safe_margin_top, cfg->safe_margin_bottom);
        draw_row(api, canvas, stride_px, y0 + 2 * 34, "Grid Margins", b, m->cursor == 2, false, accent);
        snprintf(b, sizeof(b), "%u RPM", (unsigned)cfg->rpm_shift_flash);
        draw_row(api, canvas, stride_px, y0 + 3 * 34, "Shift Flash", b, m->cursor == 3, false, accent);
        snprintf(b, sizeof(b), "%u Nm", (unsigned)cfg->torque_max_nm);
        draw_row(api, canvas, stride_px, y0 + 4 * 34, "Torque Scale", b, m->cursor == 4, false, accent);
        draw_row(api, canvas, stride_px, y0 + 5 * 34, "Perf HUD", cfg->show_perf_hud ? "ON" : "OFF", m->cursor == 5, false, accent);
        api->text_left(canvas, stride_px, E84_MENU_X + 18, y0 + 230, E84_FONT_11B, "Driving Knob: LOCKED (Option B)", E84_HEX(0x64748b));
    } else if (m->page == MENU_BUS_DIAG) {
        bool hyb = (tread && tread->bus_mode == (uint32_t)BUS_MODE_HYBRID_UDS);
        const char *bus_label = (!tread || tread->source_tag == E84_SRC_UNAVAILABLE) ? "UNAVAILABLE" :
                                (tread->source_tag == E84_SRC_HMI_CACHE) ? "HMI CACHE" :
                                (hyb ? "HYBRID UDS" : "PASSIVE CAN");
        draw_row(api, canvas, stride_px, y0, "Bus Mode", bus_label, m->cursor == 0, false, accent);
        draw_row(api, canvas, stride_px, y0 + 30, "Reset G-MAX", "EXEC", m->cursor == 1, false, accent);
        api->fill_rect_a(canvas, stride_px, E84_MENU_X + 12, y0 + 50, E84_MENU_W - 24, 1, E84_HEX(0xffffff), 28u);
        if (tread) {
            const telemetry_snapshot_t *s = &tread->snap;
            int32_t sy = y0 + 68;
            char rows[11][48];
            snprintf(rows[0],  48, "RPM  0x0AA : %u  [%s]", (unsigned)s->rpm, s->rpm_valid ? "OK" : "TO");
            snprintf(rows[1],  48, "SPD  0x1A0 : %u km/h [%s]", (unsigned)s->speed_kmh, s->speed_valid ? "OK" : "TO");
            snprintf(rows[2],  48, "GEAR 0x1D2 : %d/%u [%s]", (int)s->gear_mode, (unsigned)s->gear_num, s->gear_valid ? "OK" : "TO");
            snprintf(rows[3],  48, "TRQ  0x0A8 : %d Nm [%s]", (int)(s->torque_ema_x10 / 10), s->torque_valid ? "OK" : "TO");
            snprintf(rows[4],  48, "THR  0x0AA : %u%% [%s]", (unsigned)s->thr_pct, s->thr_valid ? "OK" : "TO");
            snprintf(rows[5],  48, "BRK  0x0A8 : %s [%s]", s->brk_active ? "ON" : "OFF", s->brk_valid ? "OK" : "TO");
            snprintf(rows[6],  48, "STR  0x0C4 : %+.1f~ [%s]", (double)s->steer_deg_x10 / 10.0, s->steer_valid ? "OK" : "TO");
            snprintf(rows[7],  48, "G    0x2B3 : %.2f/%.2fG [%s]", (double)s->g_total_x100 / 100.0, (double)s->g_max_x100 / 100.0, s->g_valid ? "OK" : "TO");
            snprintf(rows[8],  48, "CLT  0x1D0 : %d~C [%s]", (int)s->coolant.value_c, s->coolant.valid ? "OK" : "TO");
            snprintf(rows[9],  48, "OIL  0x1D0 : %d~C [%s]", (int)s->oil.value_c, s->oil.valid ? "OK" : "TO");
            snprintf(rows[10], 48, "IAT  UDS   : %d~C [%s]", (int)s->iat.value_c, s->iat.valid ? "OK" : "NA");
            for (int i = 0; i < 11; ++i) {
                api->text_left(canvas, stride_px, E84_MENU_X + 18, sy + i * 21, E84_FONT_11B, rows[i], E84_HEX(0xcbd5e1));
            }
        }
    } else if (m->page == MENU_MAINT) {
        snprintf(b, sizeof(b), "%d ok / %d rej", mgr ? (int)mgr->count : 0, mgr ? (int)mgr->rejected_count : 0);
        draw_row(api, canvas, stride_px, y0 + 0 * 36, "Plugin Health", b, m->cursor == 0, false, accent);
        draw_row(api, canvas, stride_px, y0 + 1 * 36, "Safe Area Grid", cfg->show_design_grid ? "ON" : "OFF", m->cursor == 1, false, accent);
        draw_row(api, canvas, stride_px, y0 + 2 * 36, "Export diag.txt", "RUN", m->cursor == 2, false, accent);
        draw_row(api, canvas, stride_px, y0 + 3 * 36, "Restore Defaults", "RUN", m->cursor == 3, false, accent);
        draw_row(api, canvas, stride_px, y0 + 4 * 36, "Return OEM HMI", "CID 256", m->cursor == 4, false, accent);
    } else if (m->page == MENU_PLUGIN_HEALTH) {
        int32_t ry = y0;
        if (mgr) {
            for (int32_t i = 0; i < mgr->count && ry < E84_MENU_Y + E84_MENU_H - 76; ++i, ry += 20) {
                snprintf(b, sizeof(b), "OK  %s (%uB)", mgr->themes[i].filename, (unsigned)mgr->themes[i].file_bytes);
                api->text_left(canvas, stride_px, E84_MENU_X + 16, ry, E84_FONT_11B, b, E84_HEX(0x4ade80));
            }
            for (int32_t i = 0; i < mgr->rejected_count && ry < E84_MENU_Y + E84_MENU_H - 76; ++i, ry += 20) {
                snprintf(b, sizeof(b), "REJ %s: %.20s", mgr->rejected[i].filename, mgr->rejected[i].reason);
                api->text_left(canvas, stride_px, E84_MENU_X + 16, ry, E84_FONT_11B, b, E84_HEX(0xff4d4f));
            }
        }
        draw_row(api, canvas, stride_px, E84_MENU_Y + E84_MENU_H - 54, "< Back", "", true, false, accent);
    }

    api->fill_rect_a(canvas, stride_px, E84_MENU_X + 12, E84_MENU_Y + E84_MENU_H - 32, E84_MENU_W - 24, 1, E84_HEX(0xffffff), 32u);
    api->text_center(canvas, stride_px, E84_MENU_X + E84_MENU_W / 2, E84_MENU_Y + E84_MENU_H - 16,
                     E84_FONT_11B, "TURN:SEL  PUSH:OK  BACK:UP  OPT:CLOSE", E84_HEX(0x94a3b8));

    api->dirty_push(dl, E84_MENU_X - 2, E84_MENU_Y - 2, E84_MENU_W + 4, E84_MENU_H + 4);
}

bool f1_menu_save_user_conf(const f1_config_t *cfg, const char *active_theme_file, const char *path) {
    char tmp_path[320];
    int fd, flags;
    FILE *fp;
    int ferr, frc, crc;
    struct stat st;
    if (!cfg || !path || !path[0]) return false;
    if (lstat(path, &st) == 0 && S_ISLNK(st.st_mode)) return false;
    if (snprintf(tmp_path, sizeof(tmp_path), "%s.tmp", path) >= (int)sizeof(tmp_path)) return false;
    (void)unlink(tmp_path);
    flags = O_WRONLY | O_CREAT | O_TRUNC;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    fd = open(tmp_path, flags, 0644);
    if (fd < 0) return false;
    fp = fdopen(fd, "wb");
    if (!fp) { close(fd); (void)unlink(tmp_path); return false; }
    fprintf(fp, "active_theme=%s\n", (active_theme_file && active_theme_file[0]) ? active_theme_file : "");
    fprintf(fp, "target_fps=%u\n", (unsigned)cfg->target_fps);
    fprintf(fp, "slow_period_ms=%u\n", (unsigned)cfg->slow_period_ms);
    fprintf(fp, "show_perf_hud=%u\n", cfg->show_perf_hud ? 1u : 0u);
    fprintf(fp, "rpm_shift_flash=%u\n", (unsigned)cfg->rpm_shift_flash);
    fprintf(fp, "torque_max_nm=%u\n", (unsigned)cfg->torque_max_nm);
    fprintf(fp, "safe=%u,%u,%u,%u\n",
            (unsigned)cfg->safe_margin_left, (unsigned)cfg->safe_margin_right,
            (unsigned)cfg->safe_margin_top, (unsigned)cfg->safe_margin_bottom);
    ferr = ferror(fp);
    frc = fflush(fp);
    crc = fclose(fp);
    if (ferr != 0 || frc != 0 || crc != 0) { (void)unlink(tmp_path); return false; }
    if (rename(tmp_path, path) != 0) { (void)unlink(tmp_path); return false; }
    return true;
}

bool f1_menu_load_user_conf(f1_config_t *cfg, char out_theme_file[64], const char *path) {
    FILE *fp;
    char line[160];
    if (!cfg || !path) return false;
    if (out_theme_file) out_theme_file[0] = '\0';
    fp = fopen(path, "rb");
    if (!fp) return false;
    while (fgets(line, sizeof(line), fp)) {
        unsigned u, l, r, t, b;
        char name[64];
        if (sscanf(line, "active_theme=%63s", name) == 1) {
            if (out_theme_file) snprintf(out_theme_file, 64, "%s", name);
        } else if (sscanf(line, "target_fps=%u", &u) == 1) {
            if (u == 30u || u == 60u) cfg->target_fps = (uint16_t)u;
        } else if (sscanf(line, "slow_period_ms=%u", &u) == 1) {
            if (u >= 500u && u <= 5000u) cfg->slow_period_ms = u;
        } else if (sscanf(line, "show_perf_hud=%u", &u) == 1) {
            cfg->show_perf_hud = (u != 0u);
        } else if (sscanf(line, "rpm_shift_flash=%u", &u) == 1) {
            if (u >= 4500u && u <= 7500u) cfg->rpm_shift_flash = (uint16_t)u;
        } else if (sscanf(line, "torque_max_nm=%u", &u) == 1) {
            cfg->torque_max_nm = (u == 500u) ? 500u : 350u;
        } else if (sscanf(line, "safe=%u,%u,%u,%u", &l, &r, &t, &b) == 4) {
            if (l <= 140u && r <= 140u && t <= 72u && b <= 72u) {
                cfg->safe_margin_left = (uint16_t)l; cfg->safe_margin_right = (uint16_t)r;
                cfg->safe_margin_top = (uint16_t)t; cfg->safe_margin_bottom = (uint16_t)b;
            }
        }
    }
    fclose(fp);
    return true;
}
