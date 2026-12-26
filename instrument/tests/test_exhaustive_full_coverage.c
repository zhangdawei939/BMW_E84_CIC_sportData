/*
 * BMW E84 CIC F1 Telemetry Dashboard — Exhaustive Full-Path & Fault-Injection Suite
 * Targets 100.00% line coverage across all 7 production C99 modules (all 7 src modules).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/stat.h>

#include "f1_types.h"
#include "f1_config.h"
#include "mem_pool.h"
#include "f1_watchdog.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_font.h"
#include "f1_renderer.h"
#include "hal_cic.h"

/* Emulator helpers */
extern void emu_bus_reset(void);
extern void emu_bus_config_uds(int16_t iat_c, bool online, uint32_t latency_ms);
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
extern void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms);
extern void emu_sys_advance_ms(uint64_t delta);

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond, msg) do { \
    if (cond) { g_pass++; } \
    else { g_fail++; printf("[FAIL] %s (line %d)\n", (msg), __LINE__); } \
} while (0)

/* 1. mem_pool.c — NULL guards, ping-pong alternation, swap count */
static void suite_mem_pool(void) {
    telemetry_pool_t pool;
    telemetry_snapshot_t out, *w;

    mem_pool_init(NULL);
    mem_pool_read_snapshot(NULL, &out);
    mem_pool_read_snapshot(&pool, NULL);
    CHECK(mem_pool_get_swap_count(NULL) == 0u, "mem_pool NULL swap_count == 0");

    mem_pool_init(&pool);
    CHECK(mem_pool_get_swap_count(&pool) == 0u, "mem_pool init swap_count == 0");
    mem_pool_read_snapshot(&pool, &out);
    CHECK(out.rpm == 0u, "mem_pool read before first commit");

    w = mem_pool_begin_write(&pool);
    w->rpm = 3200u;
    mem_pool_commit_write(&pool);
    mem_pool_read_snapshot(&pool, &out);
    CHECK(out.rpm == 3200u && mem_pool_get_swap_count(&pool) == 1u, "mem_pool first swap");

    w = mem_pool_begin_write(&pool);
    w->rpm = 6800u;
    mem_pool_commit_write(&pool);
    mem_pool_read_snapshot(&pool, &out);
    CHECK(out.rpm == 6800u && mem_pool_get_swap_count(&pool) == 2u, "mem_pool second ping-pong swap");
}

