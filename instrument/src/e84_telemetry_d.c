#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "e84_shm_telemetry.h"
#include "f1_config.h"
#ifdef __QNXNTO__
#include "e84_hmi_cache.h"
#include <sys/neutrino.h>
#endif
#include <fcntl.h>
#ifdef E84_ENABLE_SIM
#include "f1_collector.h"
#include "hal_cic.h"
#include "mem_pool.h"
#include <math.h>
#endif
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef E84_ENABLE_SIM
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
#endif

static volatile sig_atomic_t g_stop = 0;

static void on_sig(int sig) {
    (void)sig;
    g_stop = 1;
}

static void sleep_ms(uint32_t ms) {
    struct timespec ts;
    ts.tv_sec  = (time_t)(ms / 1000u);
    ts.tv_nsec = (long)((ms % 1000u) * 1000000L);
    nanosleep(&ts, NULL);
}

#ifdef __QNXNTO__
/* Exported by QNX 6.3.2 libc; the community sysroot omits the declaration. */
off64_t lseek64(int fd, off64_t offset, int whence);

static void bound_proc_io(void) {
    const uint64_t timeout_ns = 5000000u;
    (void)TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY,
                       NULL, &timeout_ns, NULL);
}

static bool read_hmi(void *ctx, uint32_t address, void *out, size_t size) {
    int fd = *(const int *)ctx;
    bound_proc_io();
    if (lseek64(fd, (off64_t)address, SEEK_SET) != (off64_t)address) return false;
    bound_proc_io();
    return read(fd, out, size) == (ssize_t)size;
}
#endif

#ifdef E84_ENABLE_SIM
static void inject_sim_demo(uint32_t tick, uint64_t now_ms, double sim_t) {
    double cyc = fmod(sim_t, 28.0);
    uint16_t rpm, spd;
    uint8_t thr, gmode, gnum;
    bool brk;
    int16_t trq, str_x10, lat_x100, clt, oil, iat;
    uint16_t lon_raw;

    if (cyc < 7.0) {
        /* Urban warm-up cruise D3/D4 */
        rpm = (uint16_t)(2200.0 + sin(sim_t * 0.9) * 650.0);
        spd = (uint16_t)(66.0 + sin(sim_t * 0.6) * 18.0);
        trq = (int16_t)(115.0 + sin(sim_t * 0.9) * 55.0);
        thr = (uint8_t)(28.0 + sin(sim_t * 0.9) * 14.0);
        brk = false;
        str_x10 = (int16_t)(sin(sim_t * 1.1) * 280.0);
        lat_x100 = (int16_t)(sin(sim_t * 1.1) * 24.0);
        clt = 88; oil = 96; iat = 33;
        gmode = 0x04u; /* D */
        gnum = (spd > 74u) ? 4u : 3u;
        lon_raw = (uint16_t)(int16_t)(cos(sim_t * 0.9) * 14.0);
    } else if (cyc < 16.0) {
        /* Track redline M3 <-> M4 */
        double sub = fmod(sim_t, 4.6);
        if (sub < 2.2) {
            double f = sub / 2.2;
            rpm = (uint16_t)(4200.0 + f * 3150.0);
            spd = (uint16_t)(104.0 + f * 42.0);
            trq = (int16_t)(295.0 + sin(f * 3.14159) * 50.0);
            thr = 96u; gmode = 0x06u; gnum = 3u; /* M3 */
        } else {
            double f = (sub - 2.2) / 2.4;
            rpm = (uint16_t)(5100.0 + f * 2280.0);
            spd = (uint16_t)(146.0 + f * 44.0);
            trq = (int16_t)(280.0 + sin(f * 3.14159) * 58.0);
            thr = 98u; gmode = 0x06u; gnum = 4u; /* M4 */
        }
        brk = false;
        str_x10 = (int16_t)(sin(sim_t * 1.5) * 820.0);
        lat_x100 = (int16_t)(sin(sim_t * 1.5) * 118.0);
        lon_raw = DSC_ACCEL_SENTINEL_RAW; /* Exercise 0x0CE wheel-speed fallback! */
        clt = 98; oil = 116; iat = 40;
    } else if (cyc < 22.0) {
        /* Hard brake + overheat warning */
        double bc = fmod(sim_t, 4.0);
        brk = (bc < 2.6);
        thr = brk ? 0u : 42u;
        rpm = brk ? (uint16_t)(5400.0 - (bc / 2.6) * 2600.0)
                  : (uint16_t)(2800.0 + ((bc - 2.6) / 1.4) * 1800.0);
        spd = brk ? (uint16_t)(164.0 - (bc / 2.6) * 116.0)
                  : (uint16_t)(48.0 + ((bc - 2.6) / 1.4) * 44.0);
        trq = brk ? 0 : 195;
        str_x10 = brk ? -440 : 180;
        lat_x100 = brk ? -68 : 22;
        lon_raw = (uint16_t)(int16_t)(brk ? -108 : 26);
        clt = 114; oil = 134; iat = 48;
        gmode = 0x05u; /* S */
        gnum = brk ? 3u : 2u;
    } else {
        /* Brief timeout silence window (skip injecting frames) */
        return;
    }

    emu_bus_config_uds(iat, true, 0u);
    emu_bus_inject_rpm_thr(rpm, thr, now_ms);
    emu_bus_inject_trq_brk(trq, brk, now_ms);
    emu_bus_inject_speed(spd, now_ms);
    emu_bus_inject_wheels((uint16_t)(spd * 10u), now_ms);
    emu_bus_inject_steer(str_x10, now_ms);
    emu_bus_inject_dsc_accel(lat_x100, lon_raw, now_ms);
    if ((tick % 10u) == 0u) emu_bus_inject_temps(clt, oil, now_ms);
    emu_bus_inject_gear(gmode, gnum, now_ms);
    emu_bus_inject_pdc(false, now_ms);
}
#endif

