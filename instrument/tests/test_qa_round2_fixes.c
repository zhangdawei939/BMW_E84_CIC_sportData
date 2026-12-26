#define _POSIX_C_SOURCE 200809L
#include "f1_config.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "f1_watchdog.h"
#include "mem_pool.h"
#include "hal_cic.h"
#include <assert.h>
#include <dirent.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

extern void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms);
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

static int count_open_fds(void) {
    DIR *dir = opendir("/proc/self/fd");
    int count = 0;
    struct dirent *ent;
    if (!dir) return -1;
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] != '.') count++;
    }
    closedir(dir);
    return count;
}

typedef struct {
    f1_config_t      *cfg;
    f1_collector_t   *col;
    telemetry_pool_t *pool;
    volatile int      started;
    volatile int      stop;
} r2_stall_ctx_t;

static void *stall_collector_fn(void *arg) {
    r2_stall_ctx_t *c = (r2_stall_ctx_t *)arg;
    __atomic_store_n(&c->started, 1, __ATOMIC_RELEASE);
    while (!__atomic_load_n(&c->stop, __ATOMIC_ACQUIRE)) {
        f1_collector_step(c->col, c->cfg, c->pool, cic_sys_now_ms());
    }
    return NULL;
}

static void test_r2_01_pdc_latency_during_uds_stall(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;
    r2_stall_ctx_t ctx;
    pthread_t tid;
    uint64_t t0, t1, elapsed;
    struct timespec ts = { 0, 20000000L }; /* 20ms to enter 300ms UDS stall */

    f1_config_defaults(&cfg);
    cfg.bus_mode = BUS_MODE_HYBRID_UDS;
    emu_sys_set_virtual_clock(false, 0u);
    cic_bus_init();
    emu_bus_config_uds(30, true, 300u); /* 300ms synchronous UDS stall! */
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);

    ctx.cfg = &cfg; ctx.col = &col; ctx.pool = &pool; ctx.started = 0; ctx.stop = 0;
    assert(pthread_create(&tid, NULL, stall_collector_fn, &ctx) == 0);
    while (!__atomic_load_n(&ctx.started, __ATOMIC_ACQUIRE)) {}
    nanosleep(&ts, NULL);

    /* Inject PDC=1 mid-stall and verify UI snapshot observes it in < 15 ms (vs 284 ms in R2!) */
    t0 = cic_sys_now_ms();
    emu_bus_inject_pdc(true, t0);
    mem_pool_read_snapshot(&pool, &snap);
    t1 = cic_sys_now_ms();
    elapsed = t1 - t0;
    assert(snap.pdc_active == true);
    assert(elapsed < 15u);

    __atomic_store_n(&ctx.stop, 1, __ATOMIC_RELEASE);
    pthread_join(tid, NULL);
    cic_bus_shutdown();
    printf("[PASS] R2-01: PDC=1 observed in %llu ms during 300ms UDS stall (OOB atomic bypass)\n",
           (unsigned long long)elapsed);
}

static void test_r2_02_pdc_queue_overflow_survival(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;
    uint8_t d[8] = {0};
    int i;
    uint64_t t = 5000u;

    f1_config_defaults(&cfg);
    cic_bus_init();
    f1_collector_init(&col, &pool);

    /* Saturate normal 512-slot queue completely */
    for (i = 0; i < 600; i++) {
        (void)emu_bus_push(KCAN_ID_SPEED, 8, d, t);
    }
    assert(cic_bus_get_drop_count() > 0u);

    /* Now push PDC=1 safety frame; priority queue MUST preserve it */
    emu_bus_inject_pdc(true, t + 1u);
    f1_collector_step(&col, &cfg, &pool, t + 2u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.pdc_active == true);

    cic_bus_shutdown();
    printf("[PASS] R2-02: PDC=1 delivered despite 512-slot normal queue saturation (drops=%llu)\n",
           (unsigned long long)cic_bus_get_drop_count());
}