/* 2. f1_config.c — defaults, NULL/missing, comments, trimming, in-range & out-of-range */
static void suite_config(void) {
    f1_config_t cfg;
    const char *p_good = "/tmp/e84_test_good.conf";
    const char *p_bad  = "/tmp/e84_test_bad.conf";

    f1_config_defaults(NULL);
    CHECK(!f1_config_load(NULL, p_good), "config NULL cfg");
    CHECK(!f1_config_load(&cfg, NULL), "config NULL path");
    CHECK(!f1_config_load(&cfg, "/tmp/nonexistent_e84_99999.conf"), "config missing file returns false with defaults");
    CHECK(cfg.torque_max_nm == 350u && cfg.iat_uds_interval_ms == 1000u, "config defaults preserved on missing file");

    cic_sys_write_text(p_good,
        "\n"
        "   \t  \n"
        "# hash comment\n"
        "; semicolon comment\n"
        "line_without_equals\n"
        "  bus_mode = passive_kcan   \n"
        "iat_uds_interval_ms = 2000\n"
        "torque_max_nm = 500\n"
        "torque_ema_permille = 500\n"
        "rpm_shift_flash = 6200\n"
        "rpm_redline = 7200\n"
        "sensor_timeout_ms = 3000\n"
        "show_design_grid = 1\n"
        "watchdog_arm_ms = 70000\n"
        "watchdog_max_ticks = 150\n"
        "safe_margin_left = 72\n"
        "safe_margin_right = 72\n"
        "safe_margin_top = 48\n"
        "safe_margin_bottom = 36\n"
        "unknown_key = 42\n"
    );
    CHECK(f1_config_load(&cfg, p_good), "config load valid file");
    CHECK(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN, "config passive_kcan");
    CHECK(cfg.iat_uds_interval_ms == 2000u, "config iat_uds_interval_ms");
    CHECK(cfg.torque_max_nm == 500u, "config torque_max_nm 500");
    CHECK(cfg.torque_ema_permille == 500u, "config torque_ema_permille");
    CHECK(cfg.rpm_shift_flash == 6200u, "config rpm_shift_flash");
    CHECK(cfg.rpm_redline == 7200u, "config rpm_redline");
    CHECK(cfg.sensor_timeout_ms == 3000u, "config sensor_timeout_ms");
    CHECK(cfg.show_design_grid == true, "config show_design_grid 1");
    CHECK(cfg.watchdog_arm_ms == 70000u, "config watchdog_arm_ms");
    CHECK(cfg.watchdog_max_ticks == 150u, "config watchdog_max_ticks");
    CHECK(cfg.safe_margin_left == 72u && cfg.safe_margin_top == 48u, "config safe margins parsed");

    /* Out-of-range values should keep defaults */
    cic_sys_write_text(p_bad,
        "bus_mode = hybrid_uds\n"
        "iat_uds_interval_ms = 100\n"
        "torque_max_nm = 300\n"
        "torque_ema_permille = 10\n"
        "rpm_shift_flash = 1000\n"
        "rpm_redline = 9999\n"
        "sensor_timeout_ms = 999999\n"
        "show_design_grid = 0\n"
        "watchdog_arm_ms = 100\n"
        "watchdog_max_ticks = 2\n"
        "safe_margin_left = 999\n"
        "safe_margin_right = -5\n"
        "safe_margin_top = 999\n"
        "safe_margin_bottom = -1\n"
    );
    CHECK(f1_config_load(&cfg, p_bad), "config load out-of-range file");
    CHECK(cfg.bus_mode == BUS_MODE_HYBRID_UDS, "config hybrid_uds");
    CHECK(cfg.iat_uds_interval_ms == 1000u, "config iat clamp rejects <500");
    CHECK(cfg.torque_max_nm == 350u, "config torque_max_nm <450 -> 350");
    CHECK(cfg.torque_ema_permille == 250u, "config ema rejects <50");
    CHECK(cfg.rpm_shift_flash == 6500u, "config shift_flash rejects <4500");
    CHECK(cfg.rpm_redline == 7000u, "config redline rejects >8000");
    CHECK(cfg.sensor_timeout_ms == 2500u, "config timeout rejects >15000");
    CHECK(cfg.show_design_grid == false, "config show_design_grid 0");
    CHECK(cfg.watchdog_arm_ms == 65000u, "config wd_arm rejects <5000");
    CHECK(cfg.watchdog_max_ticks == 130u, "config wd_ticks rejects <10");

    cic_sys_remove(p_good);
    cic_sys_remove(p_bad);
}

/* 3. f1_watchdog.c — NULLs, normal arm->safe, crash-loop fuse trip, disabled persist, bad paths, fingerprint */
static void suite_watchdog(void) {
    f1_watchdog_t wd;
    const char *lk = "/tmp/e84_wd_test.lock";
    const char *ds = "/tmp/e84_wd_test.disabled";
    uint8_t fp_a[32], fp_b[32];
    int i;

    cic_sys_remove(lk);
    cic_sys_remove(ds);

    CHECK(f1_wd_begin(NULL, lk, ds, 65000u, 130u, 1000u) == WD_TRIPPED, "wd_begin NULL");
    CHECK(f1_wd_tick(NULL, 1000u) == WD_TRIPPED, "wd_tick NULL");

    /* NULL path -> write fails -> WD_TRIPPED */
    CHECK(f1_wd_begin(&wd, NULL, NULL, 65000u, 130u, 1000u) == WD_TRIPPED, "wd_begin NULL paths -> TRIPPED");
    CHECK(f1_wd_tick(&wd, 99999u) == WD_TRIPPED, "wd_tick when TRIPPED stays TRIPPED");

    /* Normal boot: arm -> ticks -> safe */
    CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 1000u) == WD_ARMING, "wd 1st boot ARMING");
    CHECK(cic_sys_file_exists(lk), "wd created lock");
    for (i = 0; i < 129; i++) {
        CHECK(f1_wd_tick(&wd, 1000u + (uint64_t)i * 500u) == WD_ARMING, "wd stays ARMING before 65s/130t");
    }
    /* Tick 130 with elapsed < 65000 still ARMING */
    CHECK(f1_wd_tick(&wd, 65999u) == WD_ARMING, "wd stays ARMING at 64999ms");
    /* Tick 131 with elapsed >= 65000 -> WD_SAFE */
    CHECK(f1_wd_tick(&wd, 66000u) == WD_SAFE, "wd transitions to WD_SAFE at 65000ms & >=130 ticks");
    CHECK(!cic_sys_file_exists(lk), "wd removes lock on WD_SAFE");
    CHECK(f1_wd_tick(&wd, 70000u) == WD_SAFE, "wd_tick when WD_SAFE stays WD_SAFE");

    /* Simulate crash #1: lock exists with "1", then boot #2 trips fuse! */
    cic_sys_write_text(lk, "1\n");
    CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 2000u) == WD_TRIPPED, "wd 2nd incomplete boot trips fuse");
    CHECK(cic_sys_file_exists(ds) && !cic_sys_file_exists(lk), "wd wrote disabled.flag and removed lock");

    /* Boot #3 with disabled.flag already present -> immediate WD_TRIPPED */
    CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 3000u) == WD_TRIPPED, "wd disabled.flag persists");

    /* Corrupted lock file ("bad" -> prev stays 0 -> prev++ == 1 -> ARMING) */
    cic_sys_remove(ds);
    cic_sys_write_text(lk, "corrupt\n");
    CHECK(f1_wd_begin(&wd, lk, ds, 65000u, 130u, 4000u) == WD_TRIPPED, "wd corrupt lock fails closed");

    /* Unwritable lock path -> WD_TRIPPED */
    CHECK(f1_wd_begin(&wd, "/nonexistent_dir_xyz/boot_try.lock", ds, 65000u, 130u, 5000u) == WD_TRIPPED, "wd unwritable lock trips");

    cic_sys_remove(lk);
    cic_sys_remove(ds);

    /* 32-byte fingerprint verification */
    for (i = 0; i < 32; i++) { fp_a[i] = (uint8_t)(0xA0u + i); fp_b[i] = fp_a[i]; }
    CHECK(!f1_wd_verify_fingerprint(NULL, fp_b), "fp NULL actual");
    CHECK(!f1_wd_verify_fingerprint(fp_a, NULL), "fp NULL expected");
    CHECK(f1_wd_verify_fingerprint(fp_a, fp_b), "fp exact 32-byte match");
    fp_b[0] ^= 0x01u;
    CHECK(!f1_wd_verify_fingerprint(fp_a, fp_b), "fp 1-bit flip byte 0 fails");
    fp_b[0] ^= 0x01u; fp_b[31] ^= 0x80u;
    CHECK(!f1_wd_verify_fingerprint(fp_a, fp_b), "fp 1-bit flip byte 31 fails");
}

