#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "e84_shm_telemetry.h"
#include "f1_config.h"
#include "f1_menu.h"
#include "f1_theme_mgr.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifdef E84_QNX_NATIVE
#include "qnx_backend.h"
extern int lmgrShowDisplayables(int *, int, int);
enum { E84_OEM_HMI_CID = 256 };
#endif

static volatile sig_atomic_t g_stop = 0;

static void on_sig(int sig) {
    (void)sig;
    g_stop = 1;
}

static uint64_t mono_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint32_t mono_ms_lo(void) {
    return (uint32_t)((mono_ns() / 1000000ULL) & 0xFFFFFFFFULL);
}

static void sleep_ms(uint32_t ms) {
    struct timespec ts;
    ts.tv_sec  = (time_t)(ms / 1000u);
    ts.tv_nsec = (long)((ms % 1000u) * 1000000L);
    nanosleep(&ts, NULL);
}

static bool save_ppm_native(const char *path, const uint32_t *fb, int32_t stride_px) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return false;
    fprintf(fp, "P6\n%d %d\n255\n", E84_GFX_W, E84_GFX_H);
    uint8_t row[E84_GFX_W * 3];
    for (int32_t y = 0; y < E84_GFX_H; ++y) {
        const uint32_t *src = fb + (size_t)y * (size_t)stride_px;
        for (int32_t x = 0; x < E84_GFX_W; ++x) {
            uint32_t p = src[x];
            row[x * 3 + 0] = (uint8_t)((p >> 24) & 0xFFu);
            row[x * 3 + 1] = (uint8_t)((p >> 16) & 0xFFu);
            row[x * 3 + 2] = (uint8_t)((p >> 8) & 0xFFu);
        }
        fwrite(row, 1, sizeof(row), fp);
    }
    fclose(fp);
    return true;
}

static idrive_ev_t parse_key_token(const char *tok, bool *out_rescan, bool *out_exit,
                                   int *out_pdc_cmd, int32_t *out_theme_idx) {
    if (out_rescan) *out_rescan = false;
    if (out_exit) *out_exit = false;
    if (out_pdc_cmd) *out_pdc_cmd = -1;
    if (out_theme_idx) *out_theme_idx = -1;
    if (!tok || !tok[0]) return IDRIVE_NONE;

    if (strcmp(tok, "OPT") == 0 || strcmp(tok, "OPTION") == 0) return IDRIVE_OPTION;
    if (strcmp(tok, "CW") == 0)   return IDRIVE_CW;
    if (strcmp(tok, "CCW") == 0)  return IDRIVE_CCW;
    if (strcmp(tok, "PUSH") == 0 || strcmp(tok, "OK") == 0) return IDRIVE_PUSH;
    if (strcmp(tok, "LONG") == 0 || strcmp(tok, "LONG_PUSH") == 0) return IDRIVE_LONG_PUSH;
    if (strcmp(tok, "BACK") == 0) return IDRIVE_BACK;
    if (strcmp(tok, "UP") == 0)   return IDRIVE_UP;
    if (strcmp(tok, "DOWN") == 0) return IDRIVE_DOWN;
    if (strcmp(tok, "LEFT") == 0) return IDRIVE_LEFT;
    if (strcmp(tok, "RIGHT") == 0) return IDRIVE_RIGHT;
    if (strcmp(tok, "RESCAN") == 0) { if (out_rescan) *out_rescan = true; return IDRIVE_NONE; }
    if (strcmp(tok, "EXIT") == 0 || strcmp(tok, "QUIT") == 0) { if (out_exit) *out_exit = true; return IDRIVE_NONE; }
    if (strcmp(tok, "PDC_ON") == 0)  { if (out_pdc_cmd) *out_pdc_cmd = 1; return IDRIVE_NONE; }
    if (strcmp(tok, "PDC_OFF") == 0) { if (out_pdc_cmd) *out_pdc_cmd = 0; return IDRIVE_NONE; }
    if (strncmp(tok, "THEME:", 6) == 0) {
        if (out_theme_idx) *out_theme_idx = (int32_t)atoi(tok + 6);
        return IDRIVE_NONE;
    }
    return IDRIVE_NONE;
}

