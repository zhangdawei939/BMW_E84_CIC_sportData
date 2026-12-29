#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "e84_shm_telemetry.h"
#include "f1_config.h"
#include "f1_menu.h"
#include "f1_theme_mgr.h"
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_pass = 0;
#define CHECK(cond, msg) do { \
    if (!(cond)) { fprintf(stderr, "[FAIL] %s (line %d): %s\n", __func__, __LINE__, msg); exit(1); } \
    g_pass++; \
} while (0)

typedef struct {
    e84_shm_chan_t *writer;
    volatile int stop;
    uint32_t writes;
} writer_ctx_t;

static void *shm_writer_thread(void *arg) {
    writer_ctx_t *wc = (writer_ctx_t *)arg;
    telemetry_snapshot_t s;
    uint32_t i = 0;
    while (!__atomic_load_n(&wc->stop, __ATOMIC_ACQUIRE)) {
        memset(&s, 0, sizeof(s));
        uint16_t rpm = (uint16_t)(1000u + (i % 6000u));
        s.rpm = rpm; s.rpm_valid = true;
        s.speed_kmh = (uint16_t)(rpm / 40u); s.speed_valid = true;
        s.torque_ema_x10 = (int32_t)(rpm / 2u); s.torque_valid = true;
        s.coolant.value_c = (int16_t)(80 + (int)(rpm % 30u)); s.coolant.valid = true;
        s.oil.value_c = (int16_t)(90 + (int)(rpm % 30u)); s.oil.valid = true;
        s.iat.value_c = (int16_t)(25 + (int)(rpm % 20u)); s.iat.valid = true;
        e84_shm_publish(wc->writer, &s, i, BUS_MODE_HYBRID_UDS, i, i, 0u, 0u, 0u);
        __atomic_add_fetch(&wc->writes, 1u, __ATOMIC_RELAXED);
        if ((i & 63u) == 0u) sched_yield();
        i++;
    }
    return NULL;
}

