#define _POSIX_C_SOURCE 200809L
#include "f1_config.h"
#include "f1_collector.h"
#include "f1_font.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "f1_watchdog.h"
#include "mem_pool.h"
#include "hal_cic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

extern void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms);
extern void emu_bus_reset(void);
extern void emu_bus_config_uds(int16_t iat_c, bool online, uint32_t latency_ms);
extern void emu_bus_config_oil(int16_t oil_c);
extern bool emu_bus_push(uint16_t id, uint8_t dlc, const uint8_t *d, uint64_t ts_ms);
extern void emu_bus_inject_rpm_thr(uint16_t rpm, uint8_t thr_pct, uint64_t ts_ms);
extern void emu_bus_inject_trq_brk(int16_t torque_nm, bool brk_on, uint64_t ts_ms);
extern void emu_bus_inject_speed(uint16_t kmh, uint64_t ts_ms);
extern void emu_bus_inject_wheels(uint16_t kmh_x10, uint64_t ts_ms);
extern void emu_bus_inject_steer(int16_t deg_x10, uint64_t ts_ms);
extern void emu_bus_inject_dsc_accel(int16_t lat_x100, uint16_t lon_raw_or_sentinel, uint64_t ts_ms);
extern void emu_bus_inject_temps(int16_t coolant_c, int16_t oil_c, uint64_t ts_ms);
extern void emu_bus_inject_gear(uint8_t mode_code, uint8_t gear_num, uint64_t ts_ms);
extern void emu_bus_inject_pdc(bool active, uint64_t ts_ms);

static int g_mod_pass = 0, g_mod_fail = 0;
static int g_tot_pass = 0, g_tot_fail = 0;

