#include "f1_config.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "f1_watchdog.h"
#include "mem_pool.h"
#include "hal_cic.h"
#include <stdio.h>
#include <string.h>

extern void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms);
extern void emu_sys_advance_ms(uint64_t delta);
extern void emu_bus_reset(void);
extern void emu_bus_config_uds(int16_t iat_c, bool online, uint32_t latency_ms);
extern void emu_bus_inject_rpm_thr(uint16_t rpm, uint8_t thr_pct, uint64_t ts_ms);
extern void emu_bus_inject_trq_brk(int16_t torque_nm, bool brk_on, uint64_t ts_ms);
extern void emu_bus_inject_speed(uint16_t kmh, uint64_t ts_ms);
extern void emu_bus_inject_wheels(uint16_t kmh_x10, uint64_t ts_ms);
extern void emu_bus_inject_steer(int16_t deg_x10, uint64_t ts_ms);
extern void emu_bus_inject_dsc_accel(int16_t lat_x100, uint16_t lon_raw_or_sentinel, uint64_t ts_ms);
extern void emu_bus_inject_temps(int16_t coolant_c, int16_t oil_c, uint64_t ts_ms);
extern void emu_bus_inject_gear(uint8_t mode_code, uint8_t gear_num, uint64_t ts_ms);
extern void emu_bus_inject_pdc(bool active, uint64_t ts_ms);

static int g_pass = 0, g_fail = 0;
#define CHECK(c, m) do { if (c) g_pass++; else { g_fail++; fprintf(stderr, "[FAIL] %s (L%d)\n", (m), __LINE__); } } while (0)

static void test_nor_and_config(void) {
    f1_config_t cfg;
    size_t nor_sz = 0;
    CHECK(cic_sys_check_nor_quota("cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL", 24576u, &nor_sz), "NOR shim <= 24KB");
    CHECK(nor_sz > 0u && nor_sz < 4096u, "NOR shim is thin XML (<4KB)");
    CHECK(f1_config_load(&cfg, "config/dash.conf"), "Load F1 dash.conf");
    CHECK(cfg.torque_max_nm == 350u, "Default torque scale == 350 Nm");
    CHECK(cfg.iat_uds_interval_ms == 1000u, "Default IAT UDS interval == 1000ms (1Hz)");
    CHECK(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "Default bus mode == passive_kcan (fail-closed)");
}

static void test_uds_security_and_1hz_throttle(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;
    uds_req_t bad;
    const uint8_t w14[] = {0x14u, 0xFFu, 0xFFu, 0xFFu};
    const uint8_t w2e[] = {0x2Eu, 0xF1u, 0x90u, 0x00u};
    const uint8_t w31[] = {0x31u, 0x01u, 0x00u};
    const uint8_t r22[] = {0x22u, 0xF4u, 0x0Fu};

    CHECK(cic_bus_uds_allowlist_ok(r22, sizeof(r22)), "Allow read-only UDS 0x22");
    CHECK(!cic_bus_uds_allowlist_ok(w14, sizeof(w14)), "Block UDS 0x14 ClearDTC");
    CHECK(!cic_bus_uds_allowlist_ok(w2e, sizeof(w2e)), "Block UDS 0x2E WriteDID");
    CHECK(!cic_bus_uds_allowlist_ok(w31, sizeof(w31)), "Block UDS 0x31 RoutineControl");

    memset(&bad, 0, sizeof(bad));
    bad.ecu_addr = UDS_ECU_DME; bad.req_len = sizeof(w14); memcpy(bad.req, w14, sizeof(w14));
    CHECK(cic_bus_uds_query(&bad) == UDS_BLOCKED_WRITE, "HAL hard-blocks write UDS");

    f1_config_defaults(&cfg);
    emu_sys_set_virtual_clock(true, 1000u);
    cic_bus_init();
    emu_bus_config_uds(34, true, 0u);
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);
    emu_bus_inject_temps(90, 100, 1000u);

    /* Step at t=1000, 1200, 1500, 1900 -> only 1 UDS query allowed! */
    f1_collector_step(&col, &cfg, &pool, 1000u);
    f1_collector_step(&col, &cfg, &pool, 1200u);
    f1_collector_step(&col, &cfg, &pool, 1500u);
    f1_collector_step(&col, &cfg, &pool, 1900u);
    CHECK(col.uds_ok_count == 1u, "IAT UDS strictly throttled to 1 Hz within <1000ms");

    /* Step at t=2000 -> 2nd UDS query fires */
    emu_bus_config_uds(38, true, 0u);
    f1_collector_step(&col, &cfg, &pool, 2000u);
    CHECK(col.uds_ok_count == 2u, "IAT UDS fires 2nd poll at +1000ms");
    mem_pool_read_snapshot(&pool, &snap);
    CHECK(snap.iat.valid && snap.iat.value_c == 38, "Double-buffer snapshot exposes IAT=38C");
    printf("  [INFO] swap_count=%llu\n", (unsigned long long)mem_pool_get_swap_count(&pool));
    CHECK(mem_pool_get_swap_count(&pool) >= 5u && mem_pool_get_swap_count(&pool) <= 10u, "Lock-free pool swap count (includes pre-UDS safety publish, R2-01)");
}