static void test_shm_seqlock_and_ctrl(void) {
    const char *sp = "/tmp/e84_ut_shm_v1";
    const char *cp = "/tmp/e84_ut_ctrl_v1";
    unlink(sp); unlink(cp);

    e84_shm_chan_t w, r;
    e84_ctrl_chan_t cw, cr;
    CHECK(e84_shm_create_writer(&w, sp, E84_SRC_SIM_DEMO), "create shm writer");
    CHECK(e84_shm_open_reader(&r, sp), "open shm reader PROT_READ");
    CHECK(!r.is_writer, "reader marked non-writer");
    e84_shm_chan_t second;
    CHECK(!e84_shm_create_writer(&second, sp, E84_SRC_UNAVAILABLE), "reject competing SHM writer");
    e84_telemetry_read_t tr = {.seq = 42u, .heartbeat_ms_lo = UINT32_MAX - 10u};
    CHECK(!e84_shm_read(&r, &tr) && tr.seq == 42u, "read failure preserves previous sample");
    CHECK(e84_shm_is_fresh(&tr, 5u, 20u), "fresh heartbeat across clock wrap");
    CHECK(!e84_shm_is_fresh(&tr, 15u, 20u), "reject stale heartbeat across clock wrap");

    /* Attempt symlink rejection */
    const char *sym = "/tmp/e84_ut_shm_sym";
    unlink(sym);
    CHECK(symlink(sp, sym) == 0, "create test symlink");
    e84_shm_chan_t bad;
    CHECK(!e84_shm_open_reader(&bad, sym), "reject symlink shm");
    unlink(sym);

    /* Multi-thread SeqLock coherence test */
    writer_ctx_t wc = { &w, 0, 0 };
    pthread_t tid;
    CHECK(pthread_create(&tid, NULL, shm_writer_thread, &wc) == 0, "start writer thread");
    int coherent = 0;
    for (int i = 0; i < 1000000 && (coherent < 200 || __atomic_load_n(&wc.writes, __ATOMIC_RELAXED) < 200u); ++i) {
        if (e84_shm_read(&r, &tr) && tr.seq >= 2u) {
            CHECK(tr.snap.speed_kmh == (uint16_t)(tr.snap.rpm / 40u), "no torn speed vs rpm");
            CHECK(tr.snap.torque_ema_x10 == (int32_t)(tr.snap.rpm / 2u), "no torn torque vs rpm");
            CHECK(tr.snap.coolant.value_c == (int16_t)(80 + (int)(tr.snap.rpm % 30u)), "no torn coolant");
            coherent++;
        }
    }
    __atomic_store_n(&wc.stop, 1, __ATOMIC_RELEASE);
    pthread_join(tid, NULL);
    CHECK(coherent >= 200 && wc.writes >= 200u, "coherent SeqLock reads under contention");

    /* Verify write-on-reader is a no-op */
    uint32_t seq_before = r.ptr->seq;
    telemetry_snapshot_t dummy;
    memset(&dummy, 0, sizeof(dummy));
    e84_shm_publish(&r, &dummy, 999u, 0u, 0u, 0u, 0u, 0u, 0u);
    CHECK(r.ptr->seq == seq_before, "reader cannot publish");

    dummy.rpm_valid = true;
    e84_shm_publish_source(&w, &dummy, 1000u, BUS_MODE_PASSIVE_KCAN, E84_SRC_HMI_CACHE);
    CHECK(e84_shm_read(&r, &tr) && tr.source_tag == E84_SRC_HMI_CACHE && tr.snap.rpm_valid &&
          tr.safety_flags == 0u, "cache tag and display snapshot are published together");
    CHECK(!e84_shm_is_fresh(&tr, 2001u, 1000u), "cache heartbeat expires");
    dummy.rpm_valid = false;
    e84_shm_publish_source(&w, &dummy, 2002u, BUS_MODE_PASSIVE_KCAN, E84_SRC_UNAVAILABLE);
    CHECK(e84_shm_read(&r, &tr) && tr.source_tag == E84_SRC_UNAVAILABLE && !tr.snap.rpm_valid,
          "cache disconnect invalidates the display snapshot");

    /* Control mailbox round-trip */
    CHECK(e84_ctrl_create_owner(&cw, cp), "create ctrl owner");
    CHECK(e84_ctrl_open_client(&cr, cp), "open ctrl client");
    bool gm = false, bm = false;
    bus_mode_t mode = BUS_MODE_PASSIVE_KCAN;
    CHECK(!e84_ctrl_poll(&cw, &gm, &bm, &mode), "no spurious ctrl events");
    e84_ctrl_request_gmax_reset(&cr);
    e84_ctrl_request_bus_mode(&cr, BUS_MODE_HYBRID_UDS);
    CHECK(e84_ctrl_poll(&cw, &gm, &bm, &mode), "ctrl poll received requests");
    CHECK(gm && bm && mode == BUS_MODE_HYBRID_UDS, "ctrl gmax + bus mode decoded");
    CHECK(!e84_ctrl_poll(&cw, &gm, &bm, &mode), "ctrl events consumed once");

    e84_ctrl_close(&cr); e84_ctrl_close(&cw);
    e84_shm_close(&r); e84_shm_close(&w);
    unlink(sp); unlink(cp);
    printf("[PASS] test_shm_seqlock_and_ctrl (%u writes, %d coherent reads)\n", wc.writes, coherent);
}

static void fill_track_snap(telemetry_snapshot_t *s, uint16_t rpm, uint16_t spd, uint8_t gear) {
    memset(s, 0, sizeof(*s));
    s->rpm = rpm; s->rpm_valid = true;
    s->speed_kmh = spd; s->speed_valid = true;
    s->gear_mode = GEAR_M; s->gear_num = gear; s->gear_valid = true;
    s->torque_ema_x10 = 3180; s->torque_valid = true;
    s->thr_pct = 96; s->thr_valid = true;
    s->brk_active = false; s->brk_valid = true;
    s->steer_deg_x10 = -101; s->steer_valid = true;
    s->g_lat_x100 = -45; s->g_lon_x100 = 62; s->g_total_x100 = 77; s->g_max_x100 = 128; s->g_valid = true;
    s->coolant.value_c = 98; s->coolant.valid = true;
    s->oil.value_c = 116; s->oil.valid = true;
    s->iat.value_c = 40; s->iat.valid = true;
}