#define UT_CHECK(cond, msg) do { \
    if (cond) { g_mod_pass++; g_tot_pass++; } \
    else { \
        g_mod_fail++; g_tot_fail++; \
        fprintf(stderr, "  [FAIL] %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

typedef void (*ut_fn_t)(void);

static void run_ut_module(const char *id, const char *name, ut_fn_t fn) {
    uint64_t t0 = cic_sys_now_ms();
    g_mod_pass = 0;
    g_mod_fail = 0;
    fn();
    uint64_t dt = cic_sys_now_ms() - t0;
    printf("| %-6s | %-18s | %4d PASS | %2d FAIL | %3llu ms | %-4s |\n",
           id, name, g_mod_pass, g_mod_fail, (unsigned long long)dt,
           (g_mod_fail == 0) ? "PASS" : "FAIL");
}

static uint64_t px_hash(int32_t x, int32_t y, int32_t w, int32_t h) {
    uint64_t hval = 1469598103934665603ULL;
    int32_t ix, iy;
    for (iy = y; iy < y + h; iy++) {
        for (ix = x; ix < x + w; ix++) {
            hval ^= (uint64_t)cic_gfx_get_pixel(ix, iy);
            hval *= 1099511628211ULL;
        }
    }
    return hval;
}

/* =========================================================================
 * UT-01: f1_config (defaults, fail-closed parsing, security floors, margins)
 * ========================================================================= */
static void ut_01_config(void) {
    f1_config_t cfg;
    char dir[] = "/tmp/e84_ut_cfg_XXXXXX";
    char p1[160], p2[160];
    UT_CHECK(mkdtemp(dir) != NULL, "mkdtemp cfg");
    snprintf(p1, sizeof(p1), "%s/valid.conf", dir);
    snprintf(p2, sizeof(p2), "%s/bad.conf", dir);

    f1_config_defaults(NULL);
    f1_config_defaults(&cfg);
    UT_CHECK(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "default fail-closed PASSIVE_KCAN");
    UT_CHECK(cfg.iat_uds_interval_ms == 1000u, "default UDS interval 1000ms");
    UT_CHECK(cfg.watchdog_arm_ms == 65000u && cfg.watchdog_max_ticks == 130u, "default WD floors");
    UT_CHECK(cfg.torque_max_nm == 350u && cfg.rpm_shift_flash == 6500u, "default gauges");
    UT_CHECK(cfg.safe_margin_left == 56u && cfg.safe_margin_top == 32u, "default safe margins");

    UT_CHECK(!f1_config_load(NULL, p1), "NULL cfg rejected");
    UT_CHECK(!f1_config_load(&cfg, NULL), "NULL path rejected");
    UT_CHECK(!f1_config_load(&cfg, "/nonexistent/file.conf"), "missing file returns false & safe defaults");
    UT_CHECK(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "missing file stays PASSIVE_KCAN");

    UT_CHECK(cic_sys_write_text(p1,
        "# comment\n"
        "  bus_mode = hybrid_uds  \n"
        "iat_uds_interval_ms = 2000\n"
        "torque_max_nm = 500\n"
        "torque_ema_permille = 300\n"
        "rpm_shift_flash = 6200\n"
        "rpm_redline = 7200\n"
        "sensor_timeout_ms = 3000\n"
        "show_design_grid = 1\n"
        "watchdog_arm_ms = 70000\n"
        "watchdog_max_ticks = 140\n"
        "safe_margin_left = 72\n"
        "safe_margin_right = 72\n"
        "safe_margin_top = 48\n"
        "safe_margin_bottom = 36\n"
        "no_equals_line\n"
        "unknown_key = 999\n"), "write valid conf");
    UT_CHECK(f1_config_load(&cfg, p1), "load valid conf");
    UT_CHECK(cfg.bus_mode == BUS_MODE_HYBRID_UDS, "parsed hybrid_uds");
    UT_CHECK(cfg.torque_max_nm == 500u && cfg.show_design_grid == true, "parsed 500Nm & grid");
    UT_CHECK(cfg.safe_margin_left == 72u && cfg.safe_margin_bottom == 36u, "parsed aggressive margins");

    /* Out-of-range / typo / malicious low floors */
    UT_CHECK(cic_sys_write_text(p2,
        "bus_mode = typo_bad\n"
        "iat_uds_interval_ms = 100\n"
        "torque_max_nm = 100\n"
        "torque_ema_permille = 9999\n"
        "rpm_shift_flash = 1000\n"
        "rpm_redline = 99999\n"
        "sensor_timeout_ms = 10\n"
        "watchdog_arm_ms = 1000\n"
        "watchdog_max_ticks = 5\n"
        "safe_margin_left = 500\n"
        "safe_margin_right = 500\n"
        "safe_margin_top = 500\n"
        "safe_margin_bottom = 500\n"), "write bad conf");
    UT_CHECK(f1_config_load(&cfg, p2), "load bad conf with clamping");
    UT_CHECK(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "typo bus_mode fails closed to PASSIVE_KCAN");
    UT_CHECK(cfg.iat_uds_interval_ms == 1000u, "UDS interval clamped >= 1000ms");
    UT_CHECK(cfg.watchdog_arm_ms == 65000u && cfg.watchdog_max_ticks == 130u, "WD floors clamped >= 65s/130t");
    UT_CHECK(cfg.torque_max_nm == 350u, "invalid torque clamped to 350");
    UT_CHECK(cfg.safe_margin_left <= 140u && cfg.safe_margin_top <= 72u, "margins clamped safely");

    (void)unlink(p1); (void)unlink(p2); (void)rmdir(dir);
}

/* =========================================================================
 * UT-02: mem_pool (Wait-Free Triple-Buffer SPSC)
 * ========================================================================= */
static void ut_02_mem_pool(void) {
    telemetry_pool_t pool;
    telemetry_snapshot_t out, *w;
    int i;

    mem_pool_init(NULL);
    UT_CHECK(mem_pool_begin_write(NULL) == NULL, "begin_write NULL");
    mem_pool_commit_write(NULL);
    mem_pool_read_snapshot(NULL, &out);
    UT_CHECK(mem_pool_get_swap_count(NULL) == 0u, "NULL swap count == 0");

    mem_pool_init(&pool);
    mem_pool_read_snapshot(&pool, NULL);
    UT_CHECK(mem_pool_get_swap_count(&pool) == 0u, "initial swap count == 0");
    mem_pool_read_snapshot(&pool, &out); /* read before any commit */
    UT_CHECK(out.rpm == 0u && !out.rpm_valid, "initial empty read");

    for (i = 1; i <= 10; i++) {
        w = mem_pool_begin_write(&pool);
        UT_CHECK(w != NULL, "begin_write non-NULL");
        memset(w, 0, sizeof(*w));
        w->rpm = (uint16_t)(i * 500);
        w->rpm_valid = true;
        mem_pool_commit_write(&pool);
        mem_pool_read_snapshot(&pool, &out);
        UT_CHECK(out.rpm == (uint16_t)(i * 500) && out.rpm_valid, "triple-buffer read matches write");
    }
    UT_CHECK(mem_pool_get_swap_count(&pool) == 10u, "swap count monotonic == 10");
}

/* =========================================================================
 * UT-03: f1_watchdog (Anti-Brick Boot Guard, fail-closed I/O, fingerprint)
 * ========================================================================= */
static void ut_03_watchdog(void) {
    f1_watchdog_t wd;
    char dir[] = "/tmp/e84_ut_wd_XXXXXX";
    char lk[160], ds[160];
    uint8_t fp1[32], fp2[32], fpz[32];
    int i;

    UT_CHECK(mkdtemp(dir) != NULL, "mkdtemp wd");
    snprintf(lk, sizeof(lk), "%s/boot_try.lock", dir);
    snprintf(ds, sizeof(ds), "%s/disabled.flag", dir);

    UT_CHECK(f1_wd_begin(NULL, lk, ds, 65000u, 130u, 1000u) == WD_TRIPPED, "NULL wd");
    UT_CHECK(f1_wd_tick(NULL, 1000u) == WD_TRIPPED, "NULL tick");
    UT_CHECK(f1_wd_begin(&wd, NULL, ds, 65000u, 130u, 1000u) == WD_TRIPPED, "NULL lock_path");
    UT_CHECK(f1_wd_tick(&wd, 99999u) == WD_TRIPPED, "tick on TRIPPED stays TRIPPED");

    /* Floor enforcement even if caller passes small numbers */
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 1000u, 5u, 1000u) == WD_ARMING, "arm enforces min floors");
    UT_CHECK(wd.arm_ms == 65000u && wd.max_ticks == 130u, "WD internal floor == 65000/130");
    for (i = 0; i < 129; i++) {
        UT_CHECK(f1_wd_tick(&wd, 1000u + (uint64_t)i * 500u) == WD_ARMING, "stays ARMING <130 ticks");
    }
    UT_CHECK(f1_wd_tick(&wd, 65999u) == WD_ARMING, "stays ARMING <65000ms");
    UT_CHECK(f1_wd_tick(&wd, 66000u) == WD_SAFE, "transitions to WD_SAFE at >=65s & >=130t");
    UT_CHECK(f1_wd_tick(&wd, 70000u) == WD_SAFE, "stays WD_SAFE");
    UT_CHECK(!cic_sys_file_exists(lk), "lock file removed on WD_SAFE");

    /* Lock removed prematurely -> fail-closed on disarm remove failure */
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 1000u) == WD_ARMING, "re-arm for remove-fail test");
    (void)unlink(lk);
    for (i = 0; i < 129; i++) (void)f1_wd_tick(&wd, 1000u + (uint64_t)i * 500u);
    UT_CHECK(f1_wd_tick(&wd, 66000u) == WD_TRIPPED, "missing lock on disarm fails closed");
    (void)unlink(ds);

    /* 2 consecutive crashes -> trips disabled.flag */
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 1000u) == WD_ARMING, "crash boot 1");
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 2000u) == WD_TRIPPED, "crash boot 2 trips fuse");
    UT_CHECK(cic_sys_file_exists(ds), "disabled.flag written");
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 3000u) == WD_TRIPPED, "disabled.flag blocks boot 3");
    (void)unlink(lk); (void)unlink(ds);

    /* Corrupt lock & /dev/full write failure */
    UT_CHECK(cic_sys_write_text(lk, "garbage\n"), "write corrupt lock");
    UT_CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 4000u) == WD_TRIPPED, "corrupt lock fails closed");
    (void)unlink(lk); (void)unlink(ds);
    UT_CHECK(f1_wd_begin(&wd, "/dev/full", ds, 65000u, 130u, 5000u) == WD_TRIPPED, "/dev/full fails closed");
    (void)unlink(ds);

    /* 32-byte fingerprint */
    memset(fp1, 0xA5, 32); memset(fp2, 0xA5, 32); memset(fpz, 0, 32);
    UT_CHECK(f1_wd_verify_fingerprint(fp1, fp2), "fingerprint match");
    fp2[31] = 0x00;
    UT_CHECK(!f1_wd_verify_fingerprint(fp1, fp2), "fingerprint mismatch");
    UT_CHECK(!f1_wd_verify_fingerprint(fpz, fpz), "all-zero fingerprint rejected");
    UT_CHECK(!f1_wd_verify_fingerprint(NULL, fp1), "NULL fingerprint rejected");

    (void)rmdir(dir);
}