static int check_ready(const char *shm_path, const char *ctrl_path, uint32_t source_tag) {
    e84_shm_chan_t shm;
    e84_ctrl_chan_t ctrl;
    e84_telemetry_read_t sample;
    if (!e84_shm_open_reader(&shm, shm_path)) return 1;
    bool ready = e84_shm_read(&shm, &sample) && sample.source_tag == source_tag &&
                 e84_shm_is_fresh(&sample, e84_mono_ms_lo(), 1000u) &&
                 sample.backend_pid > 1u && kill((pid_t)sample.backend_pid, 0) == 0 &&
                 e84_ctrl_open_client(&ctrl, ctrl_path);
    e84_shm_close(&shm);
    if (!ready) return 1;
    e84_ctrl_close(&ctrl);
    printf("%u\n", sample.backend_pid);
    return 0;
}

int main(int argc, char **argv) {
    const char *shm_path  = E84_DEFAULT_SHM_PATH;
    const char *ctrl_path = E84_DEFAULT_CTRL_PATH;
    const char *cfg_path  = "config/dash.conf";
    const char *pid_file  = NULL;
    const char *disabled_flag = NULL;
#ifdef __QNXNTO__
    pid_t hmi_pid = 0;
#endif
    bool sim_demo = false;
    bool probe = false;
    bool vehicle_probe = false;
#ifdef __QNXNTO__
    bool cache_probe = false;
#endif
    uint32_t max_frames = 0u;
    uint32_t period_ms = 16u;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--shm-path") == 0 && i + 1 < argc) shm_path = argv[++i];
        else if (strcmp(argv[i], "--ctrl-path") == 0 && i + 1 < argc) ctrl_path = argv[++i];
        else if (strcmp(argv[i], "--config") == 0 && i + 1 < argc) cfg_path = argv[++i];
        else if (strcmp(argv[i], "--pid-file") == 0 && i + 1 < argc) pid_file = argv[++i];
        else if (strcmp(argv[i], "--disabled-flag") == 0 && i + 1 < argc) disabled_flag = argv[++i];
#ifdef __QNXNTO__
        else if (strcmp(argv[i], "--check-hmi-cache") == 0) cache_probe = true;
        else if (strcmp(argv[i], "--hmi-pid") == 0 && i + 1 < argc) {
            char *end;
            const char *arg = argv[++i];
            unsigned long pid = strtoul(arg, &end, 10);
            if (*arg < '0' || *arg > '9' || *end || pid < 2 || pid > INT32_MAX) return 2;
            hmi_pid = (pid_t)pid;
        }
#endif
        else if (strcmp(argv[i], "--check-ready") == 0) probe = true;
        else if (strcmp(argv[i], "--check-vehicle-ready") == 0) vehicle_probe = true;
        else if (strcmp(argv[i], "--sim-demo") == 0) {
#ifdef E84_ENABLE_SIM
            sim_demo = true;
#else
            fprintf(stderr, "[e84_telemetry_d] --sim-demo is available only in simulator builds\n");
            return 2;
#endif
        }
        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) max_frames = (uint32_t)strtoul(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--period-ms") == 0 && i + 1 < argc) {
            period_ms = (uint32_t)strtoul(argv[++i], NULL, 10);
            if (period_ms < 5u) period_ms = 5u;
            if (period_ms > 500u) period_ms = 500u;
        } else {
            fprintf(stderr, "[e84_telemetry_d] Invalid argument: %s\n", argv[i]);
            return 2;
        }
    }

    /* Only a bound vehicle HAL may advertise REAL_KCAN. */
    uint32_t source_tag = sim_demo ? E84_SRC_SIM_DEMO : E84_SRC_UNAVAILABLE;
    if (vehicle_probe) return check_ready(shm_path, ctrl_path, E84_SRC_REAL_KCAN);
    if (probe) return check_ready(shm_path, ctrl_path, source_tag);