static void test_gforce_65535_fallback_and_gears(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t snap;

    f1_config_defaults(&cfg);
    cfg.bus_mode = BUS_MODE_PASSIVE_KCAN;
    emu_sys_set_virtual_clock(true, 1000u);
    cic_bus_init();
    f1_collector_init(&col, &pool);

    /* Inject DSC longitudinal sentinel 65535 + accelerating wheel speeds */
    emu_bus_inject_dsc_accel(25, DSC_ACCEL_SENTINEL_RAW, 1000u);
    emu_bus_inject_wheels(500u, 1000u); /* 50.0 km/h */
    f1_collector_step(&col, &cfg, &pool, 1000u);

    emu_bus_inject_wheels(572u, 1200u); /* +7.2 km/h in 0.2s -> +10 m/s^2 -> ~1.02G */
    emu_bus_inject_trq_brk(240, true, 1200u); /* BRK lamp ON */
    emu_bus_inject_gear(0x05u, 4u, 1200u);    /* S4 (never DS4) */
    f1_collector_step(&col, &cfg, &pool, 1200u);

    mem_pool_read_snapshot(&pool, &snap);
    CHECK(snap.g_lon_used_fallback, "DSC 65535 sentinel triggers 0x0CE wheel-speed G fallback");
    CHECK(snap.g_lon_x100 > 0, "Wheel-speed differentiation computes positive longitudinal G");
    CHECK(snap.g_max_x100 >= snap.g_total_x100 && snap.g_max_x100 > 0, "G-Force MAX recorded");
    CHECK(snap.brk_valid && snap.brk_active, "BRK solid status lamp ON decoded from 0x0A8");
    CHECK(snap.gear_valid && snap.gear_mode == GEAR_S && snap.gear_num == 4u, "Sport gear decoded as S4");
    CHECK(!snap.iat.valid, "Passive K-CAN leaves IAT invalid (--- degradation)");

    /* Reset G-Force MAX */
    f1_collector_request_gmax_reset(&col);
    emu_bus_inject_dsc_accel(0, 0, 1300u);
    f1_collector_step(&col, &cfg, &pool, 1300u);
    mem_pool_read_snapshot(&pool, &snap);
    CHECK(snap.g_max_x100 == 0u, "iDrive G-Force MAX reset clears peak");
}

