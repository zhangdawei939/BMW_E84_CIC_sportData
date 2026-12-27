/*
 * e84_ndr_probe.c
 *
 * 100% read-only POSIX telemetry probe for BMW E84 CIC (QNX 6.3.2 SH-4 LE).
 * Reads /dev/ndr/name/sensor/<node> with O_RDONLY | O_NONBLOCK + select() + read(),
 * decodes samples via e84_telemetry_probe_spec.h, logs raw hex + decoded fields
 * + per-channel read cadence to stdout, and prints stationary test cues to stderr.
 *
 * Never opens /dev/ipc/ioc/ch4, never writes to any device node, and never
 * issues custom devctl or diagnostic write commands.
 */

#define _POSIX_C_SOURCE 200112L
#define E84_PROBE_WITH_POSIX

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "../../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h"

#define MAX_LOG_SAMPLES_VERBOSE 50U
#define LOG_SAMPLE_DECIMATE     10U
#define MAX_READ_BUF            64U

static volatile sig_atomic_t g_stop = 0;

static void on_signal(int sig) {
    (void)sig;
    g_stop = 1;
}

static uint64_t monotonic_ms(void) {
#if defined(CLOCK_MONOTONIC)
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)(ts.tv_nsec / 1000000L);
    }
#endif
    {
        struct timeval tv;
        if (gettimeofday(&tv, NULL) == 0) {
            return (uint64_t)tv.tv_sec * 1000ULL + (uint64_t)(tv.tv_usec / 1000L);
        }
    }
    return 0ULL;
}

typedef enum {
    SENSOR_GYRO = 0,
    SENSOR_WHEEL,
    SENSOR_REV,
    SENSOR_TEMP,
    SENSOR_ACCEL3D,
    SENSOR_COUNT
} sensor_kind_t;

typedef struct {
    sensor_kind_t kind;
    const char   *name;
    const char   *rel_path;
    uint32_t      ndr_id;
    size_t        expected_len;
    int           fd;
    int           open_errno;
    int           last_errno;
    int           eof_seen;
    uint32_t      samples;
    uint32_t      logged_samples;
    uint32_t      len_mismatch;
    uint64_t      total_bytes;
    uint64_t      first_ms;
    uint64_t      last_ms;
    uint64_t      min_dt_ms;
    uint64_t      max_dt_ms;
    uint8_t       last_raw[MAX_READ_BUF];
    size_t        last_raw_len;
} sensor_chan_t;

static void format_hex(const uint8_t *buf, size_t len, char *out, size_t out_sz) {
    static const char hex[] = "0123456789abcdef";
    size_t i, pos = 0;
    for (i = 0; i < len && pos + 2U < out_sz; ++i) {
        out[pos++] = hex[(buf[i] >> 4) & 0x0fU];
        out[pos++] = hex[buf[i] & 0x0fU];
    }
    out[pos] = '\0';
}

static void decode_sample(sensor_kind_t kind, const uint8_t *buf, size_t len,
                          char *out, size_t out_sz) {
    switch (kind) {
    case SENSOR_GYRO:
        if (len == sizeof(E84NdrGyroSample)) {
            E84NdrGyroSample s;
            memcpy(&s, buf, sizeof(s));
            snprintf(out, out_sz, "ts=%lu st=%u,%u cnt=%u rate=%lu",
                     (unsigned long)s.timestamp_ms, (unsigned)s.status_0,
                     (unsigned)s.status_1, (unsigned)s.raw_cnt,
                     (unsigned long)s.rate_counts);
            return;
        }
        break;
    case SENSOR_WHEEL:
        if (len == sizeof(E84NdrWheelAllSample)) {
            E84NdrWheelAllSample s;
            memcpy(&s, buf, sizeof(s));
            snprintf(out, out_sz,
                     "ts=%lu w0=%u:%u w1=%u:%u w2=%u:%u w3=%u:%u",
                     (unsigned long)s.timestamp_ms,
                     (unsigned)s.wheel[0].valid_flag, (unsigned)s.wheel[0].tick_count,
                     (unsigned)s.wheel[1].valid_flag, (unsigned)s.wheel[1].tick_count,
                     (unsigned)s.wheel[2].valid_flag, (unsigned)s.wheel[2].tick_count,
                     (unsigned)s.wheel[3].valid_flag, (unsigned)s.wheel[3].tick_count);
            return;
        }
        break;
    case SENSOR_REV:
        if (len == sizeof(E84NdrReverseSample)) {
            E84NdrReverseSample s;
            memcpy(&s, buf, sizeof(s));
            snprintf(out, out_sz, "ts=%lu st=%u,%u rev=%u",
                     (unsigned long)s.timestamp_ms, (unsigned)s.status_0,
                     (unsigned)s.status_1, (unsigned)s.rev_active);
            return;
        }
        break;
    case SENSOR_TEMP:
        if (len == sizeof(E84NdrTempSample)) {
            E84NdrTempSample s;
            memcpy(&s, buf, sizeof(s));
            snprintf(out, out_sz, "ts=%lu st=%u,%u temp_c=%d",
                     (unsigned long)s.timestamp_ms, (unsigned)s.status_0,
                     (unsigned)s.status_1, (int)s.temp_deg_c);
            return;
        }
        break;
    case SENSOR_ACCEL3D:
        if (len == sizeof(E84NdrAccel3DSample)) {
            E84NdrAccel3DSample s;
            memcpy(&s, buf, sizeof(s));
            snprintf(out, out_sz, "ts=%lu st=%u,%u cnt=%u x=%ld y=%ld z=%ld",
                     (unsigned long)s.timestamp_ms, (unsigned)s.status_0,
                     (unsigned)s.status_1, (unsigned)s.raw_cnt,
                     (long)s.accel_x_mg, (long)s.accel_y_mg, (long)s.accel_z_mg);
            return;
        }
        break;
    default:
        break;
    }
    snprintf(out, out_sz, "raw_only len=%lu", (unsigned long)len);
}

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s [-d seconds] [-r ndr_name_root] [-s status_file] [-L log_label] [-q]\n", prog);
}

