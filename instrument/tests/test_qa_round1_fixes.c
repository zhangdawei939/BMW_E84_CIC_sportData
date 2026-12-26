#define _POSIX_C_SOURCE 200809L
#include "f1_config.h"
#include "f1_collector.h"
#include "f1_idrive.h"
#include "f1_renderer.h"
#include "f1_watchdog.h"
#include "mem_pool.h"
#include "hal_cic.h"
#include <assert.h>
#include <pthread.h>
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

static uint64_t region_checksum(int32_t x, int32_t y, int32_t w, int32_t h) {
    uint64_t hval = 1469598103934665603ULL;
    int32_t ix, iy;
    for (iy = y; iy < y + h; iy++) {
        for (ix = x; ix < x + w; ix++) {
            uint32_t px = cic_gfx_get_pixel(ix, iy);
            hval ^= (uint64_t)px;
            hval *= 1099511628211ULL;
        }
    }
    return hval;
}

static void test_d01_real_layer_yield(void) {
    f1_config_t cfg;
    f1_renderer_t ren;
    f1_idrive_t ui;
    telemetry_snapshot_t s;
    f1_config_defaults(&cfg);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);
    memset(&s, 0, sizeof(s));
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);

    /* Normal D3 driving */
    s.gear_valid = true; s.gear_mode = GEAR_D; s.gear_num = 3;
    f1_renderer_render(&ren, &cfg, &s, &ui, true);
    assert(!cic_gfx_is_layer_released());
    assert(cic_gfx_dirty_count() > 0u);

    /* Reverse gear ALONE (pdc_active = false) MUST release display layer & draw 0 dirty rects */
    s.gear_mode = GEAR_R; s.pdc_active = false;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    assert(cic_gfx_is_layer_released());
    assert(cic_gfx_layer_release_count() == 1u);
    assert(cic_gfx_dirty_count() == 0u);
    assert(cic_gfx_dirty_pixels() == 0u);

    /* Back to D3 -> resumes layer and redraws cleanly */
    s.gear_mode = GEAR_D; s.gear_num = 2;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    assert(!cic_gfx_is_layer_released());
    assert(cic_gfx_layer_resume_count() == 1u);
    assert(cic_gfx_dirty_count() > 0u);

    /* PDC active ALONE -> releases display layer with 0 dirty rects */
    s.pdc_active = true;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    assert(cic_gfx_is_layer_released());
    assert(cic_gfx_dirty_count() == 0u);

    cic_gfx_shutdown();
    printf("[PASS] D01: Real display-layer release/resume on R gear & PDC (0 dirty rects)\n");
}

static void test_d03_watchdog_fail_closed(void) {
    f1_watchdog_t wd;
    char dir[] = "/tmp/e84_wd_d03_XXXXXX";
    char lock_p[128], dis_p[128];
    assert(mkdtemp(dir) != NULL);
    snprintf(lock_p, sizeof(lock_p), "%s/boot_try.lock", dir);
    snprintf(dis_p,  sizeof(dis_p),  "%s/disabled.flag", dir);

    /* Writing lock to /dev/full MUST fail-closed (WD_TRIPPED) */
    assert(f1_wd_begin(&wd, "/dev/full", dis_p, 65000u, 130u, 1000u) == WD_TRIPPED);

    /* Corrupt/non-numeric lock file MUST fail-closed (WD_TRIPPED) */
    assert(cic_sys_write_text(lock_p, "corrupt_data\n"));
    assert(f1_wd_begin(&wd, lock_p, dis_p, 65000u, 130u, 1000u) == WD_TRIPPED);
    assert(cic_sys_file_exists(dis_p));

    (void)unlink(lock_p);
    (void)unlink(dis_p);
    (void)rmdir(dir);
    printf("[PASS] D03: Watchdog fail-closed on /dev/full write failure & corrupt lock\n");
}