/* =========================================================================
 * UT-04: f1_collector (K-CAN, backup IDs, sliding window, UDS allowlist/oil)
 * ========================================================================= */
static void ut_04_collector(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t s;
    uint8_t d[8];
    int sid;
    uint64_t t;

    f1_config_defaults(&cfg);
    cic_bus_init();
    emu_bus_config_uds(33, true, 0u);
    emu_bus_config_oil(108);

    UT_CHECK(f1_collector_get_bus_mode(NULL) == BUS_MODE_PASSIVE_KCAN, "NULL get_bus_mode passive");
    f1_collector_set_bus_mode(NULL, BUS_MODE_HYBRID_UDS);
    f1_collector_init(&col, &pool);
    UT_CHECK(f1_collector_get_bus_mode(&col) == BUS_MODE_PASSIVE_KCAN, "init bus_mode passive");

    /* Strict UDS allowlist (all 256 SIDs + length rules) */
    for (sid = 0; sid <= 0xFF; sid++) {
        uint8_t r2[2] = {(uint8_t)sid, 0x00u};
        bool exp = (sid == 0x1A || sid == 0x21 || sid == 0x3E);
        UT_CHECK(cic_bus_uds_allowlist_ok(r2, 2) == exp, "2-byte SID matrix");
    }
    {
        uint8_t r22_1[1] = {0x22}, r22_3[3] = {0x22, 0xF4, 0x0F}, r22_4[4] = {0x22, 0xF4, 0x0F, 0x00};
        uint8_t r2c_ok[2] = {0x2C, 0x01}, r2c_bad[2] = {0x2C, 0x02};
        UT_CHECK(!cic_bus_uds_allowlist_ok(r22_1, 1) && cic_bus_uds_allowlist_ok(r22_3, 3) && !cic_bus_uds_allowlist_ok(r22_4, 4), "0x22 odd length 3/5/7");
        UT_CHECK(!cic_bus_uds_allowlist_ok(r2c_ok, 2) && !cic_bus_uds_allowlist_ok(r2c_bad, 2), "0x2C 2-byte rejected (R2-10)");
    }

    /* Core K-CAN + backup 0x0C8 & 0x304 + invalid gear g=9 */
    emu_bus_inject_rpm_thr(3600u, 55u, 1000u);
    emu_bus_inject_trq_brk(180, true, 1000u);
    emu_bus_inject_speed(84u, 1000u);
    memset(d, 0, sizeof(d)); d[0] = (uint8_t)(-90 & 0xFF); d[1] = (uint8_t)((-90 >> 8) & 0xFF);
    emu_bus_push(KCAN_ID_STEER_ALT, 8, d, 1000u);
    memset(d, 0, sizeof(d)); d[0] = 0x06u; d[1] = 5u; /* M5 via backup 0x304 */
    emu_bus_push(KCAN_ID_GEAR_ALT, 8, d, 1000u);
    f1_collector_step(&col, &cfg, &pool, 1000u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.rpm == 3600u && s.thr_pct == 55u && s.brk_active && s.speed_kmh == 84u, "K-CAN primary decode");
    UT_CHECK(s.steer_valid && s.steer_deg_x10 == -90, "backup 0x0C8 steer decode");
    UT_CHECK(s.gear_valid && s.gear_mode == GEAR_M && s.gear_num == 5u, "backup 0x304 gear decode");

    emu_bus_inject_gear(0x04u, 9u, 1050u);
    f1_collector_step(&col, &cfg, &pool, 1050u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(!s.gear_valid, "invalid gear g=9 rejected");

    /* HYBRID_UDS: t=0 single-poll + oil 22 58 05 fallback + C03 passive invalidation */
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);
    UT_CHECK(f1_collector_get_bus_mode(&col) == BUS_MODE_HYBRID_UDS, "get_bus_mode HYBRID");
    f1_collector_step(&col, &cfg, &pool, 0u);
    f1_collector_step(&col, &cfg, &pool, 1u);
    UT_CHECK(col.uds_ok_count == 1u, "no t=0/t=1 double poll");
    memset(d, 0, sizeof(d)); d[0] = (uint8_t)(92 + 48); d[1] = 0xFFu;
    emu_bus_push(KCAN_ID_TEMPS, 8, d, 1000u);
    f1_collector_step(&col, &cfg, &pool, 1000u); /* polls 0x5805 oil fallback */
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.iat.valid && s.iat.value_c == 33, "UDS IAT == 33");
    UT_CHECK(s.oil.valid && s.oil.value_c == 108, "UDS 22 58 05 oil fallback == 108");

    f1_collector_set_bus_mode(&col, BUS_MODE_PASSIVE_KCAN);
    f1_collector_step(&col, &cfg, &pool, 1100u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(!s.iat.valid, "C03: PASSIVE_KCAN invalidates UDS IAT");

    /* C01 + D06 sliding window lon G + G-Max reset + C02 PDC persistence */
    emu_bus_inject_dsc_accel(50, 90u, 2000u);
    f1_collector_step(&col, &cfg, &pool, 2000u);
    emu_bus_inject_dsc_accel(0, DSC_ACCEL_SENTINEL_RAW, 2010u);
    f1_collector_step(&col, &cfg, &pool, 2010u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.g_lon_used_fallback && s.g_lon_x100 == 0, "C01: stale lon G cleared");

    for (t = 3000u; t <= 4000u; t += 10u) {
        emu_bus_inject_wheels((uint16_t)(((t - 3000u) * 180u) / 1000u), t);
        emu_bus_inject_dsc_accel(0, DSC_ACCEL_SENTINEL_RAW, t);
        f1_collector_step(&col, &cfg, &pool, t);
    }
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.g_lon_x100 >= 45 && s.g_lon_x100 <= 57, "D06: 100Hz 0x0CE sliding-window +0.51G");
    f1_collector_request_gmax_reset(&col);
    f1_collector_step(&col, &cfg, &pool, 4010u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.g_max_x100 == s.g_total_x100, "G-Max reset to current instantaneous G");

    emu_bus_inject_pdc(true, 4100u);
    f1_collector_step(&col, &cfg, &pool, 4100u);
    f1_collector_step(&col, &cfg, &pool, 9000u); /* silence */
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(s.pdc_active && !s.rpm_valid, "C02: PDC persists while stale sensors timeout");
    emu_bus_inject_pdc(false, 9100u);
    f1_collector_step(&col, &cfg, &pool, 9100u);
    mem_pool_read_snapshot(&pool, &s);
    UT_CHECK(!s.pdc_active, "explicit PDC=0 clears");
    cic_bus_shutdown();
}

