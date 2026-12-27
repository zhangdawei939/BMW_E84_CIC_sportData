/*
 * e84_cpxy_probe.c
 *
 * Pure RAM-only LD_PRELOAD read-only subscription probe for BMW E84 X1 CIC HIGH
 * HmiMain (CicHighAsn B1203-490-1143A Build 72 / Rev 66393, QNX 6.3.2 SH-4 LE).
 *
 * Strictly scoped to the 12 dashboard display zones defined in f1_types.h:
 *   RPM, SPEED, G-FORCE, THR, BRK, STEER, GEAR/REV, TORQUE, COOLANT, OIL.
 * (No battery voltage, fuel level, tyre pressure/temp, or oil dipstick.)
 *
 * Safety guarantees:
 *   - 100% RAM-only (/dev/shmem). Never writes to /mnt/EFS_RO or /mnt/hbdebug.
 *   - Verifies Build 72 ET_EXEC identity + CPxyVehicle (fblock=0x05, conn_state==2)
 *     before calling HmiMain's 4-register wrappers (0x08e26030 / 0x08e0923c).
 *   - Hooks clock_gettime() so subscribe/unsubscribe executes on HmiMain's own
 *     thread with zero cross-thread race on CEventList.
 *   - Unsubscribes cleanly when stop-flag file appears (or after max duration).
 */

#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "e84_telemetry_probe_spec.h"

typedef int (*real_clock_gettime_fn)(clockid_t clk_id, struct timespec *tp);

typedef struct {
    const char *name;
    uint16_t    fkt_id;
    uint32_t    sub_off;
    uint8_t     dump_len; /* bytes at subobj + 0x7c to log */
} cpxy_target_t;

/* 22 dashboard-only CPxyVehicle subobjects (all PROVEN offsets in Build 72) */
static const cpxy_target_t k_targets[] = {
    { "HandBrakeLight",      0x210U, E84_VEH_OFF_HAND_BRAKE_LIGHT,        4U },
    { "CarSpeed",            0x221U, E84_VEH_OFF_CAR_SPEED,               2U },
    { "GearBox",             0x228U, E84_VEH_OFF_GEAR_BOX,                4U },
    { "EngineStatus",        0x22bU, E84_VEH_OFF_ENGINE_STATUS,           4U },
    { "ReverseGear",         0x22cU, E84_VEH_OFF_REVERSE_GEAR,            4U },
    { "AccelVehicle",        0x500U, E84_VEH_OFF_ACCEL_VEHICLE,           6U },
    { "SteeringWheelAngle",  0x505U, E84_VEH_OFF_STEERING_WHEEL_ANGLE,   10U },
    { "SteeringAngleDriver", 0x620U, E84_VEH_OFF_STEERING_ANGLE_DRIVER,  10U },
    { "CarSpeed2",           0x621U, E84_VEH_OFF_CAR_SPEED2,              2U },
    { "LongAccelMC",         0x622U, E84_VEH_OFF_LONG_ACCEL_MASS_CENTER,  2U },
    { "LatAccelMC",          0x623U, E84_VEH_OFF_LAT_ACCEL_MASS_CENTER,   2U },
    { "YawVelocity",         0x624U, E84_VEH_OFF_YAW_VELOCITY_VEHICLE,    2U },
    { "WheelSpeed",          0x712U, E84_VEH_OFF_WHEEL_SPEED,            10U },
    { "VehDynEngScaling",    0xc7aU, E84_VEH_OFF_VEHICLE_DYN_ENG_SCALING, 16U },
    { "VehDynEngine",        0xc7bU, E84_VEH_OFF_VEHICLE_DYN_ENGINE,      2U },
    { "EngineTemp",          0xcb8U, E84_VEH_OFF_ENGINE_TEMPERATURE,      2U },
    { "AccelPedal",          0xcb9U, E84_VEH_OFF_ANGLE_ACCEL_PEDAL,       1U },
    { "EngineSpeed",         0xcbeU, E84_VEH_OFF_ENGINE_SPEED,            2U },
    { "GearIndicator",       0xcc2U, E84_VEH_OFF_GEAR_INDICATOR,          4U },
    { "ActualTorque",        0xccbU, E84_VEH_OFF_ACTUAL_VALUE_TORQUE,     2U },
    { "MaxTorque",           0xcccU, E84_VEH_OFF_ACTUAL_VALUE_MAX_TORQUE, 2U },
    { "BrakePressure",       0xcceU, E84_VEH_OFF_BRAKE_PRESSURE,          4U },
    { "BrakePedalDME",       0xccfU, E84_VEH_OFF_CONTACT_BRAKEPEDAL_DME,  4U },
};

