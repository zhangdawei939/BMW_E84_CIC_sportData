/* Published under cfw_lock. Diagnostic state stays separate from the UI overlay. */
#define PASSIVE_G_TRAIL_MAX 24u

static struct {
    uint32_t gear_ms, wheel_ms, g_ms, g_trail_ms, g_seq;
    unsigned raw;
    int wheel_x10;
    int16_t g_lon_mg, g_lat_mg;
    uint8_t g_valid;
    int16_t g_trail_lon[PASSIVE_G_TRAIL_MAX];
    int16_t g_trail_lat[PASSIVE_G_TRAIL_MAX];
    uint8_t g_trail_cnt;
} passive_data;

static void passive_reset(void) {
    uint32_t next_seq = passive_data.g_seq + 1u;
    memset(&passive_data, 0, sizeof(passive_data));
    passive_data.wheel_x10 = -1;
    passive_data.g_seq = next_seq;
}

static bool gforce_fresh(uint32_t now) {
    return passive_data.g_valid != 0u && (now - passive_data.g_ms) <= 600u;
}

/* 0x500 CAccelerationVehicle: 12-bit signed * 0.025 m/s^2 -> mg (0.001 g).
 * 0.025 / 9.80665 * 1000 = 2.54929 ≈ 2610 / 1024 (error < 0.02%, pure int). */
static int16_t accel_0x500_to_mg(uint16_t raw) {
    int32_t s = (int32_t)((raw + 2048u) & 0x0FFFu) - 2048;
    return (int16_t)((s * 2610 + (s >= 0 ? 512 : -512)) / 1024);
}

static void passive_push_g_sample(uint32_t now, int16_t lon_mg, int16_t lat_mg) {
    bool changed = (passive_data.g_valid == 0u) ||
                   (lon_mg != passive_data.g_lon_mg) ||
                   (lat_mg != passive_data.g_lat_mg);
    passive_data.g_lon_mg = lon_mg;
    passive_data.g_lat_mg = lat_mg;
    passive_data.g_valid = 1u;
    passive_data.g_ms = now;
    if (changed || passive_data.g_trail_cnt == 0u || (now - passive_data.g_trail_ms) >= 160u) {
        if (passive_data.g_trail_cnt < PASSIVE_G_TRAIL_MAX) {
            passive_data.g_trail_lon[passive_data.g_trail_cnt] = lon_mg;
            passive_data.g_trail_lat[passive_data.g_trail_cnt] = lat_mg;
            passive_data.g_trail_cnt++;
        } else {
            memmove(passive_data.g_trail_lon, passive_data.g_trail_lon + 1, (PASSIVE_G_TRAIL_MAX - 1u) * sizeof(int16_t));
            memmove(passive_data.g_trail_lat, passive_data.g_trail_lat + 1, (PASSIVE_G_TRAIL_MAX - 1u) * sizeof(int16_t));
            passive_data.g_trail_lon[PASSIVE_G_TRAIL_MAX - 1u] = lon_mg;
            passive_data.g_trail_lat[PASSIVE_G_TRAIL_MAX - 1u] = lat_mg;
        }
        passive_data.g_trail_ms = now;
        passive_data.g_seq++;
    }
}

static bool gear_fresh(uint32_t now) {
    unsigned r = passive_data.raw;
    return now - passive_data.gear_ms <= 250u &&
           ((r >= 1 && r <= 3) || (r >= 5 && r <= 12));
}

static void overlay_gear(telemetry_snapshot_t *s, uint32_t now) {
    if (!gear_fresh(now)) return;
    unsigned r = passive_data.raw;
    s->gear_mode = r == 1 ? GEAR_N : r == 2 ? GEAR_R : r == 3 ? GEAR_P : GEAR_D;
    s->gear_num = r >= 5 ? r - 4 : 0;
    s->gear_updated_ms = passive_data.gear_ms;
    s->gear_valid = true;
}

/* Three trailing 100 ms intervals. Device time avoids host scheduling jitter.
 * Unsigned subtraction handles both counter and timestamp rollover. */