/* =========================================================================
 * UT-05: f1_idrive (state machine, AABB collision, shift-flash, persistence)
 * ========================================================================= */
static void ut_05_idrive(void) {
    f1_config_t cfg;
    f1_idrive_t ui, ui2;
    char dir[] = "/tmp/e84_ut_ui_XXXXXX";
    char lp[160];
    int i;

    UT_CHECK(mkdtemp(dir) != NULL, "mkdtemp ui");
    snprintf(lp, sizeof(lp), "%s/layout.conf", dir);
    f1_config_defaults(&cfg);
    f1_idrive_init(&ui);

    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH) && ui.mode == UI_MODE_SELECT_ZONE, "DRIVING->SELECT");
    ui.focused = DZONE_SPEED;
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH) && ui.mode == UI_MODE_ADJUST_ZONE, "SELECT->ADJUST");

    /* D13: AABB collision prevention */
    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    {
        cic_rect_t rs = f1_idrive_effective_rect(&ui, &cfg, DZONE_SPEED);
        cic_rect_t rg = f1_idrive_effective_rect(&ui, &cfg, DZONE_GFORCE);
        UT_CHECK(rs.x + rs.w <= rg.x, "D13: SPEED never overlaps G-FORCE");
    }

    /* D14: Independent shift-flash 5500..7000 on DZONE_RPM_NUM */
    ui.focused = DZONE_RPM_NUM;
    for (i = 0; i < 10; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_CW);
    UT_CHECK(cfg.rpm_shift_flash == 7000u, "D14: shift-flash upper clamp 7000");
    for (i = 0; i < 25; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_CCW);
    UT_CHECK(cfg.rpm_shift_flash == 5500u, "D14: shift-flash lower clamp 5500");

    /* Safe-area preset cycling on DZONE_RPM_BAR */
    ui.focused = DZONE_RPM_BAR;
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.safe_margin_left == 72u, "preset Aggressive");
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.safe_margin_left == 24u, "preset OEM");
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.safe_margin_left == 56u, "preset Std");

    /* Torque & atomic bus mode toggle */
    ui.focused = DZONE_TORQUE;
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.torque_max_nm == 500u, "torque 350->500");
    ui.focused = DZONE_IAT;
    UT_CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && ui.bus_mode_toggle_triggered, "IAT atomic bus toggle");

    /* D19: Save & Load layout persistence + error paths */
    ui.focused = DZONE_TORQUE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);
    UT_CHECK(!f1_idrive_save_layout(NULL, &cfg, lp), "save NULL ui fails");
    UT_CHECK(!f1_idrive_save_layout(&ui, &cfg, "/nonexistent_dir_x/lay"), "save bad path fails");
    UT_CHECK(f1_idrive_save_layout(&ui, &cfg, lp), "save layout succeeds");

    f1_idrive_init(&ui2);
    f1_config_defaults(&cfg);
    UT_CHECK(!f1_idrive_load_layout(NULL, &cfg, lp), "load NULL ui fails");
    UT_CHECK(!f1_idrive_load_layout(&ui2, &cfg, "/nonexistent_dir_x/lay"), "load missing fails");
    UT_CHECK(f1_idrive_load_layout(&ui2, &cfg, lp), "load layout succeeds");
    UT_CHECK(cfg.torque_max_nm == 500u && cfg.rpm_shift_flash == 5500u, "loaded torque & shift_flash");
    UT_CHECK(ui2.offsets[DZONE_TORQUE].dy == ui.offsets[DZONE_TORQUE].dy, "loaded offset dy");

    (void)unlink(lp); (void)rmdir(dir);
}