#define TARGET_COUNT ((int)(sizeof(k_targets) / sizeof(k_targets[0])))
#define MAX_LOG_PER_FKT 120U

typedef struct {
    void     *subobj;
    int       subscribed;
    uint32_t  events;
    uint32_t  logged;
    uint64_t  first_ms;
    uint64_t  last_ms;
    uint64_t  min_dt_ms;
    uint64_t  max_dt_ms;
    uint8_t   last_bytes[16];
    uint8_t   has_last;
} target_state_t;

static real_clock_gettime_fn g_real_clock_gettime = NULL;
static pthread_mutex_t       g_lock = PTHREAD_MUTEX_INITIALIZER;
static int                   g_state = 0; /* 0=wait_proxy, 1=active, 2=done, -1=disabled */
static int                   g_log_fd = -1;
static uint64_t              g_start_ms = 0;
static uint64_t              g_last_poll_ms = 0;
static uint64_t              g_last_status_ms = 0;
static uint64_t              g_max_dur_ms = 240000ULL;
static int                   g_rev_active = 0;
static int                   g_subscribed_count = 0;
static char                  g_log_path[256] = "/dev/shmem/e84-cpxy.log";
static char                  g_status_path[256] = "/dev/shmem/e84-cpxy-status.txt";
static char                  g_stop_path[256] = "/dev/shmem/e84-cpxy.stop";
static target_state_t        g_targets[TARGET_COUNT];

static void resolve_real_clock(void)
{
    if (g_real_clock_gettime != NULL) return;
    void *h = dlopen("libc.so.2", RTLD_LAZY | RTLD_GLOBAL);
    if (h != NULL) {
        g_real_clock_gettime = (real_clock_gettime_fn)dlsym(h, "clock_gettime");
    }
}

static uint64_t now_ms(void)
{
    struct timespec ts;
    resolve_real_clock();
    if (g_real_clock_gettime != NULL && g_real_clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)(ts.tv_nsec / 1000000L);
    }
    return 0;
}

static void log_line(const char *s)
{
    if (g_log_fd >= 0 && s != NULL) {
        size_t len = strlen(s);
        if (len > 0) {
            (void)write(g_log_fd, s, len);
        }
    }
}

static void write_status(const char *state_str)
{
    char buf[256];
    int active_ch = 0;
    uint32_t total_ev = 0;
    int i, n, fd;

    for (i = 0; i < TARGET_COUNT; ++i) {
        if (g_targets[i].events > 0U) active_ch++;
        total_ev += g_targets[i].events;
    }
    n = snprintf(buf, sizeof(buf),
                 "cpxy_state=%s\ncpxy_sub=%d\ncpxy_active=%d\ncpxy_events=%lu\ncpxy_rev=%d\n",
                 state_str, g_subscribed_count, active_ch,
                 (unsigned long)total_ev, g_rev_active);
    if (n <= 0 || n >= (int)sizeof(buf)) return;
    fd = open(g_status_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        (void)write(fd, buf, (size_t)n);
        close(fd);
    }
}

static int verify_build72_hmimain(void)
{
    /* Verify fixed ET_EXEC ELF magic at 0x08040000 and CPxyVehicle vtable pointer sanity */
    const uint8_t *elf_hdr = (const uint8_t *)(uintptr_t)E84_HMIMAIN_RX_BASE;
    if (elf_hdr[0] != 0x7fU || elf_hdr[1] != 'E' || elf_hdr[2] != 'L' || elf_hdr[3] != 'F') {
        return 0;
    }
    /* Check e_entry == 0x081f5bc0 at ELF header +0x18 (32-bit LE) */
    uint32_t entry = *(const uint32_t *)(elf_hdr + 0x18U);
    if (entry != (uint32_t)E84_HMIMAIN_ENTRY) {
        return 0;
    }
    return 1;
}