static void draw_safe_grid(const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                           const f1_config_t *cfg, e84_dirty_list_t *dl) {
    int32_t sx = (int32_t)cfg->safe_margin_left;
    int32_t sy = (int32_t)cfg->safe_margin_top;
    int32_t sw = E84_GFX_W - sx - (int32_t)cfg->safe_margin_right;
    int32_t sh = E84_GFX_H - sy - (int32_t)cfg->safe_margin_bottom;
    int32_t x, y;
    uint32_t c_blue = E84_HEX(0x38bdf8), c_red = E84_HEX(0xff3b30);
    if (sw <= 4 || sh <= 4) return;
    for (x = sx; x < sx + sw; x += 14) {
        int32_t len = (x + 8 < sx + sw) ? 8 : (sx + sw - x);
        api->fill_rect(canvas, stride, x, sy, len, 2, c_blue);
        api->fill_rect(canvas, stride, x, sy + sh - 2, len, 2, c_blue);
    }
    for (y = sy; y < sy + sh; y += 14) {
        int32_t len = (y + 8 < sy + sh) ? 8 : (sy + sh - y);
        api->fill_rect(canvas, stride, sx, y, 2, len, c_blue);
        api->fill_rect(canvas, stride, sx + sw - 2, y, 2, len, c_blue);
    }
    api->fill_rect(canvas, stride, 0, 0, 28, 3, c_red);
    api->fill_rect(canvas, stride, 0, 0, 3, 28, c_red);
    api->fill_rect(canvas, stride, E84_GFX_W - 28, 0, 28, 3, c_red);
    api->fill_rect(canvas, stride, E84_GFX_W - 3, 0, 3, 28, c_red);
    api->fill_rect(canvas, stride, 0, E84_GFX_H - 3, 28, 3, c_red);
    api->fill_rect(canvas, stride, 0, E84_GFX_H - 28, 3, 28, c_red);
    api->fill_rect(canvas, stride, E84_GFX_W - 28, E84_GFX_H - 3, 28, 3, c_red);
    api->fill_rect(canvas, stride, E84_GFX_W - 3, E84_GFX_H - 28, 3, 28, c_red);
    api->dirty_push(dl, 0, 0, E84_GFX_W, E84_GFX_H);
}

static void export_diag_txt(const char *path, const e84_telemetry_read_t *tr,
                            const e84_theme_mgr_t *mgr, const f1_config_t *cfg,
                            double fps, double p50_ms, double p99_ms, double blit_pct) {
    char tmp_path[320];
    struct stat st;
    int fd, flags;
    FILE *fp;
    if (!path || !path[0]) return;
    if (lstat(path, &st) == 0 && S_ISLNK(st.st_mode)) return;
    if (snprintf(tmp_path, sizeof(tmp_path), "%s.tmp", path) >= (int)sizeof(tmp_path)) return;
    (void)unlink(tmp_path);
    flags = O_WRONLY | O_CREAT | O_TRUNC;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    fd = open(tmp_path, flags, 0644);
    if (fd < 0) return;
    fp = fdopen(fd, "wb");
    if (!fp) { close(fd); (void)unlink(tmp_path); return; }
    fprintf(fp, "=== BMW E84 CIC DASH DIAGNOSTIC ===\n");
    fprintf(fp, "backend_pid=%u seq=%u bus_mode=%u source=%u kcan_rx=%u uds_ok=%u uds_err=%u uds_blk=%u\n",
            tr ? tr->backend_pid : 0u, tr ? tr->seq : 0u, tr ? tr->bus_mode : 0u,
            tr ? tr->source_tag : 0u, tr ? tr->kcan_rx_lo : 0u,
            tr ? tr->uds_ok_lo : 0u, tr ? tr->uds_err_lo : 0u, tr ? tr->uds_blocked_lo : 0u);
    fprintf(fp, "target_fps=%u slow_period_ms=%u safe=%u/%u/%u/%u rpm_shift=%u trq_max=%u\n",
            (unsigned)cfg->target_fps, (unsigned)cfg->slow_period_ms,
            (unsigned)cfg->safe_margin_left, (unsigned)cfg->safe_margin_right,
            (unsigned)cfg->safe_margin_top, (unsigned)cfg->safe_margin_bottom,
            (unsigned)cfg->rpm_shift_flash, (unsigned)cfg->torque_max_nm);
    fprintf(fp, "perf fps=%.1f draw_p50_ms=%.2f draw_p99_ms=%.2f blit_pct=%.2f\n",
            fps, p50_ms, p99_ms, blit_pct);
    if (tr) {
        const telemetry_snapshot_t *s = &tr->snap;
        fprintf(fp, "sensors rpm=%u(%d) spd=%u(%d) gear=%d/%u(%d) trq=%d(%d) thr=%u(%d) brk=%d(%d) str=%d(%d) g=%u/%u(%d) clt=%d(%d) oil=%d(%d) iat=%d(%d)\n",
                (unsigned)s->rpm, s->rpm_valid, (unsigned)s->speed_kmh, s->speed_valid,
                (int)s->gear_mode, (unsigned)s->gear_num, s->gear_valid,
                (int)(s->torque_ema_x10 / 10), s->torque_valid, (unsigned)s->thr_pct, s->thr_valid,
                s->brk_active ? 1 : 0, s->brk_valid, (int)s->steer_deg_x10, s->steer_valid,
                (unsigned)s->g_total_x100, (unsigned)s->g_max_x100, s->g_valid,
                (int)s->coolant.value_c, s->coolant.valid, (int)s->oil.value_c, s->oil.valid,
                (int)s->iat.value_c, s->iat.valid);
    }
    fprintf(fp, "themes_loaded=%d rejected=%d active=%s\n",
            mgr->count, mgr->rejected_count,
            (mgr->count > 0) ? mgr->themes[mgr->active_idx].filename : "none");
    for (int32_t i = 0; i < mgr->count; ++i)
        fprintf(fp, "  OK  %s id=%s bytes=%u\n", mgr->themes[i].filename,
                mgr->themes[i].plugin->id_str, (unsigned)mgr->themes[i].file_bytes);
    for (int32_t i = 0; i < mgr->rejected_count; ++i)
        fprintf(fp, "  REJ %s reason=%s\n", mgr->rejected[i].filename, mgr->rejected[i].reason);
    if (fflush(fp) == 0 && fclose(fp) == 0) (void)rename(tmp_path, path);
    else (void)unlink(tmp_path);
}