#ifdef __QNXNTO__
    if (hmi_pid || cache_probe) {
        shm_path = E84_HMI_CACHE_PATH;
        ctrl_path = E84_HMI_CACHE_CTRL;
        if (cache_probe) return check_ready(shm_path, ctrl_path, E84_SRC_HMI_CACHE);
    }
#endif
    if (e84_deployment_stopped(disabled_flag, cfg_path)) return 2;

    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    f1_config_t cfg;
    (void)f1_config_load(&cfg, cfg_path);
    if (!sim_demo) cfg.bus_mode = BUS_MODE_PASSIVE_KCAN;
    else if (cfg.bus_mode == BUS_MODE_PASSIVE_KCAN) {
        /* Demo mode defaults to hybrid UDS so IAT displays in simulators unless overridden */
        cfg.bus_mode = BUS_MODE_HYBRID_UDS;
    }

    e84_shm_chan_t shm;
    e84_ctrl_chan_t ctrl;
    if (!e84_shm_create_writer(&shm, shm_path, source_tag)) {
        fprintf(stderr, "[e84_telemetry_d] FATAL: failed to create shm writer %s\n", shm_path);
        return 1;
    }
    if (e84_deployment_stopped(disabled_flag, cfg_path)) {
        e84_shm_close(&shm);
        return 2;
    }
    if (!e84_ctrl_create_owner(&ctrl, ctrl_path)) {
        fprintf(stderr, "[e84_telemetry_d] FATAL: failed to create ctrl mailbox %s\n", ctrl_path);
        e84_shm_close(&shm);
        return 1;
    }

    if (pid_file) {
        /* Informational only. The writer lock and readiness check do not trust this file. */
        (void)unlink(pid_file);
        int fd = open(pid_file, O_WRONLY | O_CREAT | O_EXCL, 0644);
        FILE *pf = fd < 0 ? NULL : fdopen(fd, "w");
        if (!pf) {
            perror("[e84_telemetry_d] PID file");
            if (fd >= 0) close(fd);
        } else {
            fprintf(pf, "%u\n", (unsigned)getpid());
            if (fclose(pf) != 0) perror("[e84_telemetry_d] PID file");
        }
    }

    telemetry_snapshot_t snap = {0};
    uint32_t kcan_rx = 0u, uds_ok = 0u, uds_err = 0u, uds_blocked = 0u;