static void test_r2_03_out_of_order_pdc_and_reverse_latch(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    f1_renderer_t ren;
    f1_idrive_t ui;
    telemetry_snapshot_t snap;
    uint64_t t = 10000u;

    f1_config_defaults(&cfg);
    cic_bus_init();
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);
    f1_collector_init(&col, &pool);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);

    /* Newer PDC=1 then older PDC=0 MUST keep PDC=1 */
    emu_bus_inject_pdc(true, t + 500u);
    emu_bus_inject_pdc(false, t + 100u);
    f1_collector_step(&col, &cfg, &pool, t + 500u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.pdc_active == true);

    /* Explicit newer PDC=0 clears PDC */
    emu_bus_inject_pdc(false, t + 600u);
    f1_collector_step(&col, &cfg, &pool, t + 600u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.pdc_active == false);

    /* Reverse gear silence (>3s timeout): gear_valid becomes false, reverse_latched stays TRUE */
    emu_bus_inject_gear(0x02u, 0u, t + 700u);
    f1_collector_step(&col, &cfg, &pool, t + 700u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.gear_valid && snap.gear_mode == GEAR_R && snap.reverse_latched);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    assert(cic_gfx_is_layer_released());

    f1_collector_step(&col, &cfg, &pool, t + 5000u); /* 4.3s silence */
    mem_pool_read_snapshot(&pool, &snap);
    assert(!snap.gear_valid && snap.reverse_latched);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    assert(cic_gfx_is_layer_released());

    /* Explicit non-R gear (D3) clears reverse_latched and resumes UI */
    emu_bus_inject_gear(0x04u, 3u, t + 5100u);
    f1_collector_step(&col, &cfg, &pool, t + 5100u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.gear_valid && snap.gear_mode == GEAR_D && !snap.reverse_latched);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    assert(!cic_gfx_is_layer_released());

    cic_gfx_shutdown();
    cic_bus_shutdown();
    printf("[PASS] R2-03: Out-of-order PDC=0 rejected & reverse_latched survives >3s silence\n");
}

static void test_r2_04_watchdog_preserves_lock_on_disabled_write_fail(void) {
    f1_watchdog_t wd;
    char dir[] = "/tmp/e84_wd_r204_XXXXXX";
    char lock_p[160], dis_p[160];
    assert(mkdtemp(dir) != NULL);
    snprintf(lock_p, sizeof(lock_p), "%s/boot_try.lock", dir);
    snprintf(dis_p,  sizeof(dis_p),  "%s/disabled_dir/flag", dir); /* parent missing -> write fails */

    assert(cic_sys_write_text(lock_p, "2\n"));
    assert(f1_wd_begin(&wd, lock_p, dis_p, 65000u, 130u, 1000u) == WD_TRIPPED);
    /* Critical R2-04 invariant: boot_try.lock MUST STILL EXIST! */
    assert(cic_sys_file_exists(lock_p));
    /* Next boot MUST stay WD_TRIPPED (never re-enter WD_ARMING!) */
    assert(f1_wd_begin(&wd, lock_p, dis_p, 65000u, 130u, 2000u) == WD_TRIPPED);

    (void)unlink(lock_p);
    (void)rmdir(dir);
    printf("[PASS] R2-04: Watchdog preserves boot_try.lock when disabled.flag write fails\n");
}