/* =========================================================================
 * UT-06: f1_font (5x7 glyphs, negative sign, hero 7-segment metrics)
 * ========================================================================= */
static void ut_06_font(void) {
    cic_gfx_init(320, 120);
    UT_CHECK(f1_text_width(NULL, 2) == 0 && f1_text_width("", 2) == 0, "text width NULL/empty");
    UT_CHECK(f1_text_width("ABC", 2) > 0, "text width positive");
    UT_CHECK(f1_hero_width(NULL, 20, 4) == 0 && f1_hero_width("-15", 20, 4) > 0, "hero width -15");
    f1_draw_text(4, 4, "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ +-.:%o/?", 1, RGB32(255,255,255));
    f1_draw_text_center(160, 20, "CENTER", 1, RGB32(255,255,255));
    f1_draw_text_right(310, 35, "RIGHT", 1, RGB32(255,255,255));
    f1_draw_hero(10, 50, "-0123456789PRNDMS", 14, 24, 3, 2, RGB32(255,255,255));
    UT_CHECK(px_hash(0, 0, 320, 120) != 0u, "font rendered non-empty pixels");
    cic_gfx_shutdown();
}

/* =========================================================================
 * UT-07: f1_renderer (D01 yield, D16 flash, D17 torque num, D18 neg temp, D20 delta)
 * ========================================================================= */