static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

typedef struct {
    uint32_t frame;
    char tok[32];
} script_ev_t;

static int parse_script_keys(const char *s, script_ev_t *out, int cap) {
    int n = 0;
    const char *p = s;
    while (p && *p && n < cap) {
        const char *comma = strchr(p, ',');
        size_t len = comma ? (size_t)(comma - p) : strlen(p);
        char item[64];
        if (len >= sizeof(item)) len = sizeof(item) - 1u;
        memcpy(item, p, len);
        item[len] = '\0';
        char *colon = strchr(item, ':');
        if (colon) {
            *colon = '\0';
            out[n].frame = (uint32_t)strtoul(item, NULL, 10);
            snprintf(out[n].tok, sizeof(out[n].tok), "%s", colon + 1);
            n++;
        }
        p = comma ? (comma + 1) : NULL;
    }
    return n;
}

static bool frame_in_csv(const char *csv, uint32_t f) {
    const char *p = csv;
    if (!csv || !csv[0]) return false;
    while (*p) {
        char *endp = NULL;
        unsigned long v = strtoul(p, &endp, 10);
        if (endp != p && (uint32_t)v == f) return true;
        if (!endp || *endp == '\0') break;
        p = endp + 1;
    }
    return false;
}

#ifdef E84_QNX_NATIVE
static bool qnx_yield_oem(CfLmgr *view, bool *visible) {
    if (!visible || !*visible) return true;
    int cid = E84_OEM_HMI_CID;
    int rc = lmgrShowDisplayables(&cid, 1, 0);
    if (rc == 0) {
        unlink("/dev/shmem/e84-dash-active");
        *visible = false;
        return true;
    }
    (void)view;
    return false;
}