/* 4. f1_idrive.c — all modes, all events, wrap-around, 4-edge safe-area clamp, scale & bus toggles */
static void suite_idrive(void) {
    f1_idrive_t ui;
    f1_config_t cfg;
    cic_rect_t r;
    int i;

    f1_config_defaults(&cfg);
    f1_idrive_init(NULL);
    f1_idrive_init(&ui);

    /* Invalid zone rect & NULL ui */
    r = f1_idrive_base_card_rect(&cfg, DZONE_COUNT);
    CHECK(r.w == 0 && r.h == 0, "idrive invalid zone returns empty rect");
    r = f1_idrive_effective_rect(NULL, &cfg, DZONE_GEAR);
    CHECK(r.w > 200 && r.h > 300, "idrive effective_rect NULL ui returns base");

    /* NULL / NONE events */
    CHECK(!f1_idrive_handle(NULL, &cfg, IDRIVE_PUSH), "idrive NULL ui");
    CHECK(!f1_idrive_handle(&ui, &cfg, IDRIVE_NONE), "idrive NONE event");

    /* OPTION toggles grid (with cfg and NULL cfg) */
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_OPTION) && cfg.show_design_grid == true, "idrive OPTION grid ON");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_OPTION) && cfg.show_design_grid == false, "idrive OPTION grid OFF");
    CHECK(f1_idrive_handle(&ui, NULL, IDRIVE_OPTION), "idrive OPTION NULL cfg safe");

    /* DRIVING mode: LONG_PUSH / BACK resets G-Max; CW ignored; UP/PUSH enters SELECT */
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_LONG_PUSH) && ui.gmax_reset_triggered, "idrive LONG_PUSH gmax reset");
    ui.gmax_reset_triggered = false;
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_BACK) && ui.gmax_reset_triggered, "idrive BACK gmax reset");
    CHECK(!f1_idrive_handle(&ui, &cfg, IDRIVE_CW), "idrive CW ignored in DRIVING");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH) && ui.mode == UI_MODE_SELECT_ZONE, "idrive PUSH -> SELECT_ZONE");

    /* SELECT_ZONE: forward & backward wrap across all 12 zones, LONG_PUSH ignored, BACK -> DRIVING */
    CHECK(!f1_idrive_handle(&ui, &cfg, IDRIVE_LONG_PUSH), "idrive LONG_PUSH ignored in SELECT_ZONE");
    for (i = 0; i < DZONE_COUNT; i++) CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW), "idrive CW cycle");
    CHECK(ui.focused == DZONE_GEAR, "idrive CW full wrap back to GEAR");
    for (i = 0; i < DZONE_COUNT; i++) CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CCW), "idrive CCW cycle");
    CHECK(ui.focused == DZONE_GEAR, "idrive CCW full wrap back to GEAR");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT), "idrive RIGHT next");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_LEFT), "idrive LEFT prev");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_DOWN), "idrive DOWN next");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_UP), "idrive UP prev");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_BACK) && ui.mode == UI_MODE_DRIVING, "idrive BACK -> DRIVING");

    /* ADJUST_ZONE: 4-way nudging + Safe-Area clamp on center GEAR (±24px) & edge cards */
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);   /* -> SELECT */
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* -> ADJUST on GEAR */
    CHECK(ui.mode == UI_MODE_ADJUST_ZONE, "idrive -> ADJUST_ZONE");
    CHECK(!f1_idrive_handle(&ui, &cfg, IDRIVE_LONG_PUSH), "idrive LONG_PUSH ignored in ADJUST");
    CHECK(!f1_idrive_handle(&ui, &cfg, IDRIVE_CW), "idrive CW ignored on GEAR in ADJUST");

    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_LEFT);
    CHECK(ui.offsets[DZONE_GEAR].dx < 0 && ui.offsets[DZONE_GEAR].dx >= -24, "idrive GEAR left collision/clamp");
    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    CHECK(ui.offsets[DZONE_GEAR].dx > 0 && ui.offsets[DZONE_GEAR].dx <= 24, "idrive GEAR right collision/clamp");
    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_UP);
    CHECK(ui.offsets[DZONE_GEAR].dy < 0 && ui.offsets[DZONE_GEAR].dy >= -24, "idrive GEAR up collision/clamp");
    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_DOWN);
    CHECK(ui.offsets[DZONE_GEAR].dy == 0, "idrive GEAR bottom safe-area clamp");

    /* BACK in ADJUST resets dx/dy to 0 and returns to SELECT */
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_BACK) && ui.mode == UI_MODE_SELECT_ZONE, "idrive BACK resets offset");
    CHECK(ui.offsets[DZONE_GEAR].dx == 0 && ui.offsets[DZONE_GEAR].dy == 0, "idrive offset zeroed");

    /* Edge card DZONE_RPM_BAR (at x=24, y=14, w=1232) must clamp to 0 on left/right/top */
    ui.focused = DZONE_RPM_BAR;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    f1_idrive_handle(&ui, &cfg, IDRIVE_LEFT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);
    f1_idrive_handle(&ui, &cfg, IDRIVE_DOWN);
    CHECK(ui.offsets[DZONE_RPM_BAR].dx == 0 && ui.offsets[DZONE_RPM_BAR].dy == 4, "idrive RPM_BAR edge clamp");
    /* Live Safe-Area preset cycling via CW/CCW on RPM_BAR */
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.safe_margin_left == 72u && cfg.safe_margin_top == 48u, "idrive safe preset -> Aggressive 72/48");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.safe_margin_left == 24u && cfg.safe_margin_top == 16u, "idrive safe preset -> OEM 24/16");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CCW) && cfg.safe_margin_left == 72u, "idrive safe preset CCW -> Aggressive");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CCW) && cfg.safe_margin_left == 56u, "idrive safe preset CCW -> Aftermarket Std");
    {
        f1_config_t tiny = cfg;
        tiny.safe_margin_left = 200u; tiny.safe_margin_right = 200u;
        tiny.safe_margin_top = 100u; tiny.safe_margin_bottom = 100u;
        cic_rect_t sb = f1_idrive_safe_bounds(&tiny);
        CHECK(sb.w == 960 && sb.h == 336, "safe_bounds minimum clamp 960x336");
        sb = f1_idrive_safe_bounds(NULL);
        CHECK(sb.x == 56 && sb.y == 32, "safe_bounds NULL fallback");
    }
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH) && ui.mode == UI_MODE_SELECT_ZONE, "idrive PUSH -> SELECT");

    /* TORQUE scale toggle 350 <-> 500 */
    ui.focused = DZONE_TORQUE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && cfg.torque_max_nm == 500u, "idrive TORQUE 350->500");
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CCW) && cfg.torque_max_nm == 350u, "idrive TORQUE 500->350");
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);

    /* IAT / COOLANT / OIL bus mode toggle HYBRID <-> PASSIVE */
    ui.focused = DZONE_IAT;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CCW) && ui.bus_mode_toggle_triggered, "idrive IAT signals atomic bus_mode toggle CCW");
    ui.bus_mode_toggle_triggered = false;
    CHECK(f1_idrive_handle(&ui, &cfg, IDRIVE_CW) && ui.bus_mode_toggle_triggered, "idrive IAT signals atomic bus_mode toggle CW");
}