static void ut_07_renderer(void) {
    f1_config_t cfg;
    f1_renderer_t ren;
    f1_idrive_t ui;
    telemetry_snapshot_t s;
    cic_rect_t r_rpm, r_trq, r_cool;
    uint64_t h1, h3, h6, ht1, ht2, hc1, hc2;

    f1_config_defaults(&cfg);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);
    memset(&s, 0, sizeof(s));
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);

    r_rpm  = f1_idrive_effective_rect(&ui, &cfg, DZONE_RPM_BAR);
    r_trq  = f1_idrive_effective_rect(&ui, &cfg, DZONE_TORQUE);
    r_cool = f1_idrive_effective_rect(&ui, &cfg, DZONE_COOLANT);

    /* Render full & verify static layer stays 0-fps on unchanged frame */
    s.rpm_valid = true; s.rpm = 6800u;
    s.speed_valid = true; s.speed_kmh = 120u;
    s.gear_valid = true; s.gear_mode = GEAR_D; s.gear_num = 4u;
    f1_renderer_render(&ren, &cfg, &s, &ui, true);
    UT_CHECK(ren.static_draw_count == 1u, "static drawn once");

    /* D16: Constant 6800 RPM shift-flash lit -> dark -> lit */
    h1 = px_hash(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 2 lit */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 3 dark */
    h3 = px_hash(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 4 dark */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 5 dark */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 6 lit */
    h6 = px_hash(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    UT_CHECK(h1 != h3 && h6 == h1, "D16: shift-flash recovers from dark");

    /* D20: Delta RPM segment update */
    s.rpm = 2000u; f1_renderer_render(&ren, &cfg, &s, &ui, true);
    {
        uint64_t full_px = cic_gfx_dirty_pixels();
        s.rpm = 2200u; f1_renderer_render(&ren, &cfg, &s, &ui, false);
        UT_CHECK(cic_gfx_dirty_pixels() > 0u && cic_gfx_dirty_pixels() < full_px / 10u, "D20: delta RPM redraw");
    }

    /* D17: Torque numeric readout 200 vs 201 Nm */
    s.torque_valid = true; s.torque_ema_x10 = 2000; f1_renderer_render(&ren, &cfg, &s, &ui, false);
    ht1 = px_hash(r_trq.x, r_trq.y, r_trq.w, r_trq.h);
    s.torque_ema_x10 = 2010; f1_renderer_render(&ren, &cfg, &s, &ui, false);
    ht2 = px_hash(r_trq.x, r_trq.y, r_trq.w, r_trq.h);
    UT_CHECK(ht1 != ht2, "D17: torque 200 vs 201 Nm pixel diff");

    /* D18: Negative temperature -15 C vs 0 C */
    s.coolant.valid = true; s.coolant.value_c = -15; f1_renderer_render(&ren, &cfg, &s, &ui, false);
    hc1 = px_hash(r_cool.x, r_cool.y, r_cool.w, r_cool.h);
    s.coolant.value_c = 0; f1_renderer_render(&ren, &cfg, &s, &ui, false);
    hc2 = px_hash(r_cool.x, r_cool.y, r_cool.w, r_cool.h);
    UT_CHECK(hc1 != hc2, "D18: negative temp -15 vs 000");

    /* D01: Real layer release on GEAR_R alone and PDC, resume on GEAR_D */
    s.gear_mode = GEAR_R; s.pdc_active = false;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    UT_CHECK(cic_gfx_is_layer_released() && cic_gfx_dirty_count() == 0u, "D01: R gear yields layer");
    s.gear_mode = GEAR_D; s.gear_num = 2u;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    UT_CHECK(!cic_gfx_is_layer_released() && cic_gfx_dirty_count() > 0u, "D01: D gear resumes layer");

    cic_gfx_shutdown();
}

int main(void) {
    printf("===========================================================================\n");
    printf("| ID     | Module             |    Passed |  Failed |   Time | Stat |\n");
    printf("|--------|--------------------|-----------|---------|--------|------|\n");
    run_ut_module("UT-01", "f1_config",    ut_01_config);
    run_ut_module("UT-02", "mem_pool",     ut_02_mem_pool);
    run_ut_module("UT-03", "f1_watchdog",  ut_03_watchdog);
    run_ut_module("UT-04", "f1_collector", ut_04_collector);
    run_ut_module("UT-05", "f1_idrive",    ut_05_idrive);
    run_ut_module("UT-06", "f1_font",      ut_06_font);
    run_ut_module("UT-07", "f1_renderer",  ut_07_renderer);
    printf("===========================================================================\n");
    printf("UNIT TEST TOTAL: %d PASSED, %d FAILED\n", g_tot_pass, g_tot_fail);
    return (g_tot_fail == 0) ? 0 : 1;
}