static void write_status(const char *status_path, const char *state,
                         uint64_t elapsed_ms, uint64_t duration_ms,
                         int stage, int rev_active, int open_count,
                         int usable_count, const sensor_chan_t *chans,
                         const char *log_label) {
    char buf[512];
    int fd, n;
    if (!status_path || !*status_path) return;
    n = snprintf(buf, sizeof(buf),
                 "state=%s\nelapsed_ms=%lu\nduration_ms=%lu\nstage=%d\n"
                 "rev_active=%d\nopen_channels=%d\nusable_channels=%d\n"
                 "gyro_n=%lu\nwheel_n=%lu\nrev_n=%lu\ntemp_n=%lu\naccel_n=%lu\n"
                 "log_label=%s\n",
                 state, (unsigned long)elapsed_ms, (unsigned long)duration_ms,
                 stage, rev_active, open_count, usable_count,
                 (unsigned long)chans[SENSOR_GYRO].samples,
                 (unsigned long)chans[SENSOR_WHEEL].samples,
                 (unsigned long)chans[SENSOR_REV].samples,
                 (unsigned long)chans[SENSOR_TEMP].samples,
                 (unsigned long)chans[SENSOR_ACCEL3D].samples,
                 log_label ? log_label : "e84-passive-probe.log");
    if (n <= 0 || (size_t)n >= sizeof(buf)) return;
    fd = open(status_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        ssize_t w = write(fd, buf, (size_t)n);
        (void)w;
        close(fd);
    }
}