/* 5. f1_collector.c — ALL 256 UDS SIDs + 2C subfunctions, all K-CAN IDs/DLCs/bounds, DSC 65535 fallback, timeouts */
static void suite_collector(void) {
    f1_collector_t col;
    telemetry_pool_t pool;
    telemetry_snapshot_t snap;
    f1_config_t cfg;
    kcan_msg_t m;
    uds_req_t u;
    int sid, sub;

    f1_config_defaults(&cfg);
    cic_bus_init();
    f1_collector_init(NULL, NULL);
    f1_collector_request_gmax_reset(NULL);
    f1_collector_decode_kcan(NULL, &cfg, &m);
    f1_collector_apply_timeouts(NULL, &cfg, 1000u);
    f1_collector_step(NULL, &cfg, &pool, 1000u);
    CHECK(f1_collector_uds_query_safe(NULL, &u) == UDS_NEG_RESP, "uds_query_safe NULL col");

    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);

    /* Exhaustive 256-SID UDS read-only allowlist security test */
    CHECK(!cic_bus_uds_allowlist_ok(NULL, 3), "uds allowlist NULL");
    {
        uint8_t dummy[2] = {0x22u, 0x00u};
        CHECK(!cic_bus_uds_allowlist_ok(dummy, 0), "uds allowlist len 0");
    }
    for (sid = 0; sid <= 0xFF; sid++) {
        uint8_t req2[2] = {(uint8_t)sid, 0x01u};
        bool expected = (sid == 0x1A || sid == 0x21); /* R2-10: 2-byte 0x2C rejected */
        CHECK(cic_bus_uds_allowlist_ok(req2, 2) == expected, "uds 256-SID allowlist matrix");
    }
    /* 0x2C with len == 1 must fail */
    {
        uint8_t req2c_short[1] = {0x2Cu};
        CHECK(!cic_bus_uds_allowlist_ok(req2c_short, 1), "uds 0x2C len=1 rejected");
    }
    /* All 256 subfunctions of 0x2C */
    for (sub = 0; sub <= 0xFF; sub++) {
        uint8_t req2c[2] = {0x2Cu, (uint8_t)sub};
        bool expected = false; /* R2-10: 2-byte 0x2C rejected */
        CHECK(cic_bus_uds_allowlist_ok(req2c, 2) == expected, "uds 0x2C 256-subfunction matrix");
    }

    /* Direct UDS query fault injection: blocked write, timeout, neg resp, ok */
    memset(&u, 0, sizeof(u));
    u.ecu_addr = UDS_ECU_DME; u.req_len = 3; u.req[0] = 0x2Eu; u.req[1] = 0xF1u; u.req[2] = 0x90u;
    CHECK(f1_collector_uds_query_safe(&col, &u) == UDS_BLOCKED_WRITE, "uds 0x2E WriteDataByID blocked");
    CHECK(col.uds_blocked_count == 1u, "uds blocked counter incremented");

    emu_bus_config_uds(38, false, 0u); /* offline -> timeout */
    u.req[0] = 0x22u; u.req[1] = 0xF4u; u.req[2] = 0x0Fu;
    CHECK(f1_collector_uds_query_safe(&col, &u) == UDS_TIMEOUT, "uds offline timeout");

    emu_bus_config_uds(38, true, 0u);
    u.req[0] = 0x22u; u.req[1] = 0x99u; u.req[2] = 0x99u; /* unknown DID -> NEG_RESP */
    CHECK(f1_collector_uds_query_safe(&col, &u) == UDS_NEG_RESP, "uds unknown DID NEG_RESP");

    u.req[0] = 0x22u; u.req[1] = 0xF4u; u.req[2] = 0x0Fu;
    CHECK(f1_collector_uds_query_safe(&col, &u) == UDS_OK, "uds IAT DID OK");

    /* Truncated DLC & invalid-value K-CAN frames */
    memset(&m, 0, sizeof(m));
    m.ts_ms = 1000u; m.dlc = 0u;
    m.can_id = KCAN_ID_RPM_THR;   f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_TRQ_BRK;   f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_SPEED;     f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_STEER;     f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_WHEELS;    f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_DSC_ACCEL; f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_TEMPS;     f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_GEAR;      f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = KCAN_ID_PDC;       f1_collector_decode_kcan(&col, &cfg, &m);
    m.can_id = 0x7FFu;            f1_collector_decode_kcan(&col, &cfg, &m); /* unknown ID */

    /* RPM > 8500 & THR == 0xFF rejected */
    m.can_id = KCAN_ID_RPM_THR; m.dlc = 8;
    m.data[3] = 0xFFu; m.data[4] = 0xFFu; m.data[5] = 0xFFu;
    f1_collector_decode_kcan(&col, &cfg, &m);
    CHECK(!col.work.rpm_valid && !col.work.thr_valid, "invalid RPM/THR rejected");

    /* Torque negative clamp (<0 -> 0) and over-1000 clamp (>1000 -> 1000) and EMA smoothing */
    emu_bus_inject_trq_brk(-50, true, 1100u);
    emu_bus_inject_trq_brk(1020, false, 1110u);
    emu_bus_inject_trq_brk(240, true, 1120u);
    /* Speed 0x0FFF invalid + valid */
    m.can_id = KCAN_ID_SPEED; m.dlc = 8; m.data[0] = 0xFFu; m.data[1] = 0x0Fu;
    f1_collector_decode_kcan(&col, &cfg, &m);
    CHECK(!col.work.speed_valid, "speed 0x0FFF invalid");
    emu_bus_inject_speed(128u, 1120u);

    /* Steer out-of-range + valid */
    emu_bus_inject_steer(9000, 1120u);
    emu_bus_inject_steer(-185, 1125u);

    /* DSC real lon vs 65535 sentinel fallback + wheel speed accel/decel clamp ±150 */
    emu_bus_inject_dsc_accel(45, (uint16_t)30, 1100u); /* valid lon */
    emu_bus_inject_wheels(500u, 1100u); /* 50.0 km/h */
    emu_bus_inject_wheels(550u, 1120u); /* dt=20ms < 50ms ignored */
    emu_bus_inject_dsc_accel(50, DSC_ACCEL_SENTINEL_RAW, 1200u); /* sentinel -> fallback ON */
    emu_bus_inject_wheels(500u, 1200u);
    emu_bus_inject_wheels(1500u, 1300u); /* extreme +accel -> clamps to +150 */
    emu_bus_inject_wheels(100u, 1400u);  /* extreme -decel -> clamps to -150 */
    emu_bus_inject_wheels(100u, 2500u);  /* dt=1100ms > 500ms ignored */

    /* Temps 0xFF invalid + valid */
    m.can_id = KCAN_ID_TEMPS; m.dlc = 8; m.data[0] = 0xFFu; m.data[1] = 0xFFu;
    f1_collector_decode_kcan(&col, &cfg, &m);
    emu_bus_inject_temps(92, 108, 2500u);

    /* ALL gear codes: P, R, N, D1..D8 + D0, S1..S8 + S9, M1..M8 + M0, unknown 0xFF */
    emu_bus_inject_gear(0x01u, 0u, 2500u);
    emu_bus_inject_gear(0x02u, 0u, 2500u);
    emu_bus_inject_gear(0x03u, 0u, 2500u);
    emu_bus_inject_gear(0x04u, 0u, 2500u);
    emu_bus_inject_gear(0x04u, 4u, 2500u);
    emu_bus_inject_gear(0x05u, 9u, 2500u);
    emu_bus_inject_gear(0x05u, 4u, 2500u);
    emu_bus_inject_gear(0x06u, 0u, 2500u);
    emu_bus_inject_gear(0x06u, 3u, 2500u);
    emu_bus_inject_gear(0xFFu, 0u, 2500u);
    emu_bus_inject_gear(0x05u, 5u, 2510u);

    emu_bus_inject_rpm_thr(5600u, 85u, 2510u);
    emu_bus_inject_pdc(true, 2510u);
    emu_bus_inject_pdc(false, 2515u);

    f1_collector_request_gmax_reset(&col);
    f1_collector_step(&col, &cfg, &pool, 2520u);
    mem_pool_read_snapshot(&pool, &snap);
    CHECK(snap.rpm == 5600u && snap.thr_pct == 85u && snap.gear_mode == GEAR_S && snap.gear_num == 5u, "collector full step decode");
    CHECK(snap.iat.valid && snap.iat.value_c == 38, "collector 1Hz IAT UDS decoded");
    CHECK(snap.g_max_x100 == snap.g_total_x100, "collector gmax reset applied");

    /* Strict 1 Hz UDS throttle: stepping at +500ms must NOT query UDS */
    {
        uint64_t ok_before = col.uds_ok_count;
        f1_collector_step(&col, &cfg, &pool, 3020u);
        CHECK(col.uds_ok_count == ok_before, "UDS throttled at +500ms");
        f1_collector_step(&col, &cfg, &pool, 3520u);
        CHECK(col.uds_ok_count == ok_before + 1u, "UDS allowed at +1000ms");
    }

    /* Passive K-CAN mode skips UDS completely */
    cfg.bus_mode = BUS_MODE_PASSIVE_KCAN;
    f1_collector_set_bus_mode(&col, BUS_MODE_PASSIVE_KCAN);
    {
        uint64_t ok_before = col.uds_ok_count;
        f1_collector_step(&col, &cfg, &pool, 5000u);
        CHECK(col.uds_ok_count == ok_before, "PASSIVE_KCAN skips UDS");
    }

    /* Sensor timeouts: advance beyond sensor_timeout_ms (2500ms) -> ALL sensors invalidate */
    f1_collector_apply_timeouts(&col, &cfg, 10000u);
    CHECK(!col.work.rpm_valid && !col.work.thr_valid && !col.work.brk_valid &&
          !col.work.speed_valid && !col.work.steer_valid && !col.work.torque_valid &&
          !col.work.g_valid && !col.work.gear_valid &&
          !col.work.coolant.valid && !col.work.oil.valid && !col.work.iat.valid,
          "all 11 sensor groups invalidate cleanly on timeout");
    cic_bus_shutdown();
}