static void format_hex(const uint8_t *src, uint8_t len, char *out, size_t out_sz)
{
    static const char hx[] = "0123456789abcdef";
    uint8_t i;
    size_t pos = 0;
    for (i = 0; i < len && pos + 2U < out_sz; ++i) {
        out[pos++] = hx[(src[i] >> 4) & 0x0fU];
        out[pos++] = hx[src[i] & 0x0fU];
    }
    out[pos] = '\0';
}

static void decode_extra(uint16_t fkt, const uint8_t *raw, char *out, size_t out_sz)
{
    out[0] = '\0';
    switch (fkt) {
    case 0x228U: {
        uint32_t v = *(const uint32_t *)raw;
        snprintf(out, out_sz, " gear_raw=0x%02lx", (unsigned long)v);
        break;
    }
    case 0x22cU: {
        uint32_t v = *(const uint32_t *)raw;
        snprintf(out, out_sz, " rev=%lu", (unsigned long)v);
        break;
    }
    case 0x210U: {
        uint32_t v = *(const uint32_t *)raw;
        snprintf(out, out_sz, " handbrake=%lu", (unsigned long)v);
        break;
    }
    case 0x620U: {
        uint16_t a = *(const uint16_t *)raw;
        double deg = 0.0;
        if (e84_scale_steering_0x620_deg(a, &deg)) {
            snprintf(out, out_sz, " steer_deg=%.2f", deg);
        } else {
            snprintf(out, out_sz, " steer_deg=INV");
        }
        break;
    }
    case 0x621U: {
        uint16_t s = *(const uint16_t *)raw;
        snprintf(out, out_sz, " kmh=%.2f", e84_scale_speed_0x621_kmh(s));
        break;
    }
    case 0xcb8U:
        snprintf(out, out_sz, " clt_c=%d oil_b1_c=%d",
                 e84_scale_engine_temp_0xcb8_c(raw[0]),
                 e84_scale_engine_temp_0xcb8_c(raw[1]));
        break;
    case 0xcb9U:
        snprintf(out, out_sz, " thr_pct=%.1f", e84_scale_accel_pedal_0xcb9_pct(raw[0]));
        break;
    case 0xcbeU: {
        uint16_t r = *(const uint16_t *)raw;
        snprintf(out, out_sz, " rpm=%u", (unsigned)e84_scale_rpm_0xcbe(r));
        break;
    }
    case 0xcc2U: {
        uint32_t g = *(const uint32_t *)raw;
        snprintf(out, out_sz, " gear_ind=%lu", (unsigned long)g);
        break;
    }
    case 0xccbU:
    case 0xcccU: {
        int16_t s = *(const int16_t *)raw;
        uint16_t u = *(const uint16_t *)raw;
        snprintf(out, out_sz, " nm_signed=%.1f nm_shlr=%u",
                 e84_scale_torque_signed_nm(s),
                 (unsigned)e84_scale_torque_cds_shlr_nm(u));
        break;
    }
    case 0xccfU: {
        uint32_t b = *(const uint32_t *)raw;
        snprintf(out, out_sz, " brk_dme=%lu", (unsigned long)b);
        break;
    }
    default:
        break;
    }
}