typedef struct { uint32_t ms; uint16_t left, right; } wheel_point;
typedef struct { wheel_point p[3]; unsigned used, head; } wheel_window;
static int wheel_sample(wheel_window *w, const uint8_t *buf) {
    wheel_point next;
    memcpy(&next.ms, buf, 4);
    memcpy(&next.left, buf + 6, 2);
    memcpy(&next.right, buf + 10, 2);
    if (buf[4] || buf[5] || buf[8] || buf[9]) {
        w->used = 0;
        return -1;
    }
    wheel_point prev = w->p[w->head];
    w->p[w->head] = next;
    w->head = (w->head + 1) % 3;
    if (w->used < 3) { ++w->used; return -1; }
    uint32_t dt = next.ms - prev.ms;
    unsigned l = (uint16_t)(next.left - prev.left);
    unsigned r = (uint16_t)(next.right - prev.right);
    if (dt < 230 || dt > 370 || l > 1500 || r > 1500) return -1;
    return (int)(((l + r) * 7425u + 10u * dt) / (20u * dt));
}

static int32_t display_speed(uint32_t now) {
    int v = passive_data.wheel_x10;
    /* Require recent corroboration. Keep CFW in charge at parking speeds. */
    if (!g_live.speed_valid || g_target_spd < 50 || v < 30 ||
        now - (uint32_t)g_live.speed_updated_ms > 1300 ||
        now - passive_data.wheel_ms > 300 ||
        v > g_target_spd + 100 || v < g_target_spd - 100)
        return g_target_spd;
    return v;
}

#if defined(__QNXNTO__) && !defined(SPORT_INPUT_TEST)
#include "sport_qnx.h"
static pthread_t reader;
static bool running, stopping;

static unsigned read_gear(int fd, uint32_t obj) {
    uint32_t sub[32];
    if (!hmi_as_read(fd, obj + E84_VEH_OFF_GEAR_BOX, sub, sizeof(sub)) ||
        sub[0] != 0x09239008u || (sub[E84_SUB_OFF_FKT_ID / 4] & 65535u) != 0x228 ||
        sub[E84_SUB_OFF_VALID / 4] != 1) return 0;
    return sub[E84_SUB_OFF_PAYLOAD / 4];
}

static bool read_accel(int fd, uint32_t obj, int16_t *out_lon_mg, int16_t *out_lat_mg) {
    uint8_t sub[E84_SUB_OFF_PAYLOAD + 6u];
    uint32_t vt = 0u, valid = 0u;
    uint16_t id = 0u, r1 = 0u, r2 = 0u;
    if (!hmi_as_read(fd, obj + E84_VEH_OFF_ACCEL_VEHICLE, sub, sizeof(sub))) return false;
    memcpy(&vt, sub + E84_SUB_OFF_VTABLE, 4u);
    memcpy(&id, sub + E84_SUB_OFF_FKT_ID, 2u);
    memcpy(&valid, sub + E84_SUB_OFF_VALID, 4u);
    if (vt != 0x09238ab8u || id != 0x500u || valid != 1u) return false;
    memcpy(&r1, sub + E84_SUB_OFF_PAYLOAD + 2u, 2u);
    memcpy(&r2, sub + E84_SUB_OFF_PAYLOAD + 4u, 2u);
    *out_lon_mg = accel_0x500_to_mg(r1);
    *out_lat_mg = accel_0x500_to_mg(r2);
    return true;
}