/* 6. f1_font.c — all 5x7 & hero glyphs, lowercase folding, unknown glyphs, NULL/0 guards */
static void suite_font(void) {
    CHECK(cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H), "gfx init for font");
    CHECK(f1_text_width(NULL, 2) == 0, "text_width NULL");
    CHECK(f1_text_width("ABC", 0) == 0, "text_width scale 0");
    CHECK(f1_text_width("", 2) == 0, "text_width empty");
    CHECK(f1_text_width("RPM", 2) > 0, "text_width RPM");

    f1_draw_text(0, 0, NULL, 2, RGB32(255,255,255));
    f1_draw_text(0, 0, "RPM", 0, RGB32(255,255,255));
    f1_draw_text(10, 10, "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZmo-+.:%/ abcdefghijklmnpqrstuvwxyz@~", 1, RGB32(255,255,255));
    f1_draw_text_right(600, 30, "RIGHT", 2, RGB32(255,255,255));
    f1_draw_text_center(640, 50, "CENTER", 2, RGB32(255,255,255));

    CHECK(f1_hero_width(NULL, 20, 4) == 0, "hero_width NULL");
    CHECK(f1_hero_width("1.23", 20, 4) > 0, "hero_width with dot");
    f1_draw_hero(0, 0, NULL, 20, 40, 4, 4, RGB32(255,255,255));
    f1_draw_hero(10, 80, "0123456789-.PRNDSM ?", 24, 44, 5, 4, RGB32(255,255,255));
    /* Edge case gh == stroke (st == 0, lh == 0, vh == 0 branches) */
    f1_draw_hero(10, 150, "NRM", 10, 4, 4, 2, RGB32(255,255,255));
    cic_gfx_shutdown();
}

