#define _POSIX_C_SOURCE 200809L
#include "f1_config.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "f1_watchdog.h"
#include "mem_pool.h"
#include "hal_cic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms);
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

#define SMOKE_ASSERT(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "[SMOKE FAIL] %s (line %d)\n", (msg), __LINE__); \
        return 1; \
    } \
} while (0)

int main(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    f1_renderer_t ren;
    f1_idrive_t ui;
    f1_watchdog_t wd;
    telemetry_snapshot_t snap;
    size_t nor_bytes = 0;
    char wd_dir[] = "/tmp/e84_smoke_wd_XXXXXX";
    char lock_p[160], dis_p[160];
    uint64_t t;
    int non_black_px = 0;
    int32_t x, y;

    printf("=== [SMOKE] BMW E84 CIC F1 Fast Sanity Pipeline ===\n");

    /* SMOKE-02: NOR Quota & Watchdog Boot/Disarm Sanity */
    SMOKE_ASSERT(cic_sys_check_nor_quota("cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL", 24576u, &nor_bytes),
                 "NOR shim quota <= 24 KB");
    SMOKE_ASSERT(mkdtemp(wd_dir) != NULL, "create temp watchdog dir");
    snprintf(lock_p, sizeof(lock_p), "%s/boot_try.lock", wd_dir);
    snprintf(dis_p,  sizeof(dis_p),  "%s/disabled.flag", wd_dir);

    f1_config_load(&cfg, "config/dash.conf");
    SMOKE_ASSERT(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "fail-closed default PASSIVE_KCAN");
    SMOKE_ASSERT(f1_wd_begin(&wd, lock_p, dis_p, cfg.watchdog_arm_ms, cfg.watchdog_max_ticks, 1000u) == WD_ARMING,
                 "Watchdog arms on clean boot");
    for (t = 1; t <= 130; t++) {
        (void)f1_wd_tick(&wd, 1000u + t * 500u);
    }
    SMOKE_ASSERT(wd.state == WD_SAFE && !cic_sys_file_exists(lock_p), "Watchdog disarms cleanly after 65s/130 ticks");
    (void)rmdir(wd_dir);
    printf("[SMOKE PASS] Gate 2: NOR quota (%zu B) & Watchdog arm->safe lifecycle\n", nor_bytes);

    /* SMOKE-03: End-to-End K-CAN -> Wait-Free Pool -> Renderer */
    SMOKE_ASSERT(cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H), "Carmine GFX init 1280x480");
    SMOKE_ASSERT(cic_bus_init(), "V850 Bus init");
    emu_bus_config_uds(31, true, 0u);
    f1_collector_init(&col, &pool);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);

    for (t = 1000u; t <= 1300u; t += 50u) {
        emu_bus_inject_rpm_thr(4200u, 72u, t);
        emu_bus_inject_trq_brk(245, false, t);
        emu_bus_inject_speed(98u, t);
        emu_bus_inject_wheels((uint16_t)(900u + (t - 1000u) / 2u), t);
        emu_bus_inject_steer(150, t);
        emu_bus_inject_dsc_accel(45, DSC_ACCEL_SENTINEL_RAW, t);
        emu_bus_inject_temps(91, 103, t);
        emu_bus_inject_gear(0x05u, 3u, t);
        f1_collector_step(&col, &cfg, &pool, t);
    }
    mem_pool_read_snapshot(&pool, &snap);
    SMOKE_ASSERT(snap.rpm_valid && snap.rpm == 4200u, "RPM decoded through pool");
    SMOKE_ASSERT(snap.speed_valid && snap.speed_kmh == 98u, "Speed decoded through pool");
    SMOKE_ASSERT(snap.gear_valid && snap.gear_mode == GEAR_S && snap.gear_num == 3u, "Gear S3 decoded");
    SMOKE_ASSERT(snap.g_lon_used_fallback && snap.g_lon_x100 > 0, "DSC 65535 fallback lon G active");
    SMOKE_ASSERT(col.uds_ok_count == 0u, "PASSIVE_KCAN sends 0 UDS polls");

    f1_renderer_render(&ren, &cfg, &snap, &ui, true);
    for (y = 0; y < CIC_SCREEN_H; y += 8) {
        for (x = 0; x < CIC_SCREEN_W; x += 8) {
            if ((cic_gfx_get_pixel(x, y) & 0x00FFFFFFu) != 0u) non_black_px++;
        }
    }
    SMOKE_ASSERT(non_black_px > 500, "Renderer drew active telemetry frame");
    printf("[SMOKE PASS] Gate 3: K-CAN -> Wait-Free Pool -> 1280x480 Renderer pipeline\n");

    /* SMOKE-04: Reverse/PDC Safety Layer Yield & Resume */
    snap.gear_mode = GEAR_R;
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    SMOKE_ASSERT(cic_gfx_is_layer_released() && cic_gfx_dirty_count() == 0u, "Reverse gear yields layer (0 dirty)");
    snap.gear_mode = GEAR_D; snap.gear_num = 3u;
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);
    SMOKE_ASSERT(!cic_gfx_is_layer_released() && cic_gfx_dirty_count() > 0u, "D gear resumes layer");
    printf("[SMOKE PASS] Gate 4: Display-layer yield (R/PDC) & resume\n");

    /* SMOKE-05: UDS Write Hard-Block Sanity */
    {
        uds_req_t bad;
        memset(&bad, 0, sizeof(bad));
        bad.ecu_addr = UDS_ECU_DME;
        bad.req[0] = 0x2Eu; bad.req[1] = 0xF4u; bad.req[2] = 0x0Fu; bad.req_len = 3u;
        SMOKE_ASSERT(cic_bus_uds_query(&bad) == UDS_BLOCKED_WRITE, "UDS write SID 0x2E hard-blocked");
    }
    printf("[SMOKE PASS] Gate 5: UDS read-only firewall hard-block\n");

    cic_bus_shutdown();
    cic_gfx_shutdown();
    printf("=== [SMOKE] C PIPELINE PASSED ===\n");
    return 0;
}