static bool qnx_commit_dirty(CfLmgr *view, const e84_dirty_list_t *cur_dl,
                             const e84_dirty_list_t *prev_dl, bool *visible, bool force_full) {
    int out_sid[3] = { -1, -1, -1 };
    if (!view || !view->registered) return false;
    if (view->ops->get_vfb(view->user, CF_GFX_CID, out_sid) != 0) return false;
    int sid = out_sid[0];
    int slot = -1;
    for (int i = 0; i < view->count; ++i) {
        if (view->sid[i] == sid) { slot = i; break; }
    }
    if (slot < 0) {
        int mw = 0, mh = 0;
        if (view->ops->map(view->user, sid, &mw, &mh) != 0) return false;
        if (view->count < CF_GFX_MAX_BUFFERS) {
            slot = view->count++;
            view->sid[slot] = sid;
            view->full[slot] = 0;
        } else {
            slot = 0;
        }
    }
    if (force_full) {
        /* Invalidate ALL alternating VFBs so both double-buffers get the new background
         * cleanly (eliminates cross-theme ghosting on VFB B after theme switch). */
        for (int k = 0; k < view->count; ++k) view->full[k] = 0;
    }
    if (view->full[slot] == 0) {
        if (view->ops->blit(view->user, 0, sid, 0, 0, E84_GFX_W, E84_GFX_H) != 0) return false;
        view->full[slot] = 1;
    } else {
        /* Replay prev_dl union cur_dl into alternating VFB sid -> zero double-buffer ghosting! */
        if (prev_dl) {
            for (int32_t i = 0; i < prev_dl->count; ++i) {
                const e84_rect_t *r = &prev_dl->rects[i];
                if (view->ops->blit(view->user, 0, sid, r->x, r->y, r->w, r->h) != 0) return false;
            }
        }
        if (cur_dl) {
            for (int32_t i = 0; i < cur_dl->count; ++i) {
                const e84_rect_t *r = &cur_dl->rects[i];
                if (view->ops->blit(view->user, 0, sid, r->x, r->y, r->w, r->h) != 0) return false;
            }
        }
    }
    if (view->ops->update(view->user, CF_GFX_CID) != 0) return false;
    if (!*visible) {
        int rc;
        if (view->show_attempted == 0) {
            view->show_attempted = 1;
            rc = view->ops->show(view->user, CF_GFX_CID);
        } else {
            rc = cf_lmgr_reassert(view);
        }
        if (rc != 0) return false;
        FILE *owner = fopen("/dev/shmem/e84-dash-active", "w");
        if (owner) fclose(owner);
        *visible = true;
    }
    view->cur = sid;
    return true;
}
#endif

int main(int argc, char **argv) {
    const char *shm_path   = E84_DEFAULT_SHM_PATH;
    const char *ctrl_path  = E84_DEFAULT_CTRL_PATH;
    const char *cfg_path   = "config/dash.conf";
    const char *themes_ovr = NULL;
    const char *user_conf  = "/mnt/hbdebug/e84_dash/dash_user.conf";
    const char *diag_out   = "/mnt/hbdebug/e84_dash/diag.txt";
    const char *input_file = "/dev/shmem/e84-dash-input";
    const char *script_str = NULL;
    const char *dump_ppm   = NULL;
    const char *dump_csv   = NULL;
    const char *live_ppm   = NULL;
    const char *theme_ovr  = NULL;
    uint32_t max_frames    = 0u;
    uint32_t wait_shm_ms   = 3000u;
    bool open_menu_init    = false;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--shm-path") == 0 && i + 1 < argc) shm_path = argv[++i];
        else if (strcmp(argv[i], "--ctrl-path") == 0 && i + 1 < argc) ctrl_path = argv[++i];
        else if (strcmp(argv[i], "--config") == 0 && i + 1 < argc) cfg_path = argv[++i];
        else if (strcmp(argv[i], "--themes-dir") == 0 && i + 1 < argc) themes_ovr = argv[++i];
        else if (strcmp(argv[i], "--user-conf") == 0 && i + 1 < argc) user_conf = argv[++i];
        else if (strcmp(argv[i], "--diag-out") == 0 && i + 1 < argc) diag_out = argv[++i];
        else if (strcmp(argv[i], "--input-file") == 0 && i + 1 < argc) input_file = argv[++i];
        else if (strcmp(argv[i], "--script-keys") == 0 && i + 1 < argc) script_str = argv[++i];
        else if (strcmp(argv[i], "--dump-ppm") == 0 && i + 1 < argc) dump_ppm = argv[++i];
        else if (strcmp(argv[i], "--dump-frames") == 0 && i + 1 < argc) dump_csv = argv[++i];
        else if (strcmp(argv[i], "--live-ppm") == 0 && i + 1 < argc) live_ppm = argv[++i];
        else if (strcmp(argv[i], "--theme") == 0 && i + 1 < argc) theme_ovr = argv[++i];
        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) max_frames = (uint32_t)strtoul(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--wait-shm-ms") == 0 && i + 1 < argc) wait_shm_ms = (uint32_t)strtoul(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--show-menu") == 0) open_menu_init = true;
    }

    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    f1_config_t cfg;
    (void)f1_config_load(&cfg, cfg_path);
    char saved_themes_dir[128];
    snprintf(saved_themes_dir, sizeof(saved_themes_dir), "%s",
             themes_ovr ? themes_ovr : cfg.themes_dir);
    snprintf(cfg.themes_dir, sizeof(cfg.themes_dir), "%s", saved_themes_dir);

    char pref_theme[64];
    pref_theme[0] = '\0';
    (void)f1_menu_load_user_conf(&cfg, pref_theme, user_conf);
    /* Never let user pref override explicit themes_dir */
    snprintf(cfg.themes_dir, sizeof(cfg.themes_dir), "%s", saved_themes_dir);

    e84_shm_chan_t shm;
    memset(&shm, 0, sizeof(shm));
    shm.fd = -1;
    uint32_t waited = 0u;
    while (!g_stop) {
        if (e84_shm_open_reader(&shm, shm_path)) break;
        if (waited >= wait_shm_ms) {
            fprintf(stderr, "[e84_dash_ui] WARN: shm %s unavailable after %ums (continuing with offline fallback)\n",
                    shm_path, waited);
            break;
        }
        sleep_ms(50u);
        waited += 50u;
    }

    e84_ctrl_chan_t ctrl;
    (void)e84_ctrl_open_client(&ctrl, ctrl_path);

    e84_theme_buf_t *tbuf = (e84_theme_buf_t *)calloc(1u, sizeof(e84_theme_buf_t));
    if (!tbuf) {
        fprintf(stderr, "[e84_dash_ui] FATAL: out of memory allocating theme buffer\n");
        e84_ctrl_close(&ctrl);
        e84_shm_close(&shm);
        return 1;
    }

    uint32_t *canvas = NULL;
    int32_t stride_px = E84_GFX_W;