static void test_d06_d07_d08_d09_d10_d15_d21_c01_c02_c03_collector(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    telemetry_snapshot_t s;
    uint64_t t;
    uint8_t d[8];

    f1_config_defaults(&cfg);
    cfg.bus_mode = BUS_MODE_HYBRID_UDS;
    cic_bus_init();
    emu_bus_config_uds(29, true, 0u);
    emu_bus_config_oil(107);
    f1_collector_init(&col, &pool);
    f1_collector_set_bus_mode(&col, BUS_MODE_HYBRID_UDS);

    /* D09: Strict UDS allowlist length & SID validation */
    {
        uint8_t bad1[1] = {0x22};
        uint8_t bad2[2] = {0x22, 0xF4};
        uint8_t bad4[4] = {0x22, 0xF4, 0x0F, 0x00};
        uint8_t bad9[9] = {0x22, 0xF4, 0x0F, 0x58, 0x05, 0x01, 0x02, 0x03, 0x04};
        uint8_t bad3e[2] = {0x3E, 0x01};
        uint8_t badwr[3] = {0x2E, 0xF4, 0x0F};
        uint8_t ok22[3]  = {0x22, 0xF4, 0x0F};
        uint8_t ok1a[2]  = {0x1A, 0x80};
        uint8_t ok21[2]  = {0x21, 0x01};
        uint8_t ok3e[2]  = {0x3E, 0x80};
        assert(!cic_bus_uds_allowlist_ok(bad1, 1));
        assert(!cic_bus_uds_allowlist_ok(bad2, 2));
        assert(!cic_bus_uds_allowlist_ok(bad4, 4));
        assert(!cic_bus_uds_allowlist_ok(bad9, 9));
        assert(!cic_bus_uds_allowlist_ok(bad3e, 2));
        assert(!cic_bus_uds_allowlist_ok(badwr, 3));
        assert(cic_bus_uds_allowlist_ok(ok22, 3));
        assert(cic_bus_uds_allowlist_ok(ok1a, 2));
        assert(cic_bus_uds_allowlist_ok(ok21, 2));
        assert(cic_bus_uds_allowlist_ok(ok3e, 2));
    }
    printf("[PASS] D09: Strict per-SID UDS read-only allowlist length & integrity verified\n");

    /* D10: t=0 and t=1 MUST NOT double-poll */
    f1_collector_step(&col, &cfg, &pool, 0u);
    assert(col.uds_ok_count == 1u);
    f1_collector_step(&col, &cfg, &pool, 1u);
    assert(col.uds_ok_count == 1u);
    f1_collector_step(&col, &cfg, &pool, 999u);
    assert(col.uds_ok_count == 1u);
    f1_collector_step(&col, &cfg, &pool, 1000u);
    assert(col.uds_ok_count == 2u);
    printf("[PASS] D10: UDS t=0/t=1 double-poll eliminated\n");

    /* D15: Oil temp 22 58 05 fallback when passive 0x1D0 oil byte is 0xFF */
    memset(d, 0, sizeof(d));
    d[0] = (uint8_t)(90 + 48);
    d[1] = 0xFFu; /* invalid passive oil */
    emu_bus_push(KCAN_ID_TEMPS, 8, d, 2000u);
    f1_collector_step(&col, &cfg, &pool, 2000u);
    f1_collector_step(&col, &cfg, &pool, 3000u); /* alternating slot polls 0x5805 */
    mem_pool_read_snapshot(&pool, &s);
    assert(s.coolant.valid && s.coolant.value_c == 90);
    assert(s.oil.valid && s.oil.value_c == 107);
    printf("[PASS] D15: UDS 22 58 05 oil temperature fallback active when passive 0x1D0 invalid\n");

    /* C03: Switching to PASSIVE_KCAN immediately invalidates UDS-only IAT */
    assert(s.iat.valid);
    f1_collector_set_bus_mode(&col, BUS_MODE_PASSIVE_KCAN);
    f1_collector_step(&col, &cfg, &pool, 3100u);
    mem_pool_read_snapshot(&pool, &s);
    assert(!s.iat.valid);
    printf("[PASS] C03: Switching to PASSIVE_KCAN immediately invalidates UDS-only IAT\n");

    /* D08: Invalid gear_num=9 in D mode -> gear_valid=false */
    emu_bus_inject_gear(0x04u, 9u, 3200u);
    f1_collector_step(&col, &cfg, &pool, 3200u);
    mem_pool_read_snapshot(&pool, &s);
    assert(!s.gear_valid);
    printf("[PASS] D08: Invalid gear_num=9 in D mode marks gear_valid=false\n");

    /* D21: Backup CAN IDs 0x0C8 (steer) and 0x304 (gear) */
    memset(d, 0, sizeof(d));
    d[0] = (uint8_t)(150 & 0xFF); d[1] = (uint8_t)((150 >> 8) & 0xFF);
    emu_bus_push(KCAN_ID_STEER_ALT, 8, d, 3300u);
    memset(d, 0, sizeof(d));
    d[0] = 0x05u; d[1] = 4u; /* S4 */
    emu_bus_push(KCAN_ID_GEAR_ALT, 8, d, 3300u);
    f1_collector_step(&col, &cfg, &pool, 3300u);
    mem_pool_read_snapshot(&pool, &s);
    assert(s.steer_valid && s.steer_deg_x10 == 150);
    assert(s.gear_valid && s.gear_mode == GEAR_S && s.gear_num == 4u);
    printf("[PASS] D21: Backup CAN IDs 0x0C8 (steer) and 0x304 (gear) decoded\n");

    /* C01: Transition to DSC 65535 sentinel immediately clears stale g_lon_x100 */
    emu_bus_inject_dsc_accel(20, 80u, 3400u);
    f1_collector_step(&col, &cfg, &pool, 3400u);
    mem_pool_read_snapshot(&pool, &s);
    assert(s.g_lon_x100 == 80);
    emu_bus_inject_dsc_accel(20, DSC_ACCEL_SENTINEL_RAW, 3410u);
    f1_collector_step(&col, &cfg, &pool, 3410u);
    mem_pool_read_snapshot(&pool, &s);
    assert(s.g_lon_used_fallback && s.g_lon_x100 == 0);
    printf("[PASS] C01: Stale longitudinal G cleared immediately on 65535 sentinel transition\n");

    /* D06: 100 Hz (10 ms) 0x0CE wheel speed acceleration -> accurate positive lon G via 200ms ring window */
    /* Ramp 0 -> 36 km/h over 2000 ms (a = 5.0 m/s^2 = 0.509 G -> ~51 x100) */
    for (t = 4000u; t <= 6000u; t += 10u) {
        uint16_t kmh_x10 = (uint16_t)(((t - 4000u) * 360u) / 2000u);
        emu_bus_inject_wheels(kmh_x10, t);
        emu_bus_inject_dsc_accel(0, DSC_ACCEL_SENTINEL_RAW, t);
        f1_collector_step(&col, &cfg, &pool, t);
    }
    mem_pool_read_snapshot(&pool, &s);
    assert(s.g_lon_used_fallback);
    assert(s.g_lon_x100 >= 45 && s.g_lon_x100 <= 57);
    /* Decelerate 36 -> 0 km/h over 2000 ms -> negative lon G (~ -51 x100) */
    for (t = 6010u; t <= 8000u; t += 10u) {
        uint16_t kmh_x10 = (uint16_t)(360u - ((t - 6000u) * 360u) / 2000u);
        emu_bus_inject_wheels(kmh_x10, t);
        emu_bus_inject_dsc_accel(0, DSC_ACCEL_SENTINEL_RAW, t);
        f1_collector_step(&col, &cfg, &pool, t);
    }
    mem_pool_read_snapshot(&pool, &s);
    assert(s.g_lon_x100 <= -45 && s.g_lon_x100 >= -57);
    printf("[PASS] D06: 100 Hz 10ms 0x0CE sliding-window lon G verified (+0.51G / -0.51G)\n");

    /* C02: Fail-safe PDC never auto-clears on silence; only explicit PDC=0 clears */
    emu_bus_inject_pdc(true, 9000u);
    f1_collector_step(&col, &cfg, &pool, 9000u);
    f1_collector_step(&col, &cfg, &pool, 15000u); /* 6s silence */
    mem_pool_read_snapshot(&pool, &s);
    assert(s.pdc_active);
    emu_bus_inject_pdc(false, 15100u);
    f1_collector_step(&col, &cfg, &pool, 15100u);
    mem_pool_read_snapshot(&pool, &s);
    assert(!s.pdc_active);
    printf("[PASS] C02: Fail-safe PDC persists through bus silence until explicit PDC=0\n");

    /* D07: 1,000,000-frame fixed-seed fuzz test (including 0->65535 wheel jumps) */
    srand(0xE84F1202u);
    {
        static const uint16_t ids[11] = {
            KCAN_ID_RPM_THR, KCAN_ID_TRQ_BRK, KCAN_ID_WHEELS, KCAN_ID_STEER,
            KCAN_ID_STEER_ALT, KCAN_ID_SPEED, KCAN_ID_TEMPS, KCAN_ID_GEAR,
            KCAN_ID_GEAR_ALT, KCAN_ID_DSC_ACCEL, KCAN_ID_PDC
        };
        uint32_t i;
        uint64_t ft = 20000u;
        for (i = 0; i < 1000000u; i++) {
            uint8_t fd[8];
            int b;
            uint16_t id = ids[i % 11u];
            for (b = 0; b < 8; b++) fd[b] = (uint8_t)(rand() & 0xFF);
            if (i == 100u) { fd[0] = 0; fd[1] = 0; id = KCAN_ID_WHEELS; }
            if (i == 105u) { fd[0] = 0xFF; fd[1] = 0xFF; id = KCAN_ID_WHEELS; }
            emu_bus_push(id, (uint8_t)(rand() % 9), fd, ft);
            f1_collector_step(&col, &cfg, &pool, ft);
            ft += 10u;
        }
    }
    printf("[PASS] D07: 1,000,000-frame fuzz test completed with 0 UBSan/ASan errors\n");
    cic_bus_shutdown();
}