/* 7. f1_renderer.c — static 0-fps caching, all 12 dirty rects, every color/state/PDC/grid/mode branch */
static void suite_renderer(void) {
    f1_renderer_t r;
    f1_config_t cfg;
    f1_idrive_t ui;
    telemetry_snapshot_t s;
    int f;

    CHECK(cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H), "gfx init for renderer");
    f1_config_defaults(&cfg);
    f1_idrive_init(&ui);
    f1_renderer_init(NULL);
    f1_renderer_init(&r);
    memset(&s, 0, sizeof(s));

    /* NULL guards */
    f1_renderer_render(NULL, &cfg, &s, &ui, true);
    f1_renderer_render(&r, NULL, &s, &ui, true);
    f1_renderer_render(&r, &cfg, NULL, &ui, true);

    /* Render 1: ALL invalid (--- / -- / OFF states) */
    f1_renderer_render(&r, &cfg, &s, &ui, false);
    CHECK(r.static_draw_count == 1u, "renderer initial static draw == 1");

    /* Render 2: No changes -> 0 dirty rects, static_draw_count stays 1 */
    f1_renderer_render(&r, &cfg, &s, &ui, false);
    CHECK(cic_gfx_dirty_count() == 0u && r.static_draw_count == 1u, "renderer idle frame 0 dirty rects");

    /* Render 3: Valid driving + cold temps + D3 + grid OFF */
    s.rpm = 3500u; s.rpm_valid = true;
    s.speed_kmh = 80u; s.speed_valid = true;
    s.g_lat_x100 = 200; s.g_lon_x100 = -200; s.g_total_x100 = 283; s.g_max_x100 = 283; s.g_valid = true;
    s.thr_pct = 50u; s.thr_valid = true;
    s.brk_active = false; s.brk_valid = true;
    s.steer_deg_x10 = -6000; s.steer_valid = true; /* clamps <-450 */
    s.gear_mode = GEAR_D; s.gear_num = 3u; s.gear_valid = true;
    s.torque_ema_x10 = 1800; s.torque_valid = true;
    s.coolant.value_c = -5; s.coolant.valid = true; /* <0 -> 000 + COLD */
    s.oil.value_c = 55; s.oil.valid = true;         /* <70 -> COLD */
    s.iat.value_c = 30; s.iat.valid = true;         /* normal WHITE */
    f1_renderer_render(&r, &cfg, &s, &ui, false);
    CHECK(r.static_draw_count == 1u, "renderer dynamic update keeps static_draw_count == 1");

    /* Render 4: Hot temps + extreme +G/-G + steer >+450 + BRK ON + redline shift-flash + over-max torque + S4 */
    s.rpm = 7500u; /* >7000 clamps 36 segs, >=6500 triggers shift flash */
    s.g_lat_x100 = -200; s.g_lon_x100 = 200;
    s.thr_pct = 0u;
    s.brk_active = true;
    s.steer_deg_x10 = 6000; /* clamps >+450 */
    s.gear_mode = GEAR_S; s.gear_num = 4u;
    s.torque_ema_x10 = 6000; /* >350Nm clamps 20 segs + red */
    s.coolant.value_c = 115; /* >=110 RED */
    s.oil.value_c = 130;     /* >=125 RED */
    s.iat.value_c = 62;      /* >=55 AMBER */
    for (f = 0; f < 6; f++) f1_renderer_render(&r, &cfg, &s, &ui, false); /* hits both flash_off true & false */

    /* Render 5: Negative torque & normal coolant/oil + M/P/R/N/UNKNOWN gears */
    s.rpm = 800u; /* <1000 */
    s.torque_ema_x10 = -100; /* clamps lit < 0 -> 0 */
    s.coolant.value_c = 90;
    s.oil.value_c = 100;
    s.gear_mode = GEAR_M; s.gear_num = 2u; f1_renderer_render(&r, &cfg, &s, &ui, false);
    s.gear_mode = GEAR_P; s.gear_num = 0u; f1_renderer_render(&r, &cfg, &s, &ui, false);
    s.gear_mode = GEAR_R; s.gear_num = 0u; f1_renderer_render(&r, &cfg, &s, &ui, false);
    s.gear_mode = GEAR_N; s.gear_num = 0u; f1_renderer_render(&r, &cfg, &s, &ui, false);
    s.gear_mode = GEAR_UNKNOWN;            f1_renderer_render(&r, &cfg, &s, &ui, false);

    /* Render 6: 500 Nm scale + design grid ON + UI_MODE_SELECT_ZONE + UI_MODE_ADJUST_ZONE */
    cfg.torque_max_nm = 500u;
    cfg.show_design_grid = true;
    ui.mode = UI_MODE_SELECT_ZONE;
    ui.layout_dirty = true;
    f1_renderer_render(&r, &cfg, &s, &ui, false);
    ui.mode = UI_MODE_ADJUST_ZONE;
    ui.layout_dirty = true;
    f1_renderer_render(&r, &cfg, &s, &ui, false);

    /* Render 7: PDC active yield (first frame draws PDC, second frame skips) + exit back to driving */
    s.pdc_active = true;
    f1_renderer_render(&r, &cfg, &s, &ui, false);
    CHECK(r.last_yielded == true && r.static_drawn == false, "renderer PDC yield");
    f1_renderer_render(&r, &cfg, &s, &ui, false); /* steady PDC */
    s.pdc_active = false;
    f1_renderer_render(&r, &cfg, &s, &ui, false); /* resume from PDC */
    CHECK(r.last_yielded == false && r.static_drawn == true, "renderer resumes cleanly after PDC");

    cic_gfx_shutdown();
}

int main(void) {
    printf("=== BMW E84 CIC F1 v2 — Exhaustive Full-Coverage & Fault-Injection Suite ===\n");
    suite_mem_pool();
    suite_config();
    suite_watchdog();
    suite_idrive();
    suite_collector();
    suite_font();
    suite_renderer();
    printf("===========================================================================\n");
    printf("EXHAUSTIVE SUITE RESULT: %d PASSED, %d FAILED\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