#ifdef E84_QNX_NATIVE
    CfQnxGfx qnx_gfx;
    CfLmgr qnx_view;
    bool qnx_visible = false;
    int dw = 0, dh = 0;
    unsigned stride_bytes = 0;
    if (cf_qnx_gfx_init(&qnx_gfx, &dw, &dh) != 0 || dw != E84_GFX_W || dh != E84_GFX_H ||
        cf_lmgr_open(&qnx_view, &cf_qnx_lmgr_ops, &qnx_gfx, E84_GFX_W, E84_GFX_H) != 0) {
        fprintf(stderr, "[e84_dash_ui] FATAL: QNX GF/lmgr init failed (%dx%d)\n", dw, dh);
        free(tbuf);
        e84_ctrl_close(&ctrl);
        e84_shm_close(&shm);
        return 1;
    }
    canvas = (uint32_t *)cf_lmgr_canvas(&qnx_view, &stride_bytes);
    stride_px = (int32_t)(stride_bytes / 4u);
#else
    canvas = (uint32_t *)calloc((size_t)E84_GFX_W * (size_t)E84_GFX_H, 4u);
    if (!canvas) {
        free(tbuf);
        e84_ctrl_close(&ctrl);
        e84_shm_close(&shm);
        return 1;
    }
#endif

    e84_theme_mgr_t mgr;
    f1_theme_mgr_init(&mgr, tbuf, cfg.themes_dir);
    (void)f1_theme_mgr_rescan(&mgr, theme_ovr ? theme_ovr : (pref_theme[0] ? pref_theme : NULL));
    if (theme_ovr) {
        for (int32_t k = 0; k < mgr.count; ++k) {
            if (strcmp(mgr.themes[k].plugin->id_str, theme_ovr) == 0 ||
                strcmp(mgr.themes[k].filename, theme_ovr) == 0 ||
                strcmp(mgr.themes[k].plugin->slug, theme_ovr) == 0) {
                mgr.active_idx = k;
                break;
            }
        }
    }
    (void)f1_theme_mgr_select(&mgr, mgr.active_idx, canvas, stride_px);

    e84_menu_t menu;
    f1_menu_init(&menu);
    if (open_menu_init) {
        e84_menu_actions_t dummy;
        memset(&dummy, 0, sizeof(dummy));
        f1_menu_handle_key(&menu, IDRIVE_OPTION, &cfg, &mgr, mono_ms_lo(), &dummy);
    }

    script_ev_t sc_evs[64];
    int sc_n = script_str ? parse_script_keys(script_str, sc_evs, 64) : 0;

    fprintf(stdout, "[e84_dash_ui] READY shm=%s themes=%d rejected=%d active=%s\n",
            shm_path, mgr.count, mgr.rejected_count,
            mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "none");
    fflush(stdout);

    e84_telemetry_read_t tr;
    memset(&tr, 0, sizeof(tr));
    e84_dirty_list_t prev_dl;
    memset(&prev_dl, 0, sizeof(prev_dl));

    double draw_samples[512];
    int n_samples = 0;
    double total_blit_pct = 0.0;
    uint32_t perf_frames = 0u;
    uint32_t last_slow_ms = 0u;
    bool force_full = true;
    bool pdc_override = false;
    bool was_pdc = false;
    bool exit_oem = false;
    e84_menu_page_t last_menu_page = menu.page;
    uint32_t frame = 0u;
    double cur_fps = 60.0, cur_draw_ms = 0.0, cur_blit_pct = 0.0;

    while (!g_stop && !exit_oem && (max_frames == 0u || frame < max_frames)) {
        uint64_t f_start_ns = mono_ns();
        uint32_t now_ms = (uint32_t)((f_start_ns / 1000000ULL) & 0xFFFFFFFFULL);

        /* Poll live read-only SHM (PROT_READ only!) */
        if (shm.ptr) {
            (void)e84_shm_read(&shm, &tr);
        } else if ((frame % 30u) == 0u) {
            (void)e84_shm_open_reader(&shm, shm_path);
        }

        /* Handle scripted keys & optional file-based iDrive input channel */
        e84_menu_actions_t act;
        memset(&act, 0, sizeof(act));

        for (int si = 0; si < sc_n; ++si) {
            if (sc_evs[si].frame == frame) {
                bool do_rescan = false, do_exit = false;
                int pdc_cmd = -1;
                int32_t th_idx = -1;
                idrive_ev_t ev = parse_key_token(sc_evs[si].tok, &do_rescan, &do_exit, &pdc_cmd, &th_idx);
                if (do_rescan) act.rescan_themes = true;
                if (do_exit) exit_oem = true;
                if (pdc_cmd >= 0) pdc_override = (pdc_cmd != 0);
                if (th_idx >= 0 && th_idx < mgr.count) { act.theme_changed = true; act.new_theme_idx = th_idx; }
                if (ev != IDRIVE_NONE) f1_menu_handle_key(&menu, ev, &cfg, &mgr, now_ms, &act);
            }
        }

        if (input_file && input_file[0]) {
            char proc_path[320];
            if (snprintf(proc_path, sizeof(proc_path), "%s.proc", input_file) < (int)sizeof(proc_path) &&
                rename(input_file, proc_path) == 0) {
                FILE *kf = fopen(proc_path, "rb");
                if (kf) {
                    char line[64];
                    while (fgets(line, sizeof(line), kf)) {
                        size_t ln = strlen(line);
                        while (ln > 0u && (line[ln - 1u] == '\n' || line[ln - 1u] == '\r' || line[ln - 1u] == ' '))
                            line[--ln] = '\0';
                        if (ln == 0u) continue;
                        bool do_rescan = false, do_exit = false;
                        int pdc_cmd = -1;
                        int32_t th_idx = -1;
                        idrive_ev_t ev = parse_key_token(line, &do_rescan, &do_exit, &pdc_cmd, &th_idx);
                        if (do_rescan) {
                            char keep[64];
                            keep[0] = '\0';
                            if (mgr.count > 0) snprintf(keep, sizeof(keep), "%s", mgr.themes[mgr.active_idx].filename);
                            (void)f1_theme_mgr_rescan(&mgr, keep);
                            (void)f1_theme_mgr_select(&mgr, mgr.active_idx, canvas, stride_px);
                            force_full = true;
                            fprintf(stdout, "E84-UI rescan f=%u loaded=%d rej=%d active=%s\n",
                                    frame, mgr.count, mgr.rejected_count,
                                    mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "none");
                            fflush(stdout);
                        }
                        if (do_exit) exit_oem = true;
                        if (pdc_cmd >= 0) pdc_override = (pdc_cmd != 0);
                        if (th_idx >= 0 && th_idx < mgr.count) { act.theme_changed = true; act.new_theme_idx = th_idx; }
                        if (ev != IDRIVE_NONE) f1_menu_handle_key(&menu, ev, &cfg, &mgr, now_ms, &act);
                    }
                    fclose(kf);
                }
                (void)unlink(proc_path);
            }
        }

        f1_menu_tick(&menu, now_ms, &act);

        /* Dispatch menu actions (frontend never touches backend internals directly!) */
        if (act.rescan_themes) {
            char keep[64];
            keep[0] = '\0';
            if (mgr.count > 0) snprintf(keep, sizeof(keep), "%s", mgr.themes[mgr.active_idx].filename);
            (void)f1_theme_mgr_rescan(&mgr, keep);
            (void)f1_theme_mgr_select(&mgr, mgr.active_idx, canvas, stride_px);
            force_full = true;
            fprintf(stdout, "E84-UI rescan f=%u loaded=%d rej=%d active=%s\n",
                    frame, mgr.count, mgr.rejected_count,
                    mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "none");
            fflush(stdout);
        }
        if (act.theme_changed) {
            (void)f1_theme_mgr_select(&mgr, act.new_theme_idx, canvas, stride_px);
            force_full = true;
            fprintf(stdout, "E84-UI theme f=%u idx=%d active=%s\n",
                    frame, mgr.active_idx,
                    mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "none");
            fflush(stdout);
        }
        if (act.request_gmax_reset) {
            e84_ctrl_request_gmax_reset(&ctrl);
        }
        if (act.request_bus_toggle) {
            bus_mode_t nxt = (tr.bus_mode == (uint32_t)BUS_MODE_HYBRID_UDS)
                             ? BUS_MODE_PASSIVE_KCAN : BUS_MODE_HYBRID_UDS;
            e84_ctrl_request_bus_mode(&ctrl, nxt);
        }
        if (act.request_restore_defaults) {
            f1_config_defaults(&cfg);
            snprintf(cfg.themes_dir, sizeof(cfg.themes_dir), "%s", saved_themes_dir);
            (void)f1_menu_save_user_conf(&cfg, mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "", user_conf);
            (void)f1_theme_mgr_select(&mgr, mgr.active_idx, canvas, stride_px);
            force_full = true;
        }
        if (act.request_export_diag) {
            double p50 = cur_draw_ms, p99 = cur_draw_ms;
            if (n_samples > 0) {
                double tmp[512];
                memcpy(tmp, draw_samples, (size_t)n_samples * sizeof(double));
                qsort(tmp, (size_t)n_samples, sizeof(double), cmp_double);
                p50 = tmp[n_samples / 2];
                p99 = tmp[(n_samples * 99) / 100];
            }
            export_diag_txt(diag_out, &tr, &mgr, &cfg, cur_fps, p50, p99, cur_blit_pct);
        }
        if (act.save_user_conf) {
            (void)f1_menu_save_user_conf(&cfg, mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "", user_conf);
        }
        if (act.full_redraw_needed) {
            (void)f1_theme_mgr_select(&mgr, mgr.active_idx, canvas, stride_px);
            force_full = true;
        }
        if (act.request_yield_oem) {
            exit_oem = true;
        }

        if (menu.page != last_menu_page) {
            last_menu_page = menu.page;
            fprintf(stdout, "E84-UI menu f=%u page=%d cursor=%d\n", frame, (int)menu.page, (int)menu.cursor);
            fflush(stdout);
        }

        /* Reverse / PDC yield: strictly release display ownership (0 dirty rects) */
        bool pdc_now = pdc_override || tr.snap.pdc_active;
        if (pdc_now || exit_oem) {
            if (!was_pdc) {
#ifdef E84_QNX_NATIVE
                (void)qnx_yield_oem(&qnx_view, &qnx_visible);
#endif
                fprintf(stdout, "E84-UI yield f=%u pdc=%d exit_oem=%d\n", frame, pdc_now ? 1 : 0, exit_oem ? 1 : 0);
                fflush(stdout);
                was_pdc = true;
            }
            frame++;
            if (!exit_oem) sleep_ms(33u);
            continue;
        }
        if (was_pdc && !pdc_now) {
            was_pdc = false;
            force_full = true;
            fprintf(stdout, "E84-UI resume f=%u\n", frame);
            fflush(stdout);
        }

        bool do_slow = (!tbuf->primed || force_full || (now_ms - last_slow_ms) >= cfg.slow_period_ms);
        if (do_slow) last_slow_ms = now_ms;

        e84_dirty_list_t dl;
        memset(&dl, 0, sizeof(dl));
        e84_theme_frame_ctx_t fctx;
        memset(&fctx, 0, sizeof(fctx));
        fctx.snap             = &tr.snap;
        fctx.bus_mode         = tr.bus_mode;
        fctx.source_tag       = tr.source_tag;
        fctx.rpm_shift_flash  = cfg.rpm_shift_flash;
        fctx.rpm_redline      = cfg.rpm_redline;
        fctx.torque_max_nm    = cfg.torque_max_nm;
        fctx.frame_seq        = frame;
        fctx.now_ms_lo        = now_ms;
        fctx.do_slow          = do_slow;
        fctx.force_full       = force_full;
        fctx.theme_slot_idx   = mgr.active_idx;
        fctx.theme_slot_total = mgr.count;

        f1_theme_mgr_render(&mgr, canvas, stride_px, &fctx, &dl);
        if (cfg.show_design_grid) {
            draw_safe_grid(&mgr.host_api, canvas, stride_px, &cfg, &dl);
        }
        f1_menu_render(&menu, &mgr.host_api, canvas, stride_px, &mgr, &cfg,
                       &tr, cur_fps, cur_draw_ms, cur_blit_pct, now_ms, &dl);

#ifdef E84_QNX_NATIVE
        (void)qnx_commit_dirty(&qnx_view, &dl, force_full ? NULL : &prev_dl, &qnx_visible, force_full);
#endif
        if (force_full) prev_dl.count = 0;
        else prev_dl = dl;
        if (frame == 0u || (frame % 25u) == 0u) {
            fprintf(stdout, "E84-UI frame=%u active=%s seq=%u menu=%d\n",
                    frame, mgr.count > 0 ? mgr.themes[mgr.active_idx].filename : "none",
                    tr.seq, (int)menu.page);
            fflush(stdout);
        }

        double draw_ms = (double)(mono_ns() - f_start_ns) / 1000000.0;
        double blit_pct = ((double)dl.drawn_px / (double)(E84_GFX_W * E84_GFX_H)) * 100.0;
        if (!force_full) {
            cur_draw_ms = draw_ms;
            cur_blit_pct = blit_pct;
            cur_fps = (draw_ms > 0.05) ? (1000.0 / draw_ms) : 999.0;
            if (cur_fps > (double)cfg.target_fps) cur_fps = (double)cfg.target_fps;
            if (n_samples < 512) draw_samples[n_samples++] = draw_ms;
            total_blit_pct += blit_pct;
            perf_frames++;
        }
        force_full = false;

        if (dump_ppm) {
            bool want_dump = dump_csv ? frame_in_csv(dump_csv, frame)
                                      : (max_frames > 0u && frame + 1u == max_frames);
            if (want_dump) {
                char pbuf[320];
                if (dump_csv) snprintf(pbuf, sizeof(pbuf), "%s_%03u.ppm", dump_ppm, frame);
                else snprintf(pbuf, sizeof(pbuf), "%s", dump_ppm);
                (void)save_ppm_native(pbuf, canvas, stride_px);
            }
        }
        if (live_ppm && live_ppm[0]) {
            char tbuf_path[320];
            snprintf(tbuf_path, sizeof(tbuf_path), "%s.tmp", live_ppm);
            if (save_ppm_native(tbuf_path, canvas, stride_px)) {
                (void)rename(tbuf_path, live_ppm);
            }
        }

        frame++;
        uint32_t budget_ms = (cfg.target_fps == 30u) ? 33u : 16u;
        uint32_t spent_ms = (uint32_t)((mono_ns() - f_start_ns) / 1000000ULL);
        if (spent_ms < budget_ms) sleep_ms(budget_ms - spent_ms);
    }

    if (n_samples > 0) {
        qsort(draw_samples, (size_t)n_samples, sizeof(double), cmp_double);
        double p50 = draw_samples[n_samples / 2];
        double p99 = draw_samples[(n_samples * 99) / 100];
        double avg_blit = perf_frames ? (total_blit_pct / (double)perf_frames) : 0.0;
        fprintf(stdout, "[e84_dash_ui] PERF frames=%u draw_p50=%.2fms draw_p99=%.2fms avg_blit=%.2f%% themes=%d\n",
                perf_frames, p50, p99, avg_blit, mgr.count);
    }

#ifdef E84_QNX_NATIVE
    (void)qnx_yield_oem(&qnx_view, &qnx_visible);
    (void)cf_lmgr_close(&qnx_view);
    cf_qnx_gfx_finish(&qnx_gfx);
#else
    free(canvas);
#endif
    f1_theme_mgr_shutdown(&mgr);
    free(tbuf);
    e84_ctrl_close(&ctrl);
    e84_shm_close(&shm);
    fprintf(stdout, "[e84_dash_ui] EXIT clean oem_yield=%d\n", exit_oem ? 1 : 0);
    return 0;
}