int main(int argc, char **argv) {
    int duration_sec = 60;
    const char *ndr_root = "/dev/ndr/name";
    const char *status_path = NULL;
    const char *log_label = "e84-passive-probe.log";
    int quiet = 0;
    int wait_if_empty = 0;
    int complete_count = 0;
    int opt;
    size_t i;
    int open_count = 0;
    int usable_count = 0;
    int io_failed = 0;
    int rev_active = 0;
    uint64_t start_ms, end_ms, duration_ms, last_status_ms = 0;
    int cue_stage = 0;

    sensor_chan_t chans[SENSOR_COUNT] = {
        { SENSOR_GYRO,    "gyro",    "sensor/Gyro/InternalGyro",
          E84_NDR_ID_GYRO_INTERNAL, E84_NDR_SIZE_GYRO,      -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0 },
        { SENSOR_WHEEL,   "wheel",   "sensor/WheelCounter/AllWheels",
          E84_NDR_ID_WHEEL_ALL,     E84_NDR_SIZE_WHEEL_ALL, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0 },
        { SENSOR_REV,     "rev",     "sensor/ReverseGear",
          E84_NDR_ID_REVERSE_GEAR,  E84_NDR_SIZE_REV,       -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0 },
        { SENSOR_TEMP,    "temp",    "sensor/Temperature",
          E84_NDR_ID_TEMPERATURE,   E84_NDR_SIZE_TEMP,      -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0 },
        { SENSOR_ACCEL3D, "accel3d", "sensor/Accelerometer/Internal3Daccelerometer",
          E84_NDR_ID_ACCEL_3D,      E84_NDR_SIZE_ACCEL_3D,  -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {0}, 0 }
    };

    while ((opt = getopt(argc, argv, "d:r:s:L:qWh")) != -1) {
        switch (opt) {
        case 'd': {
            char *endp = NULL;
            long v = strtol(optarg, &endp, 10);
            if (!endp || *endp != '\0' || v < 1 || v > 600) {
                fprintf(stderr, "Invalid duration: %s (expected 1..600)\n", optarg);
                return 2;
            }
            duration_sec = (int)v;
            break;
        }
        case 'r':
            ndr_root = optarg;
            break;
        case 's':
            status_path = optarg;
            break;
        case 'L':
            log_label = optarg;
            break;
        case 'q':
            quiet = 1;
            break;
        case 'W':
            wait_if_empty = 1;
            break;
        default:
            usage(argv[0]);
            return (opt == 'h') ? 0 : 2;
        }
    }

    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    start_ms = monotonic_ms();
    duration_ms = (uint64_t)duration_sec * 1000ULL;
    end_ms = start_ms + duration_ms;

    printf("meta probe=e84_ndr_probe mode=readonly ndr_root=%s duration_s=%d\n",
           ndr_root, duration_sec);

    for (i = 0; i < SENSOR_COUNT; ++i) {
        char path[256];
        snprintf(path, sizeof(path), "%s/%s", ndr_root, chans[i].rel_path);
        chans[i].fd = e84_ndr_open_nonblock(path);
        if (chans[i].fd >= FD_SETSIZE) {
            close(chans[i].fd);
            chans[i].fd = -1;
            errno = EMFILE;
        }
        if (chans[i].fd >= 0) {
            open_count++;
            printf("open name=%s id=0x%08lx path=%s status=ok fd=%d expect_len=%lu\n",
                   chans[i].name, (unsigned long)chans[i].ndr_id, path,
                   chans[i].fd, (unsigned long)chans[i].expected_len);
        } else {
            chans[i].open_errno = errno;
            printf("open name=%s id=0x%08lx path=%s status=err errno=%d msg=%s\n",
                   chans[i].name, (unsigned long)chans[i].ndr_id, path,
                   chans[i].open_errno, strerror(chans[i].open_errno));
        }
    }
    if (fflush(stdout) == EOF) return 1;

    if (open_count == 0) {
        printf("warn no_ndr_sensors_opened=1\n");
    }
    write_status(status_path, "RUNNING", 0, duration_ms, 1, rev_active,
                 open_count, 0, chans, log_label);
    last_status_ms = start_ms;

    while (!g_stop && (open_count > 0 || wait_if_empty)) {
        uint64_t now_ms = monotonic_ms();
        uint64_t elapsed_ms = (now_ms >= start_ms) ? (now_ms - start_ms) : 0ULL;
        int ui_stage = 1;
        fd_set rfds;
        int maxfd = -1;
        struct timeval tv;
        int ready;

        if (now_ms >= end_ms) {
            break;
        }

        if (duration_sec >= 120) {
            if (elapsed_ms >= 85000ULL) ui_stage = 4;
            else if (elapsed_ms >= 50000ULL) ui_stage = 3;
            else if (elapsed_ms >= 20000ULL) ui_stage = 2;
            else ui_stage = 1;
        } else if (duration_sec >= 30) {
            if (elapsed_ms >= 30000ULL) ui_stage = 3;
            else if (elapsed_ms >= 15000ULL) ui_stage = 2;
            else ui_stage = 1;
        } else {
            if (elapsed_ms * 4ULL >= duration_ms * 3ULL) ui_stage = 4;
            else if (elapsed_ms * 4ULL >= duration_ms * 2ULL) ui_stage = 3;
            else if (elapsed_ms * 4ULL >= duration_ms) ui_stage = 2;
            else ui_stage = 1;
        }

        if (!quiet && duration_sec >= 120) {
            if (cue_stage == 0) {
                fprintf(stderr, "[0s] Stage 1/4: Idle in P, parking brake on (baseline + one-shot UDS).\n");
                printf("cue t_ms=%lu stage=1 label=idle_baseline\n", (unsigned long)elapsed_ms);
                cue_stage = 1;
            } else if (cue_stage == 1 && elapsed_ms >= 20000ULL) {
                fprintf(stderr, "[20s] Stage 2/4: Blip throttle, press brake firmly, turn wheel L/R.\n");
                printf("cue t_ms=%lu stage=2 label=throttle_brake_steer\n", (unsigned long)elapsed_ms);
                cue_stage = 2;
            } else if (cue_stage == 2 && elapsed_ms >= 50000ULL) {
                fprintf(stderr, "[50s] Stage 3/4: Hold brake, sweep P->R->N->D->S/M->P + handbrake.\n");
                printf("cue t_ms=%lu stage=3 label=gear_sweep\n", (unsigned long)elapsed_ms);
                cue_stage = 3;
            } else if (cue_stage == 3 && elapsed_ms >= 85000ULL) {
                fprintf(stderr, "[85s] Stage 4/4 (optional): Low-speed roll 20-40 km/h, light brake, L/R turn.\n");
                printf("cue t_ms=%lu stage=4 label=low_speed_roll\n", (unsigned long)elapsed_ms);
                cue_stage = 4;
            }
        } else if (!quiet && duration_sec >= 30) {
            if (cue_stage == 0) {
                fprintf(stderr, "[0s] Parked test: keep P, parking brake on.\n");
                printf("cue t_ms=%lu stage=1 label=idle_baseline\n", (unsigned long)elapsed_ms);
                cue_stage = 1;
            } else if (cue_stage == 1 && elapsed_ms >= 15000ULL) {
                fprintf(stderr, "[15s] If safe, hold the foot brake, select R briefly, then return to P.\n");
                printf("cue t_ms=%lu stage=2 label=reverse_check\n", (unsigned long)elapsed_ms);
                cue_stage = 2;
            } else if (cue_stage == 2 && elapsed_ms >= 30000ULL) {
                fprintf(stderr, "[30s] Stay parked in P until capture ends.\n");
                printf("cue t_ms=%lu stage=3 label=parked_finish\n", (unsigned long)elapsed_ms);
                cue_stage = 3;
            }
        }

        if (now_ms >= last_status_ms + 200ULL) {
            write_status(status_path, "RUNNING", elapsed_ms, duration_ms, ui_stage,
                         rev_active, open_count, 0, chans, log_label);
            last_status_ms = now_ms;
        }

        FD_ZERO(&rfds);
        for (i = 0; i < SENSOR_COUNT; ++i) {
            if (chans[i].fd >= 0 && !chans[i].eof_seen) {
                FD_SET(chans[i].fd, &rfds);
                if (chans[i].fd > maxfd) maxfd = chans[i].fd;
            }
        }

        if (maxfd < 0) {
            if (!wait_if_empty) {
                break;
            }
            tv.tv_sec = 0;
            tv.tv_usec = 200000;
            (void)select(0, NULL, NULL, NULL, &tv);
            continue;
        }

        tv.tv_sec = 0;
        tv.tv_usec = 200000;
        ready = select(maxfd + 1, &rfds, NULL, NULL, &tv);
        if (ready < 0) {
            if (errno == EINTR) continue;
            printf("warn select_err=%d msg=%s\n", errno, strerror(errno));
            io_failed = 1;
            break;
        }
        if (ready == 0) {
            continue;
        }

        now_ms = monotonic_ms();
        elapsed_ms = (now_ms >= start_ms) ? (now_ms - start_ms) : 0ULL;

        for (i = 0; i < SENSOR_COUNT; ++i) {
            uint8_t buf[MAX_READ_BUF];
            ssize_t n;
            if (chans[i].fd < 0 || chans[i].eof_seen || !FD_ISSET(chans[i].fd, &rfds)) {
                continue;
            }
            n = e84_ndr_read_sample(chans[i].fd, buf, sizeof(buf));
            if (n > 0) {
                size_t ulen = (size_t)n;
                int changed = (ulen != chans[i].last_raw_len) ||
                              (memcmp(buf, chans[i].last_raw, ulen) != 0);
                if (chans[i].samples == 0) {
                    chans[i].first_ms = now_ms;
                } else {
                    uint64_t dt = (now_ms >= chans[i].last_ms) ? (now_ms - chans[i].last_ms) : 0ULL;
                    if (chans[i].samples == 1 || dt < chans[i].min_dt_ms) chans[i].min_dt_ms = dt;
                    if (dt > chans[i].max_dt_ms) chans[i].max_dt_ms = dt;
                }
                chans[i].last_ms = now_ms;
                chans[i].samples++;
                chans[i].total_bytes += (uint64_t)ulen;
                if (ulen != chans[i].expected_len) {
                    chans[i].len_mismatch++;
                }
                if (chans[i].samples <= MAX_LOG_SAMPLES_VERBOSE ||
                    changed || (chans[i].samples % LOG_SAMPLE_DECIMATE) == 0) {
                    char hex_str[MAX_READ_BUF * 2U + 1U];
                    char dec_str[160];
                    format_hex(buf, ulen, hex_str, sizeof(hex_str));
                    decode_sample(chans[i].kind, buf, ulen, dec_str, sizeof(dec_str));
                    printf("sample t_ms=%lu name=%s len=%lu hex=%s %s\n",
                           (unsigned long)elapsed_ms, chans[i].name,
                           (unsigned long)ulen, hex_str, dec_str);
                    chans[i].logged_samples++;
                }
                if (chans[i].kind == SENSOR_REV && ulen == sizeof(E84NdrReverseSample)) {
                    E84NdrReverseSample rs;
                    int new_rev;
                    memcpy(&rs, buf, sizeof(rs));
                    new_rev = (rs.rev_active != 0U) ? 1 : 0;
                    if (new_rev != rev_active) {
                        rev_active = new_rev;
                        write_status(status_path, "RUNNING", elapsed_ms, duration_ms,
                                     ui_stage, rev_active, open_count, 0, chans, log_label);
                        last_status_ms = now_ms;
                    }
                }
                memcpy(chans[i].last_raw, buf, ulen);
                chans[i].last_raw_len = ulen;
            } else if (n == 0) {
                /* Regular-file mock EOF (live /dev/ndr blocks or returns EAGAIN) */
                chans[i].eof_seen = 1;
            } else {
                if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
                    chans[i].last_errno = errno;
                    printf("warn t_ms=%lu name=%s read_err=%d msg=%s\n",
                           (unsigned long)elapsed_ms, chans[i].name,
                           errno, strerror(errno));
                    chans[i].eof_seen = 1;
                }
            }
        }
        if (fflush(stdout) == EOF) return 1;
    }

    {
        uint64_t total_ms = monotonic_ms() - start_ms;
        for (i = 0; i < SENSOR_COUNT; ++i) {
            char hz[32] = "NA";
            if (chans[i].samples > chans[i].len_mismatch && !chans[i].last_errno) {
                ++usable_count;
            }
            if (!chans[i].last_errno && !chans[i].eof_seen && chans[i].len_mismatch == 0 &&
                chans[i].samples >= 2 && chans[i].last_ms > chans[i].first_ms) ++complete_count;
            if (chans[i].len_mismatch == 0 && chans[i].samples >= 2 &&
                chans[i].last_ms > chans[i].first_ms) {
                snprintf(hz, sizeof(hz), "%.2f",
                         (double)(chans[i].samples - 1U) * 1000.0 /
                         (double)(chans[i].last_ms - chans[i].first_ms));
            }
            printf("summary name=%s opened=%d samples=%lu logged=%lu bytes=%lu "
                   "hz=%s min_dt_ms=%lu max_dt_ms=%lu len_mismatch=%lu "
                   "open_errno=%d last_errno=%d\n",
                   chans[i].name, (chans[i].fd >= 0) ? 1 : 0,
                   (unsigned long)chans[i].samples,
                   (unsigned long)chans[i].logged_samples,
                   (unsigned long)chans[i].total_bytes,
                   hz,
                   (unsigned long)chans[i].min_dt_ms,
                   (unsigned long)chans[i].max_dt_ms,
                   (unsigned long)chans[i].len_mismatch,
                   chans[i].open_errno,
                   chans[i].last_errno);
            if (chans[i].fd >= 0) {
                close(chans[i].fd);
            }
        }
        printf("done elapsed_ms=%lu open_channels=%d usable_channels=%d interrupted=%d\n",
               (unsigned long)total_ms, open_count, usable_count, (int)g_stop);
        if (fflush(stdout) == EOF || ferror(stdout) || io_failed) {
            write_status(status_path, "ERR", total_ms, duration_ms, 3, rev_active,
                         open_count, usable_count, chans, log_label);
            return 1;
        }
        {
            const char *final_state = g_stop ? "INTERRUPTED" :
                (usable_count == 0 ? "DONE_EMPTY" :
                  (complete_count == SENSOR_COUNT ? "DONE_OK" : "DONE_PARTIAL"));
            write_status(status_path, final_state, total_ms, duration_ms, 3, rev_active,
                         open_count, usable_count, chans, log_label);
        }
    }
    if (g_stop) return 130;
    if (usable_count == 0) return 3;
    return complete_count == SENSOR_COUNT ? 0 : 4;
}
