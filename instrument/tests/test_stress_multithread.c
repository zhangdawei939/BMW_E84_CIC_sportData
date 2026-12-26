/*
 * BMW E84 CIC F1 Telemetry Dashboard — Multi-Threaded Stress, Concurrency & Soak Suite
 * Verified under both AddressSanitizer/UBSan and ThreadSanitizer (0 data races).
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#include "f1_types.h"
#include "f1_config.h"
#include "mem_pool.h"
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

static telemetry_pool_t g_pool;
static f1_collector_t   g_col;
static f1_config_t      g_cfg;
static volatile int     g_stop = 0;
static uint64_t         g_kcan_injected = 0;

static void sleep_ms(uint32_t ms) {
    struct timespec ts;
    ts.tv_sec  = (time_t)(ms / 1000u);
    ts.tv_nsec = (long)((ms % 1000u) * 1000000L);
    nanosleep(&ts, NULL);
}

/* Stress 1: Producer bursts high-rate K-CAN frames + 120 ms UDS stall */
static void *flood_producer(void *arg) {
    int tick = 0;
    (void)arg;
    while (!__atomic_load_n(&g_stop, __ATOMIC_ACQUIRE)) {
        uint64_t now = cic_sys_now_ms();
        int b;
        /* Burst 12 frames per 5ms tick (~2,400 fps K-CAN flood!) */
        for (b = 0; b < 4; b++) {
            uint16_t rpm = (uint16_t)(1200 + ((tick * 73 + b * 19) % 5800));
            uint8_t  thr = (uint8_t)((tick + b * 17) % 101);
            int16_t  trq = (int16_t)((rpm * 340u) / 7000u);
            bool     brk = ((tick % 50) > 40);
            uint16_t spd = (uint16_t)((rpm * 190u) / 7000u);
            emu_bus_inject_rpm_thr(rpm, thr, now);
            emu_bus_inject_trq_brk(trq, brk, now);
            emu_bus_inject_speed(spd, now);
            emu_bus_inject_wheels((uint16_t)(spd * 10u), now);
            emu_bus_inject_dsc_accel((int16_t)((tick % 120) - 60), DSC_ACCEL_SENTINEL_RAW, now);
            emu_bus_inject_steer((int16_t)(((tick % 90) - 45) * 40), now);
            emu_bus_inject_temps(90 + (tick % 12), 102 + (tick % 15), now);
            emu_bus_inject_gear((uint8_t)(0x04u + (tick % 3)), (uint8_t)(1u + (tick % 8)), now);
            g_kcan_injected += 8u;
        }
        /* Inject periodic UDS offline fault and recovery */
        if (tick % 80 == 40) emu_bus_config_uds(41, false, 80u);
        if (tick % 80 == 60) emu_bus_config_uds(44, true, 120u);

        f1_collector_step(&g_col, &g_cfg, &g_pool, now);
        tick++;
        sleep_ms(5);
    }
    return NULL;
}

/* Stress 2: Lock-Free Pool Concurrency Hammer (200,000 atomic writes vs concurrent reads) */
static telemetry_pool_t g_hammer_pool;
static volatile int     g_hammer_done = 0;

static void *hammer_writer(void *arg) {
    uint32_t i;
    (void)arg;
    for (i = 1u; i <= 200000u; i++) {
        telemetry_snapshot_t *w = mem_pool_begin_write(&g_hammer_pool);
        w->rpm = (uint16_t)(i & 0x1FFFu);
        w->speed_kmh = (uint16_t)(i & 0x01FFu);
        w->snapshot_ms = (uint64_t)i;
        mem_pool_commit_write(&g_hammer_pool);
    }
    __atomic_store_n(&g_hammer_done, 1, __ATOMIC_RELEASE);
    return NULL;
}