static bool copy_file(const char *src, const char *dst) {
    FILE *fi = fopen(src, "rb"), *fo = fopen(dst, "wb");
    char buf[4096];
    size_t n;
    if (!fi || !fo) { if (fi) fclose(fi); if (fo) fclose(fo); return false; }
    while ((n = fread(buf, 1, sizeof(buf), fi)) > 0) {
        if (fwrite(buf, 1, n, fo) != n) { fclose(fi); fclose(fo); return false; }
    }
    fclose(fi); fclose(fo);
    return true;
}

static void test_plugins_and_visual_fixes(void) {
    e84_theme_buf_t *tbuf = (e84_theme_buf_t *)calloc(1, sizeof(e84_theme_buf_t));
    uint32_t *canvas = (uint32_t *)calloc(E84_GFX_W * E84_GFX_H, 4);
    uint32_t *ref_canvas = (uint32_t *)calloc(E84_GFX_W * E84_GFX_H, 4);
    CHECK(tbuf && canvas && ref_canvas, "alloc canvases");

    e84_theme_mgr_t mgr;
    f1_theme_mgr_init(&mgr, tbuf, "build/themes");
    int32_t n = f1_theme_mgr_rescan(&mgr, NULL);
    CHECK(n == 9, "all 9 theme .so plugins loaded");
    CHECK(mgr.rejected_count == 0, "zero rejected valid plugins");

    telemetry_snapshot_t s_track, s_inv;
    fill_track_snap(&s_track, 7306u, 192u, 4u);
    memset(&s_inv, 0, sizeof(s_inv));

    e84_theme_frame_ctx_t fctx;
    memset(&fctx, 0, sizeof(fctx));
    fctx.bus_mode = BUS_MODE_HYBRID_UDS;
    fctx.rpm_shift_flash = 6500u;
    fctx.rpm_redline = 7000u;
    fctx.torque_max_nm = 350u;
    fctx.do_slow = true;
    fctx.theme_slot_total = 9;

    /* Render every single plugin under valid & invalid telemetry */
    int idx_06 = -1, idx_07 = -1;
    for (int32_t i = 0; i < mgr.count; ++i) {
        e84_dirty_list_t dl;
        memset(&dl, 0, sizeof(dl));
        CHECK(f1_theme_mgr_select(&mgr, i, canvas, E84_GFX_W), "select plugin");
        fctx.snap = &s_track; fctx.force_full = true; fctx.frame_seq = 0u; fctx.theme_slot_idx = i;
        f1_theme_mgr_render(&mgr, canvas, E84_GFX_W, &fctx, &dl);
        CHECK(dl.count > 0 && dl.drawn_px > 0, "plugin emitted dirty rects on valid frame");

        memset(&dl, 0, sizeof(dl));
        fctx.snap = &s_inv; fctx.force_full = false; fctx.frame_seq = 2u; fctx.do_slow = true;
        f1_theme_mgr_render(&mgr, canvas, E84_GFX_W, &fctx, &dl);

        if (strcmp(mgr.themes[i].plugin->id_str, "06") == 0) idx_06 = i;
        if (strcmp(mgr.themes[i].plugin->id_str, "07") == 0) idx_07 = i;
    }
    CHECK(idx_06 >= 0 && idx_07 >= 0, "found #06 and #07 plugins");

    /* Visual Regression Guard 1: #06 GT3 High Noon has ZERO horizontal yellow chord line at y=80..87 */
    f1_theme_mgr_select(&mgr, idx_06, canvas, E84_GFX_W);
    e84_dirty_list_t dl;
    memset(&dl, 0, sizeof(dl));
    fctx.snap = &s_track; fctx.force_full = true; fctx.frame_seq = 0u; fctx.theme_slot_idx = idx_06;
    f1_theme_mgr_render(&mgr, canvas, E84_GFX_W, &fctx, &dl);
    int yellow_chord_px = 0;
    for (int y = 80; y <= 87; ++y) {
        for (int x = 530; x <= 750; ++x) {
            if (x >= 632 && x <= 648) continue; /* allow small needle tip / center triangle */
            uint32_t p = canvas[(size_t)y * E84_GFX_W + x];
            uint32_t r = (p >> 24) & 0xFFu, g = (p >> 16) & 0xFFu, b = (p >> 8) & 0xFFu;
            if (r > 210u && g > 170u && b < 80u) yellow_chord_px++;
        }
    }
    CHECK(yellow_chord_px == 0, "#06 GT3 has zero horizontal yellow chord pixels");

    /* Visual Regression Guard 2: #07 Audi RS Runway has zero inner trapezoid slab notch on 142/M3 -> 185/M4 */
    telemetry_snapshot_t s_142, s_185;
    fill_track_snap(&s_142, 6718u, 142u, 3u);
    fill_track_snap(&s_185, 7120u, 185u, 4u);

    f1_theme_mgr_select(&mgr, idx_07, canvas, E84_GFX_W);
    memset(&dl, 0, sizeof(dl));
    fctx.snap = &s_142; fctx.force_full = true; fctx.frame_seq = 0u; fctx.theme_slot_idx = idx_07;
    f1_theme_mgr_render(&mgr, canvas, E84_GFX_W, &fctx, &dl);
    memset(&dl, 0, sizeof(dl));
    fctx.snap = &s_185; fctx.force_full = false; fctx.frame_seq = 2u;
    f1_theme_mgr_render(&mgr, canvas, E84_GFX_W, &fctx, &dl);

    /* Fresh reference frame directly at 185/M4 */
    f1_theme_mgr_select(&mgr, idx_07, ref_canvas, E84_GFX_W);
    memset(&dl, 0, sizeof(dl));
    fctx.snap = &s_185; fctx.force_full = true; fctx.frame_seq = 2u;
    f1_theme_mgr_render(&mgr, ref_canvas, E84_GFX_W, &fctx, &dl);

    int notch_diff = 0;
    for (int y = 148; y <= 330; ++y) {
        for (int x = 500; x <= 780; ++x) {
            uint32_t c1 = canvas[(size_t)y * E84_GFX_W + x];
            uint32_t c2 = ref_canvas[(size_t)y * E84_GFX_W + x];
            if (c1 != c2) {
                if (notch_diff < 12)
                    fprintf(stderr, "  diff(%d,%d): inc=0x%08X ref=0x%08X\n", x, y, c1, c2);
                notch_diff++;
            }
        }
    }
    CHECK(notch_diff == 0, "#07 RS Runway incremental transition matches full reference pixel-for-pixel (0 notch)");

    f1_theme_mgr_shutdown(&mgr);

    /* Empty dir -> fallback theme */
    char empty_dir[] = "/tmp/e84_empty_themes_XXXXXX";
    CHECK(mkdtemp(empty_dir) != NULL, "create empty temp dir");
    f1_theme_mgr_init(&mgr, tbuf, empty_dir);
    CHECK(f1_theme_mgr_rescan(&mgr, NULL) == 1 && mgr.themes[0].is_builtin, "empty dir uses built-in fallback");
    f1_theme_mgr_shutdown(&mgr);
    rmdir(empty_dir);

    /* Symlink, corrupt ELF, wrong-ABI rejection + hot-reload rescan */
    char hot_dir[] = "/tmp/e84_hot_themes_XXXXXX";
    CHECK(mkdtemp(hot_dir) != NULL, "create hot temp dir");
    char p1[320], p2[320], p3[320], p4[320], p5[320];
    snprintf(p1, sizeof(p1), "%s/01_bmw_id7.so", hot_dir);
    snprintf(p2, sizeof(p2), "%s/02_symlink.so", hot_dir);
    snprintf(p3, sizeof(p3), "%s/03_corrupt.so", hot_dir);
    snprintf(p4, sizeof(p4), "%s/04_wrong_abi.so", hot_dir);
    snprintf(p5, sizeof(p5), "%s/05_amg_super.so", hot_dir);

    CHECK(copy_file("build/themes/01_bmw_id7.so", p1), "copy 01");
    CHECK(symlink(p1, p2) == 0, "create symlink .so");
    FILE *cf = fopen(p3, "wb"); CHECK(cf != NULL, "create corrupt .so"); fputs("not an elf", cf); fclose(cf);
    CHECK(copy_file("build/bad_plugins/99_wrong_abi.so", p4), "copy wrong-abi .so");

    f1_theme_mgr_init(&mgr, tbuf, hot_dir);
    CHECK(f1_theme_mgr_rescan(&mgr, NULL) == 1, "only 1 valid plugin accepted");
    CHECK(mgr.rejected_count == 3, "3 invalid plugins rejected (symlink, corrupt, wrong ABI)");

    /* Hot-add second valid plugin without restart! */
    CHECK(copy_file("build/themes/04_amg_super.so", p5), "hot-copy 05");
    CHECK(f1_theme_mgr_rescan(&mgr, NULL) == 2, "hot rescan picked up new .so");
    CHECK(strcmp(mgr.themes[mgr.active_idx].filename, "01_bmw_id7.so") == 0, "active theme preserved across rescan");

    f1_theme_mgr_shutdown(&mgr);
    unlink(p1); unlink(p2); unlink(p3); unlink(p4); unlink(p5); rmdir(hot_dir);
    free(ref_canvas); free(canvas); free(tbuf);
    printf("[PASS] test_plugins_and_visual_fixes (yellow_chord=%d, notch_diff=%d)\n", yellow_chord_px, notch_diff);
}