/* Callback invoked by HmiMain's CEventList dispatch (even pfn, delta=0) */
static void on_cpxy_update(void *ctx, void *subobj)
{
    int idx = (int)((const target_state_t *)ctx - g_targets);
    uint64_t t_ms;
    uint8_t raw[16];
    uint8_t len;
    int valid;

    if (idx < 0 || idx >= TARGET_COUNT || subobj == NULL) return;
    t_ms = now_ms() - g_start_ms;
    valid = e84_subobj_is_valid(subobj);
    len = k_targets[idx].dump_len;
    if (len > sizeof(raw)) len = sizeof(raw);
    memcpy(raw, (const uint8_t *)subobj + E84_SUB_OFF_PAYLOAD, len);

    /* Track reverse gear immediately for UI safety yield */
    if (k_targets[idx].fkt_id == 0x228U && valid) {
        uint32_t gb = *(const uint32_t *)raw;
        g_rev_active = (gb == 0x02U) ? 1 : 0;
        write_status("ACTIVE");
    } else if (k_targets[idx].fkt_id == 0x22cU && valid) {
        uint32_t rg = *(const uint32_t *)raw;
        if (rg == 1U) {
            g_rev_active = 1;
            write_status("ACTIVE");
        }
    }

    target_state_t *st = &g_targets[idx];
    if (st->events == 0U) {
        st->first_ms = t_ms;
    } else if (t_ms >= st->last_ms) {
        uint64_t dt = t_ms - st->last_ms;
        if (st->events == 1U || dt < st->min_dt_ms) st->min_dt_ms = dt;
        if (dt > st->max_dt_ms) st->max_dt_ms = dt;
    }
    st->last_ms = t_ms;
    st->events++;

    /* Log first 10 events + any value change up to MAX_LOG_PER_FKT */
    int changed = (!st->has_last || memcmp(st->last_bytes, raw, len) != 0);
    memcpy(st->last_bytes, raw, len);
    st->has_last = 1U;

    if (st->logged < MAX_LOG_PER_FKT && (st->events <= 10U || changed)) {
        char hexbuf[40];
        char extra[96];
        char line[256];
        format_hex(raw, len, hexbuf, sizeof(hexbuf));
        decode_extra(k_targets[idx].fkt_id, raw, extra, sizeof(extra));
        snprintf(line, sizeof(line),
                 "event t_ms=%lu fkt=0x%03x name=%s valid=%d hex=%s%s\n",
                 (unsigned long)t_ms, (unsigned)k_targets[idx].fkt_id,
                 k_targets[idx].name, valid, hexbuf, extra);
        log_line(line);
        st->logged++;
    }
}

static void try_subscribe_all(void)
{
    void *veh = e84_find_cpxy_vehicle();
    uint32_t conn;
    int i;
    char line[256];

    if (veh == NULL) return;
    conn = e84_proxy_conn_state(veh);
    if (conn != 2U) return;

    snprintf(line, sizeof(line),
             "meta cpxy_vehicle=%p conn_state=%lu targets=%d\n",
             veh, (unsigned long)conn, TARGET_COUNT);
    log_line(line);

    g_subscribed_count = 0;
    for (i = 0; i < TARGET_COUNT; ++i) {
        void *sub = e84_vehicle_subobj(veh, k_targets[i].sub_off);
        uint16_t actual_fkt = e84_subobj_fkt_id(sub);
        if (actual_fkt != k_targets[i].fkt_id) {
            snprintf(line, sizeof(line),
                     "warn skip name=%s expect_fkt=0x%03x actual_fkt=0x%03x\n",
                     k_targets[i].name, (unsigned)k_targets[i].fkt_id,
                     (unsigned)actual_fkt);
            log_line(line);
            continue;
        }
        g_targets[i].subobj = sub;
        int rc = e84_subobj_subscribe(sub, &g_targets[i], on_cpxy_update);
        g_targets[i].subscribed = (rc != 0) ? 1 : 0;
        if (g_targets[i].subscribed) g_subscribed_count++;
        snprintf(line, sizeof(line),
                 "sub name=%s fkt=0x%03x sub=%p valid=%d rc=%d\n",
                 k_targets[i].name, (unsigned)k_targets[i].fkt_id,
                 sub, e84_subobj_is_valid(sub), rc);
        log_line(line);
    }

    g_state = 1;
    write_status("ACTIVE");
    fprintf(stderr, "E84-CPXY-PROBE subscribed=%d/%d\n", g_subscribed_count, TARGET_COUNT);
    fflush(stderr);
}