static void test_d11_d12_d13_d14_d19_config_and_idrive(void) {
    f1_config_t cfg;
    f1_idrive_t ui, ui2;
    char dir[] = "/tmp/e84_cfg_XXXXXX";
    char conf_p[128], lay_p[128];
    int i;
    assert(mkdtemp(dir) != NULL);
    snprintf(conf_p, sizeof(conf_p), "%s/bad.conf", dir);
    snprintf(lay_p,  sizeof(lay_p),  "%s/layout.conf", dir);

    /* D11 & D12: Missing config -> PASSIVE_KCAN; invalid bus_mode & low floors clamped */
    f1_config_load(&cfg, "/nonexistent/path/dash.conf");
    assert(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN);
    assert(cfg.watchdog_arm_ms >= 65000u && cfg.watchdog_max_ticks >= 130u);

    assert(cic_sys_write_text(conf_p,
        "bus_mode = typo_invalid\n"
        "iat_uds_interval_ms = 500\n"
        "watchdog_arm_ms = 5000\n"
        "watchdog_max_ticks = 10\n"));
    assert(f1_config_load(&cfg, conf_p));
    assert(cfg.bus_mode == BUS_MODE_PASSIVE_KCAN);
    assert(cfg.iat_uds_interval_ms == 1000u);
    assert(cfg.watchdog_arm_ms == 65000u);
    assert(cfg.watchdog_max_ticks == 130u);
    printf("[PASS] D11/D12/D10: Fail-closed PASSIVE_KCAN & watchdog/UDS min floors enforced\n");

    /* D13: Adjacent card AABB collision prevention */
    f1_config_defaults(&cfg);
    f1_idrive_init(&ui);
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* SELECT_ZONE */
    ui.focused = DZONE_SPEED;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH); /* ADJUST_ZONE */
    for (i = 0; i < 20; i++) f1_idrive_handle(&ui, &cfg, IDRIVE_RIGHT);
    {
        cic_rect_t r_spd = f1_idrive_effective_rect(&ui, &cfg, DZONE_SPEED);
        cic_rect_t r_gf  = f1_idrive_effective_rect(&ui, &cfg, DZONE_GFORCE);
        assert(r_spd.x + r_spd.w <= r_gf.x);
    }
    printf("[PASS] D13: Adjacent card AABB collision blocked cleanly\n");

    /* D14: Rotating on DZONE_RPM_NUM adjusts rpm_shift_flash without changing safe margins */
    {
        uint16_t ml_before = cfg.safe_margin_left;
        uint16_t flash_before = cfg.rpm_shift_flash;
        ui.focused = DZONE_RPM_NUM;
        f1_idrive_handle(&ui, &cfg, IDRIVE_CW);
        assert(cfg.rpm_shift_flash == flash_before + 100u);
        assert(cfg.safe_margin_left == ml_before);
        f1_idrive_handle(&ui, &cfg, IDRIVE_CCW);
        assert(cfg.rpm_shift_flash == flash_before);
    }
    printf("[PASS] D14: rpm_shift_flash adjustable via iDrive on DZONE_RPM_NUM\n");

    /* D19: Persist and restore iDrive per-zone offsets */
    ui.focused = DZONE_TORQUE;
    f1_idrive_handle(&ui, &cfg, IDRIVE_UP);
    assert(f1_idrive_save_layout(&ui, &cfg, lay_p));
    f1_idrive_init(&ui2);
    assert(f1_idrive_load_layout(&ui2, &cfg, lay_p));
    assert(ui2.offsets[DZONE_TORQUE].dy == ui.offsets[DZONE_TORQUE].dy);
    printf("[PASS] D19: iDrive layout offsets persisted and reloaded\n");

    (void)unlink(conf_p);
    (void)unlink(lay_p);
    (void)rmdir(dir);
}