#ifdef __QNXNTO__
    int hmi_fd = -1;
    e84_hmi_cache_t cache = {0};
    if (hmi_pid) {
        char path[48];
        snprintf(path, sizeof(path), "/proc/%ld/as", (long)hmi_pid);
        bound_proc_io();
        hmi_fd = open(path, O_RDONLY);
        if (hmi_fd >= 0 && !e84_hmi_build72(read_hmi, &hmi_fd)) {
            close(hmi_fd);
            hmi_fd = -1;
        }
        fprintf(stderr, "[e84_telemetry_d] Build 72 HMI cache %s\n",
                hmi_fd >= 0 ? "attached read-only" : "unavailable");
    }
#endif
#ifdef E84_ENABLE_SIM
    telemetry_pool_t pool;
    f1_collector_t col;
    if (sim_demo) {
        cic_bus_init();
        f1_collector_init(&col, &pool);
        f1_collector_set_bus_mode(&col, cfg.bus_mode);
    }
    uint64_t t0 = cic_sys_now_ms();
#endif
    uint32_t tick = 0u;
    while (!g_stop && (max_frames == 0u || tick < max_frames)) {
        if (e84_deployment_stopped(disabled_flag, cfg_path)) break;
#ifdef __QNXNTO__
        if (hmi_pid) {
            if (hmi_fd < 0) break;
            if (kill(hmi_pid, 0) != 0) break;
            bool reset_gmax;
            (void)e84_ctrl_poll(&ctrl, &reset_gmax, NULL, NULL);
            uint64_t now = e84_mono_ms();
            source_tag = e84_hmi_cache_sample(&cache, read_hmi, &hmi_fd, &cfg, now, reset_gmax, &snap)
                       ? E84_SRC_HMI_CACHE : E84_SRC_UNAVAILABLE;
            e84_shm_publish_source(&shm, &snap, e84_mono_ms_lo(), cfg.bus_mode, source_tag);
        } else
#endif
        {
#ifdef E84_ENABLE_SIM
            if (sim_demo) {
                uint64_t now = cic_sys_now_ms();
                bool req_gmax, req_bus;
                bus_mode_t req_mode = cfg.bus_mode;
                (void)e84_ctrl_poll(&ctrl, &req_gmax, &req_bus, &req_mode);
                if (req_gmax) f1_collector_request_gmax_reset(&col);
                if (req_bus) {
                    cfg.bus_mode = req_mode;
                    f1_collector_set_bus_mode(&col, req_mode);
                }
                inject_sim_demo(tick, now, (double)(now - t0) / 1000.0);
                f1_collector_step(&col, &cfg, &pool, now);
                mem_pool_read_snapshot(&pool, &snap);
                kcan_rx = (uint32_t)col.kcan_rx_count;
                uds_ok = (uint32_t)col.uds_ok_count;
                uds_err = (uint32_t)col.uds_err_count;
                uds_blocked = (uint32_t)col.uds_blocked_count;
            }
#endif
            e84_shm_publish(&shm, &snap, e84_mono_ms_lo(), (uint32_t)cfg.bus_mode,
                            kcan_rx, uds_ok, uds_err, uds_blocked, 0u);
        }
        if (tick == 0u) {
            printf("[e84_telemetry_d] READY pid=%u shm=%s ctrl=%s mode=%s src=%s\n",
                   (unsigned)getpid(), shm_path, ctrl_path,
                   cfg.bus_mode == BUS_MODE_HYBRID_UDS ? "hybrid_uds" : "passive_kcan",
                   sim_demo ? "SIM_DEMO" : source_tag == E84_SRC_HMI_CACHE ? "HMI_CACHE" : "UNAVAILABLE");
            fflush(stdout);
        }
        tick++;
        sleep_ms(period_ms);
    }

    if (pid_file) unlink(pid_file);
#ifdef __QNXNTO__
    if (hmi_fd >= 0) close(hmi_fd);
#endif
#ifdef E84_ENABLE_SIM
    if (sim_demo) cic_bus_shutdown();
#endif
    e84_ctrl_close(&ctrl);
    e84_shm_close(&shm);
    fprintf(stdout, "[e84_telemetry_d] EXIT clean ticks=%u seq=%u\n", tick, shm.last_seq);
    return 0;
}
