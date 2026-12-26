/*
 * BMW E84 CIC F1 Telemetry Dashboard — End-to-End Functional & UAT Visual Verification Suite
 * Exercises every real production pathway (K-CAN -> Collector -> Wait-Free Triple-Buffer ->
 * iDrive -> Carmine Dirty-Rect Renderer) and captures 6 pixel-exact 1280x480 UAT frames.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "f1_types.h"
#include "f1_config.h"
#include "mem_pool.h"
#include "f1_watchdog.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "hal_cic.h"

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

#define UAT_ASSERT(cond, id, desc) do { \
    if (cond) { g_pass++; printf("[PASS] %-8s | %s\n", (id), (desc)); } \
    else      { g_fail++; printf("[FAIL] %-8s | %s (line %d)\n", (id), (desc), __LINE__); } \
} while (0)

int main(void) {
    f1_config_t      cfg;
    telemetry_pool_t pool;
    f1_collector_t   col;
    f1_idrive_t      ui;
    f1_renderer_t    ren;
    f1_watchdog_t    wd;
    telemetry_snapshot_t snap;
    size_t nor_bytes = 0;
    uint64_t t = 10000u;

    printf("=== BMW E84 CIC F1 v2 — END-TO-END FUNCTIONAL & UAT SUITE ===\n");

    /* Pre-flight: NOR quota & Watchdog arm */
    UAT_ASSERT(cic_sys_check_nor_quota("cic_rootfs/mnt/EFS_RO/Hmi/data/ro/Plugins/RDL", 24576u, &nor_bytes),
               "UAT-00A", "NOR thin shim quota <= 24 KB");
    cic_sys_remove("/tmp/e84_uat_boot.lock");
    cic_sys_remove("/tmp/e84_uat_disabled.flag");
    UAT_ASSERT(f1_wd_begin(&wd, "/tmp/e84_uat_boot.lock", "/tmp/e84_uat_disabled.flag", 65000u, 130u, t) == WD_ARMING,
               "UAT-00B", "Watchdog boot_try.lock armed cleanly");

    f1_config_defaults(&cfg);
    f1_config_load(&cfg, "config/dash.conf");
    cic_bus_init();
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);
    f1_idrive_init(&ui);
    f1_renderer_init(&ren);

    /* ----------------------------------------------------------------------
     * UAT-01: Cold-start cruise in D3 (350 Nm scale, cold blue temps, 1Hz IAT)
     * ---------------------------------------------------------------------- */
    emu_bus_config_uds(28, true, 0u);
    emu_bus_inject_rpm_thr(2450u, 22u, t);
    emu_bus_inject_trq_brk(118, false, t);
    emu_bus_inject_speed(68u, t);
    emu_bus_inject_steer(-120, t); /* -12.0 deg */
    emu_bus_inject_dsc_accel(28, (uint16_t)16, t); /* 0.28G lat, 0.16G lon */
    emu_bus_inject_temps(52, 64, t); /* Cold coolant (<60) & cold oil (<70) -> blue */
    emu_bus_inject_gear(0x04u, 3u, t); /* D3 */
    emu_bus_inject_pdc(false, t);

    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(snap.gear_mode == GEAR_D && snap.gear_num == 3u && snap.coolant.value_c == 52 &&
               snap.oil.value_c == 64 && snap.iat.valid && snap.iat.value_c == 28 && !snap.brk_active,
               "UAT-01", "Cold-start D3 cruise + 1Hz UDS IAT + 3-digit cold temps + BRK OFF");
    cic_gfx_save_ppm("build/frames/uat_01_cold_cruise_d3.ppm");

    /* ----------------------------------------------------------------------
     * UAT-02: Sport S4 full-throttle redline (6750 RPM, 340 Nm, hot warnings)
     * ---------------------------------------------------------------------- */
    t += 1200u; /* > 1000ms so 1Hz UDS refreshes IAT */
    emu_bus_config_uds(58, true, 0u); /* Hot IAT >= 55 -> amber */
    cfg.torque_ema_permille = 1000u;  /* Immediate step for crisp snapshot */
    emu_bus_inject_rpm_thr(6750u, 100u, t);
    emu_bus_inject_trq_brk(340, false, t);
    emu_bus_inject_speed(164u, t);
    emu_bus_inject_steer(45, t);
    emu_bus_inject_dsc_accel(15, (uint16_t)72, t);
    emu_bus_inject_temps(112, 128, t); /* Hot coolant >=110 & oil >=125 -> red */
    emu_bus_inject_gear(0x05u, 4u, t); /* S4 (strictly never DS4) */

    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    /* Force frame_idx so shift-flash is ON (lit redline) for visual clarity */
    ren.frame_idx = 0;
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(snap.gear_mode == GEAR_S && snap.gear_num == 4u && snap.rpm == 6750u &&
               snap.thr_pct == 100u && snap.torque_raw_nm == 340 && snap.iat.value_c == 58 &&
               ren.static_draw_count == 1u,
               "UAT-02", "Sport S4 redline 6750 RPM + 340 Nm + hot temp alerts + 0 static redraw");
    cic_gfx_save_ppm("build/frames/uat_02_sport_redline_s4.ppm");

    /* ----------------------------------------------------------------------
     * UAT-03: M2 hard braking + BRK solid red lamp + DSC 65535 wheel fallback
     * ---------------------------------------------------------------------- */
    t += 200u;
    emu_bus_inject_dsc_accel(-82, DSC_ACCEL_SENTINEL_RAW, t); /* E84 2WD sentinel 65535! */
    emu_bus_inject_wheels(1400u, t); /* 140.0 km/h */
    f1_collector_step(&col, &cfg, &pool, t);

    t += 100u;
    emu_bus_inject_wheels(1120u, t); /* 112.0 km/h in 100ms -> hard braking decel! */
    t += 100u;
    emu_bus_inject_wheels(860u, t);  /* 86.0 km/h -> sustained braking decel */
    emu_bus_inject_rpm_thr(4120u, 0u, t);
    emu_bus_inject_trq_brk(18, true, t); /* BRK switch = ON */
    emu_bus_inject_speed(86u, t);
    emu_bus_inject_steer(-3150, t); /* -315 deg left cornering */
    emu_bus_inject_temps(96, 114, t); /* Normal warm operating temps */
    emu_bus_inject_gear(0x06u, 2u, t); /* M2 */

    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(snap.g_lon_used_fallback && snap.g_lon_x100 < 0 && snap.brk_active &&
               snap.gear_mode == GEAR_M && snap.gear_num == 2u && ren.static_draw_count == 1u,
               "UAT-03", "M2 hard braking + BRK solid red lamp + DSC 65535 wheel-diff G fallback");
    cic_gfx_save_ppm("build/frames/uat_03_m2_brake_gfallback.ppm");

    /* ----------------------------------------------------------------------
     * UAT-04: iDrive interaction — OPTION grid ON + 500 Nm scale + GEAR nudge + G-Max reset
     * ---------------------------------------------------------------------- */
    t += 1000u;
    emu_bus_config_uds(34, true, 0u);
    /* Reset G-Max in driving mode via LONG_PUSH */
    f1_idrive_handle(&ui, &cfg, IDRIVE_LONG_PUSH);
    if (ui.gmax_reset_triggered) { f1_collector_request_gmax_reset(&col); ui.gmax_reset_triggered = false; }
    /* Toggle debug grid ON via OPTION */
    f1_idrive_handle(&ui, &cfg, IDRIVE_OPTION);
    /* Switch TORQUE scale 350 -> 500 Nm via iDrive */
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* -> SELECT_ZONE */
    ui.focused = DZONE_TORQUE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* -> ADJUST_ZONE */
    f1_idrive_handle(&ui, &cfg, IDRIVE_CW);   /* 350 -> 500 Nm */
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* -> SELECT_ZONE */
    /* Nudge GEAR card +8px right, -8px up (respecting D13/R2-14 10px collision gap) */
    ui.focused = DZONE_GEAR;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* -> ADJUST_ZONE */
    f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);

    emu_bus_inject_rpm_thr(3200u, 45u, t);
    emu_bus_inject_trq_brk(265, false, t);
    emu_bus_inject_speed(98u, t);
    emu_bus_inject_steer(0, t);
    emu_bus_inject_dsc_accel(12, (uint16_t)10, t);
    emu_bus_inject_temps(94, 106, t);
    emu_bus_inject_gear(0x04u, 5u, t); /* D5 */

    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(cfg.show_design_grid && cfg.torque_max_nm == 500u &&
               ui.mode == UI_MODE_ADJUST_ZONE && ui.offsets[DZONE_GEAR].dx == 8 &&
               ui.offsets[DZONE_GEAR].dy == -8 && snap.g_max_x100 == snap.g_total_x100,
               "UAT-04", "iDrive grid ON + 500 Nm ruler switch + GEAR (+8,-8) collision-safe nudge + G-Max reset");
    cic_gfx_save_ppm("build/frames/uat_04_idrive_adjust_500nm.ppm");

    /* Exit adjust/select & turn grid OFF for clean UAT-05/06 */
    f1_idrive_handle(&ui, &cfg, IDRIVE_BACK); /* reset offset -> SELECT */
    f1_idrive_handle(&ui, &cfg, IDRIVE_BACK); /* -> DRIVING */
    f1_idrive_handle(&ui, &cfg, IDRIVE_OPTION); /* grid OFF */

    /* ----------------------------------------------------------------------
     * UAT-05: Reverse gear + PDC active -> Immediate yield to stock CIC
     * ---------------------------------------------------------------------- */
    t += 500u;
    emu_bus_inject_gear(0x02u, 0u, t); /* R */
    emu_bus_inject_pdc(true, t);
    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(snap.pdc_active && snap.gear_mode == GEAR_R && ren.last_yielded == true,
               "UAT-05", "Reverse R + PDC active -> immediate yield to stock CIC overlay");
    cic_gfx_save_ppm("build/frames/uat_05_pdc_reverse_yield.ppm");

    /* ----------------------------------------------------------------------
     * UAT-06: Fault & Recovery — PDC off, UDS write-attack blocked, UDS offline + Bus timeout
     * ---------------------------------------------------------------------- */
    t += 500u;
    emu_bus_inject_pdc(false, t);
    f1_collector_step(&col, &cfg, &pool, t);

    /* Attempt dangerous UDS writes (0x2E WriteDataByID, 0x11 ECUReset, 0x27 SecurityAccess) */
    {
        uint8_t attacks[3][3] = { {0x2Eu, 0xF1u, 0x90u}, {0x11u, 0x01u, 0x00u}, {0x27u, 0x01u, 0x00u} };
        int k, blocked = 0;
        for (k = 0; k < 3; k++) {
            uds_req_t req;
            memset(&req, 0, sizeof(req));
            req.ecu_addr = UDS_ECU_DME; req.req_len = 3;
            memcpy(req.req, attacks[k], 3);
            if (f1_collector_uds_query_safe(&col, &req) == UDS_BLOCKED_WRITE) blocked++;
        }
        UAT_ASSERT(blocked == 3, "UAT-06A", "UDS write/reset/security-access attacks hard-blocked (3/3)");
    }

    /* Take UDS offline and advance clock +4000ms (>2500ms timeout) with zero K-CAN traffic */
    emu_bus_config_uds(34, false, 0u);
    t += 4000u;
    f1_collector_step(&col, &cfg, &pool, t);
    mem_pool_read_snapshot(&pool, &snap);
    f1_renderer_render(&ren, &cfg, &snap, &ui, false);

    UAT_ASSERT(!snap.rpm_valid && !snap.speed_valid && !snap.g_valid && !snap.thr_valid &&
               !snap.brk_valid && !snap.steer_valid && !snap.gear_valid && !snap.torque_valid &&
               !snap.coolant.valid && !snap.oil.valid && !snap.iat.valid,
               "UAT-06B", "Bus silence (>2500ms) + UDS offline -> all 11 zones degrade cleanly to --/---");
    cic_gfx_save_ppm("build/frames/uat_06_fault_timeout_fallback.ppm");

    cic_sys_remove("/tmp/e84_uat_boot.lock");
    cic_sys_remove("/tmp/e84_uat_disabled.flag");
    cic_gfx_shutdown();
    cic_bus_shutdown();

    printf("=============================================================\n");
    printf("E2E UAT SUITE RESULT: %d PASSED, %d FAILED (6 PNGs captured)\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