static void test_menu_option_b_and_persistence(void) {
    e84_theme_buf_t *tbuf = (e84_theme_buf_t *)calloc(1, sizeof(e84_theme_buf_t));
    uint32_t *canvas = (uint32_t *)calloc(E84_GFX_W * E84_GFX_H, 4);
    e84_theme_mgr_t mgr;
    f1_theme_mgr_init(&mgr, tbuf, "build/themes");
    CHECK(f1_theme_mgr_rescan(&mgr, NULL) == 9, "load 9 themes for menu test");
    f1_theme_mgr_select(&mgr, 0, canvas, E84_GFX_W);

    f1_config_t cfg;
    f1_config_defaults(&cfg);
    e84_menu_t m;
    f1_menu_init(&m);
    e84_menu_actions_t act;

    /* Option B anti-accidental-touch: CW/CCW while driving MUST be NO-OP */
    memset(&act, 0, sizeof(act));
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 100u, &act);
    CHECK(!f1_menu_is_open(&m) && !act.theme_changed, "CW ignored in MENU_CLOSED");
    f1_menu_handle_key(&m, IDRIVE_CCW, &cfg, &mgr, 110u, &act);
    CHECK(!f1_menu_is_open(&m) && !act.theme_changed, "CCW ignored in MENU_CLOSED");

    /* LONG_PUSH resets G-MAX; BACK yields OEM */
    f1_menu_handle_key(&m, IDRIVE_LONG_PUSH, &cfg, &mgr, 120u, &act);
    CHECK(act.request_gmax_reset, "LONG_PUSH requests gmax reset");
    f1_menu_handle_key(&m, IDRIVE_BACK, &cfg, &mgr, 130u, &act);
    CHECK(act.request_yield_oem, "BACK requests OEM yield when closed");

    /* OPTION opens drawer */
    f1_menu_handle_key(&m, IDRIVE_OPTION, &cfg, &mgr, 200u, &act);
    CHECK(f1_menu_is_open(&m) && m.page == MENU_ROOT, "OPTION opens MENU_ROOT");

    /* Enter THEMES, turn CW to preview #04, PUSH to save */
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 250u, &act);
    CHECK(m.page == MENU_THEMES, "PUSH enters MENU_THEMES");
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 300u, &act);
    CHECK(act.theme_changed && act.new_theme_idx == 1, "CW in MENU_THEMES previews next theme");
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 350u, &act);
    CHECK(act.save_user_conf, "PUSH in MENU_THEMES saves user conf");

    /* Verify render across pages without crash */
    e84_telemetry_read_t tr;
    memset(&tr, 0, sizeof(tr));
    fill_track_snap(&tr.snap, 6800u, 175u, 4u);
    e84_dirty_list_t dl;
    memset(&dl, 0, sizeof(dl));
    f1_menu_render(&m, &mgr.host_api, canvas, E84_GFX_W, &mgr, &cfg, &tr, 60.0, 4.2, 7.1, 400u, &dl);
    CHECK(dl.count > 0, "MENU_THEMES rendered dirty rects");

    f1_menu_handle_key(&m, IDRIVE_BACK, &cfg, &mgr, 450u, &act);
    CHECK(m.page == MENU_ROOT, "BACK returns to MENU_ROOT");
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 460u, &act);
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 470u, &act);
    CHECK(m.page == MENU_DISPLAY, "enter MENU_DISPLAY");
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 480u, &act);
    CHECK(cfg.target_fps == 30u, "toggle target_fps 60->30");
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 490u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 495u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 500u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 505u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 507u, &act);
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 510u, &act);
    CHECK(cfg.show_perf_hud && act.full_redraw_needed, "toggle perf HUD");

    /* 11-sensor diag page */
    f1_menu_handle_key(&m, IDRIVE_BACK, &cfg, &mgr, 520u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 530u, &act);
    f1_menu_handle_key(&m, IDRIVE_CW, &cfg, &mgr, 540u, &act);
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 550u, &act);
    CHECK(m.page == MENU_BUS_DIAG, "enter MENU_BUS_DIAG");
    f1_menu_render(&m, &mgr.host_api, canvas, E84_GFX_W, &mgr, &cfg, &tr, 60.0, 4.2, 7.1, 560u, &dl);
    f1_menu_handle_key(&m, IDRIVE_PUSH, &cfg, &mgr, 570u, &act);
    CHECK(act.request_bus_toggle, "BUS_DIAG toggles bus mode");

    /* Persistence round-trip */
    const char *uc = "/tmp/e84_ut_user.conf";
    unlink(uc);
    CHECK(f1_menu_save_user_conf(&cfg, "04_amg_super.so", uc), "save user conf");
    f1_config_t cfg2;
    f1_config_defaults(&cfg2);
    char loaded_name[64];
    CHECK(f1_menu_load_user_conf(&cfg2, loaded_name, uc), "load user conf");
    CHECK(strcmp(loaded_name, "04_amg_super.so") == 0, "persisted active theme name");
    CHECK(cfg2.target_fps == 30u && cfg2.show_perf_hud, "persisted fps & hud");
    unlink(uc);

    /* 10s inactivity auto-close */
    memset(&act, 0, sizeof(act));
    f1_menu_tick(&m, 570u + E84_MENU_AUTO_CLOSE_MS + 1u, &act);
    CHECK(!f1_menu_is_open(&m) && act.full_redraw_needed, "auto-close after 10s inactivity");

    f1_theme_mgr_shutdown(&mgr);
    free(canvas); free(tbuf);
    printf("[PASS] test_menu_option_b_and_persistence\n");
}

int main(void) {
    test_shm_seqlock_and_ctrl();
    test_plugins_and_visual_fixes();
    test_menu_option_b_and_persistence();
    printf("=== ALL DUAL-PROCESS / PLUGIN / MENU CHECKS PASSED (%d assertions) ===\n", g_pass);
    return 0;
}