static void *read_passive(void *arg) {
    (void)arg;
    int fd = -1, wheel = -1;
    uint32_t obj = 0, retry = 0, wretry = 0;
    unsigned empty_streak = 0u;
    bool tried = false, wtried = false, active = false;
    wheel_window win = {0};
    for (;;) {
        cfw_lock();
        bool stop = stopping, visible = g_visible;
        cfw_unlock();
        if (stop) break;
        if (!visible) {
            if (wheel >= 0) { close(wheel); wheel = -1; }
            wtried = false;
            win.used = 0;
            cfw_sleep_ms(80);
            continue;
        }
        uint32_t now = cfw_time_ms();
        if (fd < 0 && (!tried || now - retry >= 5000)) {
            tried = true;
            retry = now;
            long pid = discover_hmi_pid();
            if (pid > 0) fd = hmi_as_open(pid);
            if (fd >= 0 && hmi_is_build72(fd))
                obj = find_vehicle_in_proxies(fd, true, NULL);
            if (!obj && fd >= 0) { close(fd); fd = -1; }
            cfw_log("sport: Build72 pid=%ld connected=%d", pid, obj != 0);
        }
        unsigned raw = 0;
        bool g_ok = false;
        int16_t lon_mg = 0, lat_mg = 0;
        if (fd >= 0) {
            uint32_t st = 0u;
            if (!is_vehicle_obj(fd, obj, &st) || st != 2u) {
                close(fd); fd = -1; obj = 0; retry = now; empty_streak = 0u;
            } else {
                raw = read_gear(fd, obj);
                g_ok = read_accel(fd, obj, &lon_mg, &lat_mg);
                if (!raw && !g_ok) {
                    if (++empty_streak >= 25u) {
                        close(fd); fd = -1; obj = 0; retry = now; empty_streak = 0u;
                    }
                } else {
                    empty_streak = 0u;
                }
            }
        }
        uint32_t t_now = cfw_time_ms();
        cfw_lock();
        if (!visible || !g_visible) {
            passive_data.raw = 0u;
            passive_data.g_valid = 0u;
            passive_data.g_trail_cnt = 0u;
            passive_data.g_seq++;
        } else {
            if (raw != 0u) {
                passive_data.raw = raw;
                passive_data.gear_ms = t_now;
            }
            if (g_ok) passive_push_g_sample(t_now, lon_mg, lat_mg);
        }
        bool good = gear_fresh(t_now);
        if (good) g_live.gear_valid = false; /* never resurrect an old diagnostic */
        cfw_unlock();
        if (good != active) {
            active = good;
            cfw_log("sport: gear source %s", good ? "0x228" : "diagnostic");
        }
        if (wheel < 0 && (!wtried || now - wretry >= 5000)) {
            wtried = true;
            wretry = now;
            bound_proc_io();
            wheel = open(E84_NDR_PATH_WHEEL_ALL, O_RDONLY | O_NONBLOCK);
            if (wheel >= FD_SETSIZE) { close(wheel); wheel = -1; }
            cfw_log("sport: wheel open=%d", wheel >= 0);
        }
        if (wheel >= 0) {
            fd_set set;
            FD_ZERO(&set);
            FD_SET(wheel, &set);
            struct timeval tv = {0, 0};
            int ready = select(wheel + 1, &set, NULL, NULL, &tv);
            if (ready != 0) {
                uint8_t b[20];
                bound_proc_io();
                int n = ready > 0 ? read(wheel, b, sizeof(b)) : -1;
                if (n != 20) {
                    close(wheel);
                    wheel = -1;
                    win.used = 0;
                    wretry = now;
                }
                int v = n == 20 ? wheel_sample(&win, b) : -1;
                cfw_lock();
                passive_data.wheel_x10 = g_visible ? v : -1;
                passive_data.wheel_ms = cfw_time_ms();
                cfw_unlock();
            }
        }
        cfw_sleep_ms(40);
    }
    if (fd >= 0) close(fd);
    if (wheel >= 0) close(wheel);
    return NULL;
}

static void passive_start(void) {
    resolve_qnx_helpers();
    stopping = false;
    running = g_fn_pthread_join && g_fn_timer_timeout &&
              pthread_create(&reader, NULL, read_passive, NULL) == 0;
    if (!running) cfw_log("sport: passive unavailable, diagnostic fallback");
}
static void passive_stop(void) {
    cfw_lock();
    stopping = true;
    cfw_unlock();
    if (running) g_fn_pthread_join(reader, NULL);
    cfw_lock();
    passive_reset();
    cfw_unlock();
}
#else
static void passive_start(void) {}
static void passive_stop(void) {}
#endif