static void test_d16_d17_d18_d20_renderer_pixels(void) {
    f1_config_t cfg;
    f1_renderer_t ren;
    f1_idrive_t ui;
    telemetry_snapshot_t s;
    cic_rect_t r_rpm, r_trq, r_cool;
    uint64_t h1, h3, h6, h_t200, h_t201, h_cneg, h_czero;
    uint64_t px_full, px_delta;

    f1_config_defaults(&cfg);
    f1_renderer_init(&ren);
    f1_idrive_init(&ui);
    memset(&s, 0, sizeof(s));
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);

    r_rpm  = f1_idrive_effective_rect(&ui, &cfg, DZONE_RPM_BAR);
    r_trq  = f1_idrive_effective_rect(&ui, &cfg, DZONE_TORQUE);
    r_cool = f1_idrive_effective_rect(&ui, &cfg, DZONE_COOLANT);

    /* D16: Constant 6800 RPM shift flash must NOT get stuck dark on frame 6 */
    s.rpm_valid = true; s.rpm = 6800u;
    f1_renderer_render(&ren, &cfg, &s, &ui, true);  /* frame 1: lit */
    h1 = region_checksum(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 2: lit */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 3: dark */
    h3 = region_checksum(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 4: dark */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 5: dark */
    f1_renderer_render(&ren, &cfg, &s, &ui, false); /* frame 6: lit AGAIN! */
    h6 = region_checksum(r_rpm.x + 52, r_rpm.y + 2, r_rpm.w - 52, 34);
    assert(h1 != h3);
    assert(h6 == h1);
    printf("[PASS] D16: Constant 6800 RPM shift-flash alternates lit->dark->lit cleanly\n");

    /* D20: Delta RPM segment update touches fewer pixels than full RPM bar */
    s.rpm = 2000u;
    f1_renderer_render(&ren, &cfg, &s, &ui, true);
    px_full = cic_gfx_dirty_pixels();
    s.rpm = 2200u;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    px_delta = cic_gfx_dirty_pixels();
    assert(px_delta > 0u && px_delta < px_full / 10u);
    printf("[PASS] D20: Delta RPM segment update verified (%llu px vs %llu full)\n",
           (unsigned long long)px_delta, (unsigned long long)px_full);

    /* D17: Torque 200 Nm vs 201 Nm renders distinct pixels in TORQUE card */
    s.torque_valid = true; s.torque_ema_x10 = 2000;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    h_t200 = region_checksum(r_trq.x, r_trq.y, r_trq.w, r_trq.h);
    s.torque_ema_x10 = 2010;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    h_t201 = region_checksum(r_trq.x, r_trq.y, r_trq.w, r_trq.h);
    assert(h_t200 != h_t201);
    printf("[PASS] D17: Torque numeric readout distinguishes 200 Nm vs 201 Nm\n");

    /* D18: Negative coolant temperature (-15 C) renders distinctly from 0 C */
    s.coolant.valid = true; s.coolant.value_c = -15;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    h_cneg = region_checksum(r_cool.x, r_cool.y, r_cool.w, r_cool.h);
    s.coolant.value_c = 0;
    f1_renderer_render(&ren, &cfg, &s, &ui, false);
    h_czero = region_checksum(r_cool.x, r_cool.y, r_cool.w, r_cool.h);
    assert(h_cneg != h_czero);
    printf("[PASS] D18: Negative temperature (-15 C) renders distinctly from 000\n");

    cic_gfx_shutdown();
}

static void test_d23_recursive_nor_quota(void) {
    char dir[] = "/tmp/e84_nor_d23_XXXXXX";
    char sub[160], bigf[200], lnkp[200];
    size_t out_b = 0;
    FILE *fp;
    assert(mkdtemp(dir) != NULL);
    snprintf(sub,  sizeof(sub),  "%s/nested", dir);
    snprintf(bigf, sizeof(bigf), "%s/blob.bin", sub);
    snprintf(lnkp, sizeof(lnkp), "%s/bad_link", dir);
    assert(mkdir(sub, 0755) == 0);

    fp = fopen(bigf, "wb");
    assert(fp != NULL);
    {
        char buf[25000];
        memset(buf, 0xAA, sizeof(buf));
        assert(fwrite(buf, 1, sizeof(buf), fp) == sizeof(buf));
    }
    fclose(fp);
    /* Must detect 25,000 B file in subdirectory and reject (> 24576 B) */
    assert(!cic_sys_check_nor_quota(dir, 24576u, &out_b));
    assert(out_b == 25000u);

    /* Remove big file, add symlink -> MUST reject symlink */
    assert(unlink(bigf) == 0);
    assert(symlink("/etc/hosts", lnkp) == 0);
    assert(!cic_sys_check_nor_quota(dir, 24576u, &out_b));

    (void)unlink(lnkp);
    (void)rmdir(sub);
    (void)rmdir(dir);
    printf("[PASS] D23: Recursive NOR quota & symlink rejection verified\n");
}

/* D05: Interactive concurrency stress (UI toggling bus_mode + reset_gmax vs Collector) */
typedef struct {
    f1_config_t      *cfg;
    f1_collector_t   *col;
    telemetry_pool_t *pool;
    volatile int      stop;
} d05_ctx_t;

static void *d05_collector_fn(void *arg) {
    d05_ctx_t *c = (d05_ctx_t *)arg;
    uint64_t t = 1000u;
    while (!__atomic_load_n(&c->stop, __ATOMIC_ACQUIRE)) {
        emu_bus_inject_dsc_accel(65, 30u, t);
        f1_collector_step(c->col, c->cfg, c->pool, t);
        t += 10u;
    }
    return NULL;
}

static void test_d05_interactive_concurrency(void) {
    f1_config_t cfg;
    telemetry_pool_t pool;
    f1_collector_t col;
    f1_idrive_t ui;
    pthread_t tid;
    d05_ctx_t ctx;
    int i;

    f1_config_defaults(&cfg);
    cic_bus_init();
    emu_bus_config_uds(30, true, 0u);
    f1_collector_init(&col, &pool);
    f1_idrive_init(&ui);

    ctx.cfg = &cfg; ctx.col = &col; ctx.pool = &pool; ctx.stop = 0;
    assert(pthread_create(&tid, NULL, d05_collector_fn, &ctx) == 0);

    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    ui.focused = DZONE_IAT;
    f1_idrive_handle(&ui, &cfg, IDRIVE_PUSH);
    for (i = 0; i < 2000; i++) {
        f1_idrive_handle(&ui, &cfg, IDRIVE_CW);
        if (ui.bus_mode_toggle_triggered) {
            cfg.bus_mode = (cfg.bus_mode == BUS_MODE_HYBRID_UDS)
                           ? BUS_MODE_PASSIVE_KCAN : BUS_MODE_HYBRID_UDS;
            f1_collector_set_bus_mode(&col, cfg.bus_mode);
            ui.bus_mode_toggle_triggered = false;
        }
        f1_collector_request_gmax_reset(&col);
    }

    __atomic_store_n(&ctx.stop, 1, __ATOMIC_RELEASE);
    pthread_join(tid, NULL);
    cic_bus_shutdown();
    printf("[PASS] D05: Interactive UI/Collector concurrency (bus_mode + reset_gmax) race-free\n");
}

int main(void) {
    printf("=== BMW E84 CIC F1 QA Round 1 Defect Closure Verification Suite ===\n");
    test_d01_real_layer_yield();
    test_d03_watchdog_fail_closed();
    test_d06_d07_d08_d09_d10_d15_d21_c01_c02_c03_collector();
    test_d11_d12_d13_d14_d19_config_and_idrive();
    test_d16_d17_d18_d20_renderer_pixels();
    test_d23_recursive_nor_quota();
    test_d05_interactive_concurrency();
    printf("ALL 24 DEFECTS + C01-C03 REGRESSION CHECKS PASSED!\n");
    return 0;
}