static void test_static_layer_dirty_rect_and_idrive(void) {
    f1_config_t cfg;
    telemetry_snapshot_t snap;
    f1_renderer_t ren;
    f1_idrive_t ui;
    int i;

    f1_config_defaults(&cfg);
    memset(&snap, 0, sizeof(snap));
    snap.rpm = 3200; snap.rpm_valid = true;
    snap.speed_kmh = 80; snap.speed_valid = true;
    snap.thr_pct = 40; snap.thr_valid = true;
    snap.brk_active = false; snap.brk_valid = true;
    snap.steer_deg_x10 = -120; snap.steer_valid = true;
    snap.torque_ema_x10 = 1800; snap.torque_valid = true;
    snap.gear_mode = GEAR_D; snap.gear_num = 3; snap.gear_valid = true;
    snap.coolant.value_c = 92; snap.coolant.valid = true;
    snap.oil.value_c = 104; snap.oil.valid = true;
    snap.iat.value_c = 32; snap.iat.valid = true;

    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);

    /* Frame 1: Static layer drawn once + all dynamic zones */
    f1_renderer_render(&ren, &cfg, &snap, &ui, true);
    CHECK(ren.static_draw_count == 1u, "Static layer drawn once at boot");

    /* Frame 2: No change -> 0 dirty zones, static layer NOT redrawn */
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    CHECK(cic_gfx_dirty_count() == 0u, "Unchanged frame redraws 0 dirty zones");
    CHECK(ren.static_draw_count == 1u, "Static layer remains 0 fps");

    /* Frame 3: Only SPEED changes -> exactly 1 dirty zone, static layer untouched */
    snap.speed_kmh = 84;
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    CHECK(cic_gfx_dirty_count() == 1u, "Single-metric update touches only 1 dirty rect");
    CHECK(ren.static_draw_count == 1u, "Static layer still untouched");

    /* iDrive: Long push resets G-Max, OPTION toggles grid, 4-way clamp + 350->500 Nm */
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_LONG_PUSH) && ui.gmax_reset_triggered, "Long PUSH triggers G-Max reset");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_OPTION) && cfg.show_design_grid, "OPTION toggles debug grid");
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* SELECT */
    ui.focused = DZONE_SPEED;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* ADJUST */
    for (i = 0; i < 10; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_LEFT);
    CHECK(f1_idrive_effective_rect(&ui, &cfg, DZONE_SPEED).x >= CIC_SAFE_X, "Safe-Area clamp prevents left escape");
    f1_idrive_handle(&ui, &cfg, IDRIVE_BACK);
    CHECK(ui.offsets[DZONE_SPEED].dx == 0 && ui.offsets[DZONE_SPEED].dy == 0, "BACK resets block nudge");

    ui.focused = DZONE_TORQUE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    f1_idrive_handle(&ui, &cfg, IDRIVE_CW);
    CHECK(cfg.torque_max_nm == 500u, "iDrive rotate switches Torque 350 -> 500 Nm");

    cic_gfx_shutdown();
}

static void test_watchdog(void) {
    f1_watchdog_t wd;
    const char *lk = "build/test_wd.lock";
    const char *df = "build/test_wd.disabled";
    uint8_t a[32], b[32];
    int i;
    (void)cic_sys_remove(lk); (void)cic_sys_remove(df);

    CHECK(f1_wd_begin(&wd, lk, df, 65000u, 130u, 1000u) == WD_ARMING, "WD arming");
    for (i = 1; i <= 130; i++) f1_wd_tick(&wd, 1000u + (uint64_t)i * 500u);
    CHECK(wd.state == WD_SAFE && !cic_sys_file_exists(lk), "WD clears lock after 65s/130 ticks");

    CHECK(f1_wd_begin(&wd, lk, df, 65000u, 130u, 2000u) == WD_ARMING, "Crash boot 1");
    CHECK(f1_wd_begin(&wd, lk, df, 65000u, 130u, 3000u) == WD_TRIPPED && cic_sys_file_exists(df), "Crash boot 2 trips fuse");

    memset(a, 0xA5, 32); memset(b, 0xA5, 32);
    CHECK(f1_wd_verify_fingerprint(a, b), "32B fingerprint match");
    b[31] ^= 1u;
    CHECK(!f1_wd_verify_fingerprint(a, b), "32B fingerprint mismatch rejected");
    (void)cic_sys_remove(lk); (void)cic_sys_remove(df);
}

int main(void) {
    test_nor_and_config();
    test_uds_security_and_1hz_throttle();
    test_gforce_65535_fallback_and_gears();
    test_static_layer_dirty_rect_and_idrive();
    test_watchdog();
    printf("=== E84 CIC F1 v2 TEST SUITE: %d PASSED, %d FAILED ===\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