static void test_r2_09_10_11_13_config_uds_wheel_future(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;
    char dir[] = "/tmp/e84_cfg_r2_XXXXXX";
    char conf_p[160];
    char long_line[340];
    uint8_t bad_2c[2] = { 0x2Cu, 0x01u };
    uint64_t t = 1000u;

    assert(mkdtemp(dir) != NULL);
    snprintf(conf_p, sizeof(conf_p), "%s/long.conf", dir);
    memset(long_line, 'x', 280);
    memcpy(long_line, "bus_mode = hybrid_uds", 21);
    long_line[280] = '\n';
    long_line[281] = '\0';
    assert(cic_sys_write_text(conf_p, long_line));
    f1_config_load(&cfg, conf_p);
    assert(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN);
    (void)unlink(conf_p);
    (void)rmdir(dir);

    /* Invalid atomic_bus_mode=99 MUST fail-closed to PASSIVE_KCAN */
    cic_bus_init();
    emu_bus_config_uds(30, true, 0u);
    f1_collector_init(&col, &pool);
    __atomic_store_n(&col.atomic_bus_mode, 99u, __ATOMIC_RELEASE);
    f1_collector_step(&col, &cfg, &pool, t);
    assert(col.uds_ok_count == 0u);

    /* R2-10: 2-byte 0x2C MUST be rejected by allowlist */
    assert(!cic_bus_uds_allowlist_ok(bad_2c, 2));

    /* R2-11: Wheel lon G fallback MUST expire after >2.5s even while DSC sentinel heartbeats arrive */
    emu_bus_inject_wheels(0u, t);
    emu_bus_inject_dsc_accel(10, DSC_ACCEL_SENTINEL_RAW, t);
    f1_collector_step(&col, &cfg, &pool, t);
    emu_bus_inject_wheels(100u, t + 200u);
    emu_bus_inject_dsc_accel(10, DSC_ACCEL_SENTINEL_RAW, t + 200u);
    f1_collector_step(&col, &cfg, &pool, t + 200u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.g_valid && snap.g_lon_used_fallback);

    /* Stop wheel frames, keep DSC sentinel arriving for 3.5s -> stale lon G MUST reset to 0 */
    emu_bus_inject_dsc_accel(10, DSC_ACCEL_SENTINEL_RAW, t + 3700u);
    f1_collector_step(&col, &cfg, &pool, t + 3700u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(snap.g_lon_x100 == 0);
    /* After 3.5s with NO DSC frames at all, g_valid expires cleanly */
    f1_collector_step(&col, &cfg, &pool, t + 7500u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(!snap.g_valid && snap.g_lon_x100 == 0);

    /* R2-13: Future timestamp (ts=10000 at now=1000) MUST NOT extend validity */
    emu_bus_inject_speed(88u, 10000u);
    f1_collector_step(&col, &cfg, &pool, 1000u);
    f1_collector_step(&col, &cfg, &pool, 4000u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(!snap.speed_valid);

    cic_bus_shutdown();
    printf("[PASS] R2-09/10/11/13: >255B conf, mode=99, 0x2C, stale wheel lonG, future ts all fixed\n");
}

static void test_r2_12_24h_virtual_stress_oil_100pct(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;
    uint64_t t;
    uint64_t oil_valid_ticks = 0;
    uint64_t steady_ticks = 0;
    uint8_t d[8];
    const uint64_t total_ticks = 8640000ULL; /* Full 24h @ 10ms = 8,640,000 steps */

    f1_config_defaults(&cfg);
    cfg.bus_mode = BUS_MODE_HYBRID_UDS;
    cic_bus_init();
    emu_bus_config_uds(31, true, 0u);
    emu_bus_config_oil(102);
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);

    memset(d, 0, sizeof(d));
    d[0] = (uint8_t)(90 + 48);
    d[1] = 0xFFu; /* Passive oil missing -> forces hybrid UDS Oil fallback */

    for (t = 0; t < total_ticks; t++) {
        uint64_t now = t * 10u;
        if (t % 10u == 0u) {
            emu_bus_push(KCAN_ID_TEMPS, 8, d, now);
        }
        f1_collector_step(&col, &cfg, &pool, now);
        if (t >= 300u) { /* Steady-state after first 3s warmup */
            steady_ticks++;
            if (col.work.oil.valid) oil_valid_ticks++;
        }
    }
    assert(steady_ticks > 0 && oil_valid_ticks == steady_ticks);

    /* Switching to PASSIVE_KCAN MUST immediately invalidate UDS-sourced Oil */
    f1_collector_set_bus_mode(&col, BUS_MODE_PASSIVE_KCAN);
    f1_collector_step(&col, &cfg, &pool, total_ticks * 10u);
    mem_pool_read_snapshot(&pool, &snap);
    assert(!snap.oil.valid);

    cic_bus_shutdown();
    printf("[PASS] R2-12: 24h virtual stress (8,640,000 ticks) Oil valid = 100.00%%; PASSIVE clears Oil\n");
}

static void test_r2_14_15_idrive_coupling_and_fd_leak(void) {
    f1_config_t cfg;
    f1_idrive_t ui;
    cic_rect_t rt, rb, rs, rg;
    int fds_before, fds_after, i;

    f1_config_defaults(&cfg);
    f1_idrive_init(&ui);

    /* R2-14a: Moving THR down moves BRK by identical offset (zero overlap) */
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    ui.focused = DZONE_THR;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    f1_idrive_handle(&ui, &cfg, IDRIVE_DOWN);
    f1_idrive_handle(&ui, &cfg, IDRIVE_DOWN);
    rt = f1_idrive_effective_rect(&ui, &cfg, DZONE_THR);
    rb = f1_idrive_effective_rect(&ui, &cfg, DZONE_BRK);
    assert(ui.offsets[DZONE_THR].dy == ui.offsets[DZONE_BRK].dy);
    assert(rt.y + rt.h <= rb.y);

    /* R2-14b: BACK reset cannot collide with nudged neighbor */
    f1_idrive_init(&ui);
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    ui.focused = DZONE_GFORCE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    ui.focused = DZONE_SPEED;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    for (i = 0; i < 6; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    ui.focused = DZONE_GFORCE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    f1_idrive_handle(&ui, &cfg, IDRIVE_BACK); /* Must NOT overlap nudged SPEED */
    rs = f1_idrive_effective_rect(&ui, &cfg, DZONE_SPEED);
    rg = f1_idrive_effective_rect(&ui, &cfg, DZONE_GFORCE);
    assert(rs.x + rs.w <= rg.x);

    /* R2-15: 32x save_layout to /dev/full MUST leak 0 FDs */
    fds_before = count_open_fds();
    for (i = 0; i < 32; i++) {
        assert(!f1_idrive_save_layout(&ui, &cfg, "/dev/full"));
    }
    fds_after = count_open_fds();
    assert(fds_before == fds_after);

    printf("[PASS] R2-14/15: THR/BRK coupled, BACK collision-safe, 32x /dev/full leaked 0 FDs\n");
}

static void test_r2_20_all_16_extreme_safe_margins(void) {
    static const uint16_t lr[2] = { 0u, 140u };
    static const uint16_t tb[2] = { 0u, 72u };
    int il, ir, it, ib;
    int combos = 0;
    f1_config_t cfg;
    f1_renderer_t ren;
    f1_idrive_t ui;
    telemetry_snapshot_t s;

    memset(&s, 0, sizeof(s));
    s.rpm_valid = true; s.rpm = 6800u;
    s.speed_valid = true; s.speed_kmh = 248u;
    s.g_valid = true; s.g_lat_x100 = 88; s.g_lon_x100 = -74; s.g_total_x100 = 115; s.g_max_x100 = 128;
    s.thr_valid = true; s.thr_pct = 100u;
    s.brk_valid = true; s.brk_active = true;
    s.steer_valid = true; s.steer_deg_x10 = -3250;
    s.gear_valid = true; s.gear_mode = GEAR_S; s.gear_num = 6u;
    s.torque_valid = true; s.torque_ema_x10 = 3450;
    s.coolant.valid = true; s.coolant.value_c = 112;
    s.oil.valid = true; s.oil.value_c = 128;
    s.iat.valid = true; s.iat.value_c = 58;

    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);
    for (il = 0; il < 2; il++) {
        for (ir = 0; ir < 2; ir++) {
            for (it = 0; it < 2; it++) {
                for (ib = 0; ib < 2; ib++) {
                    cic_rect_t sb;
                    int32_t x, y;
                    int outside = 0;
                    f1_config_defaults(&cfg);
                    cfg.show_design_grid = false;
                    cfg.safe_margin_left   = lr[il];
                    cfg.safe_margin_right  = lr[ir];
                    cfg.safe_margin_top    = tb[it];
                    cfg.safe_margin_bottom = tb[ib];
                    f1_idrive_init(&ui);
                    f1_renderer_init(&ren);
                    f1_renderer_render(&ren, &cfg, &s, &ui, true);
                    sb = f1_idrive_safe_bounds(&cfg);
                    for (y = 0; y < CIC_SCREEN_H; y++) {
                        for (x = 0; x < CIC_SCREEN_W; x++) {
                            bool inside = (x >= sb.x && x < sb.x + sb.w && y >= sb.y && y < sb.y + sb.h);
                            if (!inside && (cic_gfx_get_pixel(x, y) & 0x00FFFFFFu) != 0u) {
                                outside++;
                            }
                        }
                    }
                    if (outside != 0) {
                        fprintf(stderr, "[FAIL] Margin combo L=%u R=%u T=%u B=%u had %d pixels outside Safe-Area!\n",
                                (unsigned)lr[il], (unsigned)lr[ir], (unsigned)tb[it], (unsigned)tb[ib], outside);
                        assert(outside == 0);
                    }
                    combos++;
                }
            }
        }
    }
    cic_gfx_shutdown();
    printf("[PASS] R2-20: All %d/16 extreme Safe-Area margin combos have 0 non-black pixels outside bounds\n", combos);
}

int main(void) {
    printf("=== BMW E84 CIC F1 QA Round 2 Blocker & Regression Closure Suite ===\n");
    test_r2_01_pdc_latency_during_uds_stall();
    test_r2_02_pdc_queue_overflow_survival();
    test_r2_03_out_of_order_pdc_and_reverse_latch();
    test_r2_04_watchdog_preserves_lock_on_disabled_write_fail();
    test_r2_09_10_11_13_config_uds_wheel_future();
    test_r2_12_24h_virtual_stress_oil_100pct();
    test_r2_14_15_idrive_coupling_and_fd_leak();
    test_r2_20_all_16_extreme_safe_margins();
    printf("ALL ROUND 2 QA CLOSURE CHECKS PASSED!\n");
    return 0;
}