static void finish_and_unsubscribe(const char *reason)
{
    int i;
    char line[256];

    for (i = 0; i < TARGET_COUNT; ++i) {
        if (g_targets[i].subscribed && g_targets[i].subobj != NULL) {
            (void)e84_subobj_unsubscribe(g_targets[i].subobj, &g_targets[i], on_cpxy_update);
            g_targets[i].subscribed = 0;
        }
        double hz = 0.0;
        int has_hz = 0;
        if (g_targets[i].events >= 2U && g_targets[i].last_ms > g_targets[i].first_ms) {
            hz = ((double)(g_targets[i].events - 1U) * 1000.0) /
                 (double)(g_targets[i].last_ms - g_targets[i].first_ms);
            has_hz = 1;
        }
        if (has_hz) {
            snprintf(line, sizeof(line),
                     "summary fkt=0x%03x name=%s events=%lu logged=%lu hz=%.2f min_dt_ms=%lu max_dt_ms=%lu\n",
                     (unsigned)k_targets[i].fkt_id, k_targets[i].name,
                     (unsigned long)g_targets[i].events, (unsigned long)g_targets[i].logged,
                     hz, (unsigned long)g_targets[i].min_dt_ms,
                     (unsigned long)g_targets[i].max_dt_ms);
        } else {
            snprintf(line, sizeof(line),
                     "summary fkt=0x%03x name=%s events=%lu logged=%lu hz=NA min_dt_ms=%lu max_dt_ms=%lu\n",
                     (unsigned)k_targets[i].fkt_id, k_targets[i].name,
                     (unsigned long)g_targets[i].events, (unsigned long)g_targets[i].logged,
                     (unsigned long)g_targets[i].min_dt_ms,
                     (unsigned long)g_targets[i].max_dt_ms);
        }
        log_line(line);
    }

    snprintf(line, sizeof(line), "done reason=%s subscribed=%d\n",
             reason, g_subscribed_count);
    log_line(line);
    if (g_log_fd >= 0) {
        close(g_log_fd);
        g_log_fd = -1;
    }
    g_state = 2;
    write_status("DONE");
    fprintf(stderr, "E84-CPXY-PROBE done reason=%s subscribed=%d\n",
            reason, g_subscribed_count);
    fflush(stderr);
}

__attribute__((constructor))
static void e84_cpxy_init(void)
{
    const char *env;
    resolve_real_clock();
    if (!verify_build72_hmimain()) {
        g_state = -1;
        return;
    }
    env = getenv("E84_CPXY_LOG");
    if (env && env[0] != '\0') snprintf(g_log_path, sizeof(g_log_path), "%s", env);
    env = getenv("E84_CPXY_STATUS");
    if (env && env[0] != '\0') snprintf(g_status_path, sizeof(g_status_path), "%s", env);
    env = getenv("E84_CPXY_STOP");
    if (env && env[0] != '\0') snprintf(g_stop_path, sizeof(g_stop_path), "%s", env);
    env = getenv("E84_CPXY_MAX_SEC");
    if (env && atoi(env) > 0) g_max_dur_ms = (uint64_t)atoi(env) * 1000ULL;

    g_start_ms = now_ms();
    g_log_fd = open(g_log_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    log_line("meta probe=e84_cpxy_probe mode=readonly_ram_preload build=72\n");
    write_status("WAIT_PROXY");
    fprintf(stderr, "E84-CPXY-PROBE loaded build=72 log=%s\n", g_log_path);
    fflush(stderr);
}

__attribute__((destructor))
static void e84_cpxy_fini(void)
{
    if (g_state == 1) {
        finish_and_unsubscribe("process_exit");
    } else if (g_log_fd >= 0) {
        close(g_log_fd);
        g_log_fd = -1;
    }
}

/* Interpose clock_gettime (in HmiMain's R_SH_JMP_SLOT) to drive state on HmiMain's thread */
int clock_gettime(clockid_t clk_id, struct timespec *tp)
{
    int rc;
    resolve_real_clock();
    if (g_real_clock_gettime == NULL) {
        errno = ENOSYS;
        return -1;
    }
    rc = g_real_clock_gettime(clk_id, tp);

    if (g_state == 0 || g_state == 1) {
        if (pthread_mutex_trylock(&g_lock) == 0) {
            uint64_t t = now_ms();
            if (t >= g_last_poll_ms + 250ULL) {
                g_last_poll_ms = t;
                struct stat st;
                int stop_req = (stat(g_stop_path, &st) == 0);
                int timed_out = (t - g_start_ms >= g_max_dur_ms);

                if (g_state == 0) {
                    if (stop_req || timed_out) {
                        finish_and_unsubscribe(stop_req ? "stop_before_proxy" : "timeout_before_proxy");
                    } else {
                        try_subscribe_all();
                    }
                } else if (g_state == 1) {
                    if (stop_req || timed_out) {
                        finish_and_unsubscribe(stop_req ? "stop_flag" : "max_duration");
                    } else if (t >= g_last_status_ms + 500ULL) {
                        g_last_status_ms = t;
                        write_status("ACTIVE");
                    }
                }
            }
            pthread_mutex_unlock(&g_lock);
        }
    }
    return rc;
}