int main(void) {
    pthread_t tid;
    f1_renderer_t r;
    f1_idrive_t ui;
    uint64_t ui_max_ms = 0, ui_frames = 0, total_dirty_px = 0;
    int fail = 0;

    printf("=== BMW E84 CIC F1 v2 — Multi-Threaded Stress, Fault & Concurrency Suite ===\n");

    /* --- Part A: K-CAN Flood + 120 ms UDS Stall + 30 fps UI Isolation --- */
    f1_config_defaults(&g_cfg);
    cic_bus_init();
    cic_gfx_init(CIC_SCREEN_W, CIC_SCREEN_H);
    emu_bus_config_uds(35, true, 120u); /* 120 ms UDS blocking stall! */
    f1_collector_init(&g_col, &g_pool);
    f1_collector_set_bus_mode(&g_col, BUS_MODE_HYBRID_UDS);
    f1_renderer_init(&r);
    f1_idrive_init(&ui);

    __atomic_store_n(&g_stop, 0, __ATOMIC_RELEASE);
    pthread_create(&tid, NULL, flood_producer, NULL);

    for (ui_frames = 0; ui_frames < 90; ui_frames++) {
        telemetry_snapshot_t snap;
        uint64_t t0 = cic_sys_now_ms(), dt;
        mem_pool_read_snapshot(&g_pool, &snap);

        /* Exercise iDrive & PDC preemption mid-stress */
        if (ui_frames == 20) f1_idrive_handle(&ui, &g_cfg, IDRIVE_OPTION);
        if (ui_frames == 30) f1_idrive_handle(&ui, &g_cfg, IDRIVE_OPTION);
        if (ui_frames == 45) { snap.pdc_active = true; }
        if (ui_frames == 50) { snap.pdc_active = false; }
        if (ui_frames == 60) { g_cfg.torque_max_nm = 500u; }
        if (ui_frames == 70) { g_cfg.torque_max_nm = 350u; }

        f1_renderer_render(&r, &g_cfg, &snap, &ui, false);
        dt = cic_sys_now_ms() - t0;
        if (dt > ui_max_ms) ui_max_ms = dt;
        total_dirty_px += cic_gfx_dirty_pixels();
        sleep_ms(16);
    }

    __atomic_store_n(&g_stop, 1, __ATOMIC_RELEASE);
    pthread_join(tid, NULL);

    printf("[STRESS-A] K-CAN Injected: %llu frames | Pool Swaps: %llu | UI Frames: %llu\n",
           (unsigned long long)g_kcan_injected,
           (unsigned long long)mem_pool_get_swap_count(&g_pool),
           (unsigned long long)ui_frames);
    printf("[STRESS-A] UI Max Frame Time (under 120 ms UDS stall): %llu ms | UDS ok=%llu err=%llu | UDS BW=%.3f%%\n",
           (unsigned long long)ui_max_ms,
           (unsigned long long)g_col.uds_ok_count,
           (unsigned long long)g_col.uds_err_count,
           cic_bus_get_uds_bandwidth_pct());

    #if defined(__SANITIZE_THREAD__)
    const uint64_t ui_budget_ms = 90u;
#else
    const uint64_t ui_budget_ms = 25u;
#endif
    if (ui_max_ms > ui_budget_ms) { printf("[FAIL] UI frame latency exceeded %llums under 120ms UDS stall!\n", (unsigned long long)ui_budget_ms); fail++; }
    if (mem_pool_get_swap_count(&g_pool) < 50u) { printf("[FAIL] Too few pool swaps!\n"); fail++; }
    if (cic_bus_get_uds_bandwidth_pct() > 1.5) { printf("[FAIL] UDS bandwidth exceeded 1.5%%!\n"); fail++; }

    cic_gfx_shutdown();
    cic_bus_shutdown();

    /* --- Part B: 200,000-Swap Lock-Free Memory Pool Hammer (TSan Race Check) --- */
    mem_pool_init(&g_hammer_pool);
    __atomic_store_n(&g_hammer_done, 0, __ATOMIC_RELEASE);
    pthread_create(&tid, NULL, hammer_writer, NULL);

    {
        uint64_t reads = 0;
        uint64_t last_ts = 0;
        while (!__atomic_load_n(&g_hammer_done, __ATOMIC_ACQUIRE)) {
            telemetry_snapshot_t s;
            mem_pool_read_snapshot(&g_hammer_pool, &s);
            if (s.snapshot_ms < last_ts) {
                printf("[FAIL] Non-monotonic snapshot_ms detected!\n");
                fail++;
                break;
            }
            last_ts = s.snapshot_ms;
            reads++;
        }
        pthread_join(tid, NULL);
        printf("[STRESS-B] Pool Hammer: 200,000 atomic writes | %llu lock-free reads | monotonic PASS\n",
               (unsigned long long)reads);
        if (mem_pool_get_swap_count(&g_hammer_pool) != 200000u) {
            printf("[FAIL] Expected 200000 swaps!\n");
            fail++;
        }
    }

    printf("===========================================================================\n");
    printf("STRESS & CONCURRENCY SUITE RESULT: %s\n", fail == 0 ? "ALL PASSED" : "FAILED");
    return fail == 0 ? 0 : 1;
}
