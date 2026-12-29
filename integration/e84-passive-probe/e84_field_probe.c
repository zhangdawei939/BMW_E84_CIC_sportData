/*
 * e84_field_probe.c
 *
 * Read-only field-validity probe for the E84 CIC. It measures what the two
 * candidate data channels actually deliver on the car:
 *   - OEM HMI cache (Build 72 CPxyVehicle subobjects, read through /proc/<pid>/as)
 *   - MOIP diagnostic reads (127.0.0.1:10200, Tester 0xF7, whitelist 0x1A/0x21/0x22)
 *
 * It never writes NOR, never takes the screen, never registers a menu entry and
 * never asks for the VIN. Output goes to HMI_FIELDS.CSV, MOIP.CSV and SUMMARY.TXT.
 */

#define _POSIX_C_SOURCE 200809L
#include "e84_hmi_cache.h"
#include "e84_moip_ro.h"
#include "../../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h"

#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    const char *tag;
    uint8_t ecu;
    uint8_t req[4];
    uint8_t len;
} query_t;

/* E84 X1 18i (N20B20 MEVD17.2.4 + ZF 8HP). DIDs follow the community
   e8x_e9x_f10_n55_n20_mevd172 map; no VIN query is included. */
static const query_t k_queries[] = {
    {"dme_id_1a80",     0x12, {0x1A, 0x80, 0x00, 0x00}, 2},
    {"dme_blk_224000",  0x12, {0x22, 0x40, 0x00, 0x00}, 3},
    {"dme_wt_225805",   0x12, {0x22, 0x58, 0x05, 0x00}, 3},
    {"dme_oil_225822",  0x12, {0x22, 0x58, 0x22, 0x00}, 3},
    {"dme_oil_224408",  0x12, {0x22, 0x44, 0x08, 0x00}, 3},
    {"dme_oil_224402",  0x12, {0x22, 0x44, 0x02, 0x00}, 3},
    {"dme_rpm_224807",  0x12, {0x22, 0x48, 0x07, 0x00}, 3},
    {"dme_iat_22f40f",  0x12, {0x22, 0xF4, 0x0F, 0x00}, 3},
    {"dme_iat_225806",  0x12, {0x22, 0x58, 0x06, 0x00}, 3},
    {"dme_oil_22f45c",  0x12, {0x22, 0xF4, 0x5C, 0x00}, 3},
    {"egs_id_1a80",     0x18, {0x1A, 0x80, 0x00, 0x00}, 2},
    {"egs_gear_22100b", 0x18, {0x22, 0x10, 0x0B, 0x00}, 3},
    {"egs_gear_222001", 0x18, {0x22, 0x20, 0x01, 0x00}, 3},
    {"egs_gear_2101",   0x18, {0x21, 0x01, 0x00, 0x00}, 2},
    {"egs_gear_2104",   0x18, {0x21, 0x04, 0x00, 0x00}, 2},
    {"ike_batt_2121",   0x60, {0x21, 0x21, 0x00, 0x00}, 2},
    {"ike_fuel_210a",   0x60, {0x21, 0x0A, 0x00, 0x00}, 2},
};

#define QUERY_COUNT ((unsigned)(sizeof(k_queries) / sizeof(k_queries[0])))
#define PROXY_DUMP_CAP 64u

typedef struct {
    unsigned samples, read_ok, vtable_ok, id_ok, valid, changes;
    bool have_value;
    uint8_t first[8], last[8];
} field_stats_t;

typedef struct {
    unsigned attempts, ok, nrc, other, timeout, error, stale;
    uint64_t latency_sum_ms, latency_max_ms;
    uint8_t last_ok[E84_MOIP_MAX_RESP];
    size_t last_ok_len;
    uint8_t last_nrc;
} query_stats_t;

typedef struct {
    const char *name;
    uint32_t offset;
    uint16_t id;
} scan_entry_t;

typedef struct {
    uint32_t offset;
    uint16_t expected_id;
    uint16_t actual_id;
    bool     read_ok;
    bool     valid;
    uint8_t  raw_len;
    uint8_t  raw[8];
} scan_state_t;

/* Every CPxyVehicle subobject offset and FktID from the Build 72 probe spec. */
static const scan_entry_t k_scan[] = {
    {"CHandBrakeLight",              E84_VEH_OFF_HAND_BRAKE_LIGHT,          0x210},
    {"CCarSpeed",                    E84_VEH_OFF_CAR_SPEED,                 0x221},
    {"CGearBox",                     E84_VEH_OFF_GEAR_BOX,                  0x228},
    {"CEngineStatus",                E84_VEH_OFF_ENGINE_STATUS,             0x22b},
    {"CReverseGear",                 E84_VEH_OFF_REVERSE_GEAR,              0x22c},
    {"COilDipstick",                 E84_VEH_OFF_OIL_DIPSTICK,              0x22e},
    {"COilDipstick2",                E84_VEH_OFF_OIL_DIPSTICK2,             0x22f},
    {"CAccelerationVehicle",         E84_VEH_OFF_ACCEL_VEHICLE,             0x500},
    {"CSteeringWheelAngle",          E84_VEH_OFF_STEERING_WHEEL_ANGLE,      0x505},
    {"CSteeringAngleDriver",         E84_VEH_OFF_STEERING_ANGLE_DRIVER,     0x620},
    {"CCarSpeed2",                   E84_VEH_OFF_CAR_SPEED2,                0x621},
    {"CLongitudinalAccelMassCenter", E84_VEH_OFF_LONG_ACCEL_MASS_CENTER,    0x622},
    {"CLateralAccelMassCenter",      E84_VEH_OFF_LAT_ACCEL_MASS_CENTER,     0x623},
    {"CYawVelocityVehicle",          E84_VEH_OFF_YAW_VELOCITY_VEHICLE,      0x624},
    {"CWheelSpeed",                  E84_VEH_OFF_WHEEL_SPEED,               0x712},
    {"CTyrePressure",                E84_VEH_OFF_TYRE_PRESSURE,             0xc02},
    {"CTyreTemperature",             E84_VEH_OFF_TYRE_TEMPERATURE,          0xc09},
    {"CVehicleDynamic",              E84_VEH_OFF_VEHICLE_DYNAMIC,           0xc73},
    {"CVehicleDynamicEngineScaling", E84_VEH_OFF_VEHICLE_DYN_ENG_SCALING,   0xc7a},
    {"CVehicleDynamicEngine",        E84_VEH_OFF_VEHICLE_DYN_ENGINE,        0xc7b},
    {"CEngineTemperature",           E84_VEH_OFF_ENGINE_TEMPERATURE,        0xcb8},
    {"CAngleAcceleratorPedal",       E84_VEH_OFF_ANGLE_ACCEL_PEDAL,         0xcb9},
    {"CEngineSpeed",                 E84_VEH_OFF_ENGINE_SPEED,              0xcbe},
    {"CGearIndicator",               E84_VEH_OFF_GEAR_INDICATOR,            0xcc2},
    {"CActualValueTorque",           E84_VEH_OFF_ACTUAL_VALUE_TORQUE,       0xccb},
    {"CActualValueMaxTorque",        E84_VEH_OFF_ACTUAL_VALUE_MAX_TORQUE,   0xccc},
    {"CBrakePressure",               E84_VEH_OFF_BRAKE_PRESSURE,            0xcce},
    {"CContactBrakepedalDME",        E84_VEH_OFF_CONTACT_BRAKEPEDAL_DME,    0xccf},
};

#define SCAN_COUNT ((unsigned)(sizeof(k_scan) / sizeof(k_scan[0])))

/* Structural snapshot of the CPxyVehicle object, taken even when it is not connected. */
typedef struct {
    uint32_t address;
    bool     conn_read;
    uint32_t conn_state;
    unsigned fields;
    e84_hmi_field_state_t states[E84_HMI_FIELD_COUNT];
    unsigned scanned;
    scan_state_t scan[SCAN_COUNT];
} object_dump_t;

static void scan_object(e84_hmi_as_t *as, uint32_t object, object_dump_t *dump) {
    for (unsigned i = 0; i < SCAN_COUNT; ++i) {
        const scan_entry_t *known = &k_scan[i];
        scan_state_t *state = &dump->scan[dump->scanned++];
        uint8_t bytes[E84_SUB_OFF_PAYLOAD + sizeof(state->raw)];
        size_t size = sizeof(bytes);
        uint32_t valid;

        *state = (scan_state_t){.offset = known->offset, .expected_id = known->id};
        if (known->offset >= E84_CPXY_VEHICLE_SIZE) continue;
        if (E84_CPXY_VEHICLE_SIZE - known->offset < size) size = E84_CPXY_VEHICLE_SIZE - known->offset;
        if (!e84_hmi_as_read(as, object + known->offset, bytes, size)) continue;
        state->read_ok = true;
        memcpy(&state->actual_id, bytes + E84_SUB_OFF_FKT_ID, sizeof(state->actual_id));
        memcpy(&valid, bytes + E84_SUB_OFF_VALID, sizeof(valid));
        state->valid = valid == 1u;
        state->raw_len = (uint8_t)(size - E84_SUB_OFF_PAYLOAD);
        memcpy(state->raw, bytes + E84_SUB_OFF_PAYLOAD, state->raw_len);
    }
}

static volatile sig_atomic_t stopped;

static void on_signal(int sig) {
    (void)sig;
    stopped = 1;
}

static uint64_t now_ms(void) {
    struct timespec ts;
    return clock_gettime(CLOCK_MONOTONIC, &ts) == 0
               ? (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u : 0u;
}

static void hex(char *out, size_t cap, const uint8_t *bytes, size_t len) {
    size_t used = 0;
    if (cap < 2) {
        if (cap == 1) out[0] = '\0';
        return;
    }
    for (size_t i = 0; i < len && used + 3 <= cap; ++i)
        used += (size_t)snprintf(out + used, cap - used, "%02x", bytes[i]);
    if (used == 0) {
        out[0] = '-';
        out[1] = '\0';
        return;
    }
    out[cap - 1] = '\0';
}

static FILE *open_output(const char *dir, const char *name) {
    char path[PATH_MAX];
    int len = snprintf(path, sizeof(path), "%s/%s", dir, name);
    if (len < 0 || (size_t)len >= sizeof(path)) return NULL;
    return fopen(path, "w");
}

static bool close_output(FILE *stream, const char *name) {
    bool ok = true;
    int err = 0;
    if (!stream) return false;
    if (ferror(stream) != 0) { ok = false; err = errno; }
    else if (fflush(stream) != 0) { ok = false; err = errno; }
    /* QNX RAM disks report ENOSYS for fsync; the data is already in the filesystem there. */
    else if (fsync(fileno(stream)) != 0 && errno != ENOSYS && errno != EINVAL && errno != ENOTSUP) {
        ok = false;
        err = errno;
    }
    if (fclose(stream) != 0 && ok) { ok = false; err = errno; }
    if (!ok) fprintf(stderr, "probe output %s could not be flushed: %s\n", name, strerror(err));
    return ok;
}

/* QNX pids are not bounded by 4096, so enumerate /proc instead of scanning a range. */
static long discover_hmi(void) {
    DIR *proc = opendir("/proc");
    struct dirent *entry;
    long found = 0;
    if (!proc) return 0;
    while (found == 0 && (entry = readdir(proc)) != NULL) {
        char *end;
        long pid = strtol(entry->d_name, &end, 10);
        e84_hmi_as_t as;
        bool build72;
        if (entry->d_name[0] == '\0' || *end != '\0' || pid <= 0) continue;
        if (!e84_hmi_as_open(&as, pid)) continue;
        build72 = e84_hmi_build72(e84_hmi_as_read, &as);
        e84_hmi_as_close(&as);
        if (build72) found = pid;
    }
    closedir(proc);
    return found;
}

static void sample_fields(FILE *csv, e84_hmi_as_t *as, uint32_t *vehicle, unsigned sample,
                          uint64_t now, field_stats_t *stats, unsigned *missed) {
    e84_hmi_field_state_t states[E84_HMI_FIELD_COUNT];
    unsigned count;
    char raw[24];

    if (!*vehicle || !e84_hmi_vehicle_connected(e84_hmi_as_read, as, *vehicle))
        *vehicle = e84_hmi_find_vehicle(e84_hmi_as_read, as);
    if (!*vehicle) {
        ++*missed;
        return;
    }

    count = e84_hmi_field_probe(e84_hmi_as_read, as, *vehicle, states, E84_HMI_FIELD_COUNT);
    for (unsigned i = 0; i < count; ++i) {
        const e84_hmi_field_state_t *s = &states[i];
        field_stats_t *st = &stats[i];

        ++st->samples;
        st->read_ok += s->read_ok;
        st->vtable_ok += s->vtable_ok;
        st->id_ok += s->id_ok;
        st->valid += s->valid_flag;
        if (s->read_ok) {
            if (!st->have_value) {
                memcpy(st->first, s->raw, s->size);
                st->have_value = true;
            } else if (memcmp(st->last, s->raw, s->size) != 0) {
                ++st->changes;
            }
            memcpy(st->last, s->raw, s->size);
        }

        hex(raw, sizeof(raw), s->raw, s->read_ok ? s->size : 0);
        fprintf(csv, "%u,%llu,%s,%d,%d,%d,%d,%s\n", sample, (unsigned long long)now, s->name,
                s->read_ok, s->vtable_ok, s->id_ok, s->valid_flag, raw);
    }
}

static void record_result(FILE *csv, const query_t *q, query_stats_t *st, unsigned round,
                          uint64_t now, const e84_moip_result_t *r) {
    char request[24], response[2 * E84_MOIP_MAX_RESP + 1];

    ++st->attempts;
    st->stale += r->stale_frames;
    st->latency_sum_ms += r->latency_ms;
    if (r->latency_ms > st->latency_max_ms) st->latency_max_ms = r->latency_ms;
    switch (r->state) {
    case E84_MOIP_OK:
        ++st->ok;
        st->last_ok_len = r->resp_len;
        memcpy(st->last_ok, r->resp, r->resp_len);
        break;
    case E84_MOIP_NRC:
        ++st->nrc;
        st->last_nrc = r->nrc;
        break;
    case E84_MOIP_OTHER: ++st->other; break;
    case E84_MOIP_TIMEOUT: ++st->timeout; break;
    default: ++st->error; break;
    }

    hex(request, sizeof(request), q->req, q->len);
    hex(response, sizeof(response), r->resp, r->resp_len);
    fprintf(csv, "%u,%llu,%s,0x%02x,%s,%s,0x%02x,%llu,%u,%s\n", round,
            (unsigned long long)now, q->tag, q->ecu, request, e84_moip_state_name(r->state),
            r->nrc, (unsigned long long)r->latency_ms, r->stale_frames, response);
}

static bool write_summary(const char *dir, long hmi_pid, bool build72, uint32_t vehicle,
                          unsigned samples, unsigned missed, uint64_t interval_sum_ms,
                          uint64_t interval_max_ms, const field_stats_t *fields, bool moip_up,
                          unsigned rounds, unsigned requests, const query_stats_t *queries,
                          unsigned duration_s, unsigned interval_ms, const char *host, int port,
                          unsigned timeout_ms, uint32_t proxy_head,
                          const e84_hmi_proxy_node_t *proxies, unsigned proxy_count,
                          const object_dump_t *object) {
    FILE *out = open_output(dir, "SUMMARY.TXT");
    char raw[24];
    bool ok;

    if (!out) return false;
    fprintf(out, "probe=e84_field_probe mode=readonly\n");
    fprintf(out, "duration_s=%u interval_ms=%u moip_host=%s moip_port=%d moip_timeout_ms=%u\n",
            duration_s, interval_ms, host, port, timeout_ms);
    fprintf(out, "hmi_pid=%ld hmi_build72=%d hmi_vehicle=0x%08x hmi_samples=%u hmi_missed=%u\n",
            hmi_pid, build72, vehicle, samples, missed);
    fprintf(out, "hmi_interval_avg_ms=%llu hmi_interval_max_ms=%llu\n",
            samples > 1 ? (unsigned long long)(interval_sum_ms / (samples - 1)) : 0ull,
            (unsigned long long)interval_max_ms);
    fprintf(out, "hmi_fields:\n");
    for (unsigned i = 0; i < E84_HMI_FIELD_COUNT; ++i) {
        const field_stats_t *st = &fields[i];
        hex(raw, sizeof(raw), st->last, st->have_value ? e84_hmi_fields[i].size : 0);
        fprintf(out, "  %s samples=%u read_ok=%u vtable_ok=%u id_ok=%u valid=%u changes=%u last=%s\n",
                e84_hmi_fields[i].name, st->samples, st->read_ok, st->vtable_ok, st->id_ok,
                st->valid, st->changes, raw);
    }

    if (object->address) {
        fprintf(out, "hmi_vehicle_object=0x%08x hmi_object_conn_state=", object->address);
        if (object->conn_read) fprintf(out, "%u\n", object->conn_state);
        else fputs("unreadable\n", out);
        fprintf(out, "hmi_object_fields:\n");
        for (unsigned i = 0; i < object->fields; ++i) {
            const e84_hmi_field_state_t *s = &object->states[i];
            hex(raw, sizeof(raw), s->raw, s->read_ok ? s->size : 0);
            fprintf(out,
                    "  %s offset=0x%04x vtable=0x%08x actual_vtable=0x%08x id=0x%03x actual_id=0x%03x "
                    "read_ok=%d vtable_ok=%d id_ok=%d valid=%d raw=%s\n",
                    s->name, s->offset, s->vtable, s->actual_vtable, s->id, s->actual_id, s->read_ok,
                    s->vtable_ok, s->id_ok, s->valid_flag, raw);
        }
    } else {
        fprintf(out, "hmi_vehicle_object=none\n");
    }

    if (object->scanned) {
        fprintf(out, "hmi_object_scan:\n");
        for (unsigned i = 0; i < object->scanned; ++i) {
            const scan_state_t *s = &object->scan[i];
            hex(raw, sizeof(raw), s->raw, s->read_ok ? s->raw_len : 0);
            fprintf(out, "  %s offset=0x%04x expected_id=0x%03x actual_id=0x%03x read_ok=%d valid=%d raw=%s\n",
                    k_scan[i].name, s->offset, s->expected_id, s->actual_id, s->read_ok, s->valid,
                    raw);
        }
    }

    fprintf(out, "hmi_proxy_head=0x%08x hmi_proxy_nodes=%u hmi_vehicle_vtable=0x%08x\n",
            proxy_head, proxy_count, e84_hmi_vehicle_vtable());
    for (unsigned i = 0; i < proxy_count; ++i) {
        const e84_hmi_proxy_node_t *node = &proxies[i];
        fprintf(out,
                "  node=0x%08x next=0x%08x proxy=0x%08x proxy_read=%d vtable=0x%08x fblock=0x%02x "
                "inst=0x%02x conn_state=%u\n",
                node->node, node->next, node->proxy, node->proxy_read, node->vtable,
                node->fblock_id, node->inst_id, node->conn_state);
    }

    fprintf(out, "moip_connected=%d moip_rounds=%u moip_requests=%u\n", moip_up, rounds, requests);
    fprintf(out, "moip_queries:\n");
    for (unsigned i = 0; i < QUERY_COUNT; ++i) {
        const query_stats_t *st = &queries[i];
        char request[24];
        hex(request, sizeof(request), k_queries[i].req, k_queries[i].len);
        hex(raw, sizeof(raw), st->last_ok, st->last_ok_len);
        fprintf(out,
                "  %s ecu=0x%02x req=%s attempts=%u ok=%u nrc=%u other=%u timeout=%u error=%u "
                "stale=%u latency_avg_ms=%llu latency_max_ms=%llu last_nrc=0x%02x last_ok=%s\n",
                k_queries[i].tag, k_queries[i].ecu, request, st->attempts, st->ok, st->nrc,
                st->other, st->timeout, st->error, st->stale,
                st->attempts ? (unsigned long long)(st->latency_sum_ms / st->attempts) : 0ull,
                (unsigned long long)st->latency_max_ms, st->last_nrc, raw);
    }
    fprintf(out, "note=no_vin_query no_nor_write no_screen_takeover\n");
    ok = close_output(out, "SUMMARY.TXT");
    return ok;
}

int main(int argc, char **argv) {
    const char *host = E84_MOIP_DEFAULT_HOST;
    const char *dir = ".";
    long hmi_pid = 0;
    int port = E84_MOIP_DEFAULT_PORT;
    unsigned duration_s = 20, interval_ms = 100, timeout_ms = 800;
    bool quiet = false, build72 = false;
    field_stats_t fields[E84_HMI_FIELD_COUNT];
    query_stats_t queries[QUERY_COUNT];
    e84_hmi_proxy_node_t proxies[PROXY_DUMP_CAP];
    uint32_t proxy_head = 0;
    unsigned proxy_count = 0;
    object_dump_t object = {0};
    e84_hmi_as_t as = {.fd = -1};
    e84_moip_ro_t moip;
    FILE *hmi_csv, *moip_csv;
    uint32_t vehicle = 0;
    unsigned samples = 0, missed = 0, rounds = 0, requests = 0, index = 0, round = 0;
    uint64_t start, deadline, next_sample, next_round, last_sample = 0;
    uint64_t interval_sum_ms = 0, interval_max_ms = 0;
    bool round_active = false, moip_up = false;
    int opt, rc;

    while ((opt = getopt(argc, argv, "d:i:H:h:p:t:o:q")) != -1) {
        switch (opt) {
        case 'd': duration_s = (unsigned)atoi(optarg); break;
        case 'i': interval_ms = (unsigned)atoi(optarg); break;
        case 'H': hmi_pid = atol(optarg); break;
        case 'h': host = optarg; break;
        case 'p': port = atoi(optarg); break;
        case 't': timeout_ms = (unsigned)atoi(optarg); break;
        case 'o': dir = optarg; break;
        case 'q': quiet = true; break;
        default:
            fprintf(stderr, "Usage: %s [-d seconds] [-i interval_ms] [-H hmi_pid] [-h host] "
                            "[-p port] [-t timeout_ms] [-o existing_dir] [-q]\n", argv[0]);
            return 2;
        }
    }
    if (optind != argc || duration_s < 1 || duration_s > 600 || interval_ms < 20 ||
        interval_ms > 1000 || timeout_ms < 50 || timeout_ms > 5000 || port < 1 || port > 65535 ||
        hmi_pid < 0) {
        fprintf(stderr, "Usage: %s [-d 1..600] [-i 20..1000] [-H hmi_pid] [-h host] [-p port] "
                        "[-t 50..5000] [-o existing_dir] [-q]\n", argv[0]);
        return 2;
    }

    signal(SIGHUP, on_signal);
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);
    memset(fields, 0, sizeof(fields));
    memset(queries, 0, sizeof(queries));
    e84_moip_ro_init(&moip, timeout_ms);

    hmi_csv = open_output(dir, "HMI_FIELDS.CSV");
    moip_csv = open_output(dir, "MOIP.CSV");
    if (!hmi_csv || !moip_csv) {
        fprintf(stderr, "Cannot write probe output into %s\n", dir);
        if (hmi_csv) fclose(hmi_csv);
        if (moip_csv) fclose(moip_csv);
        return 1;
    }
    fprintf(hmi_csv, "sample,ms,field,read_ok,vtable_ok,id_ok,valid,raw_hex\n");
    fprintf(moip_csv, "round,ms,tag,ecu,req_hex,state,nrc,latency_ms,stale,resp_hex\n");

    if (hmi_pid == 0) hmi_pid = discover_hmi();
    if (hmi_pid > 0 && e84_hmi_as_open(&as, hmi_pid)) {
        build72 = e84_hmi_build72(e84_hmi_as_read, &as);
        if (!build72) e84_hmi_as_close(&as);
    }
    if (!quiet)
        fprintf(stderr, "hmi pid=%ld build72=%d moip=%s:%d queries=%u duration_s=%u\n", hmi_pid,
                build72, host, port, QUERY_COUNT, duration_s);

    start = now_ms();
    deadline = start + (uint64_t)duration_s * 1000u;
    next_sample = start;
    next_round = start;

    while (!stopped) {
        uint64_t now = now_ms();
        uint64_t wait_ms;
        e84_moip_result_t result;

        if (now >= deadline) break;

        if (build72 && now >= next_sample) {
            sample_fields(hmi_csv, &as, &vehicle, samples, now, fields, &missed);
            if (last_sample) {
                uint64_t gap = now - last_sample;
                interval_sum_ms += gap;
                if (gap > interval_max_ms) interval_max_ms = gap;
            }
            last_sample = now;
            ++samples;
            next_sample = now + interval_ms;
        }

        if (!moip.inflight) {
            if (!round_active && now >= next_round) {
                if (!moip_up) moip_up = e84_moip_ro_connect(&moip, host, port, 500u);
                if (moip_up) {
                    round_active = true;
                    index = 0;
                    ++round;
                } else {
                    next_round = now + 1000u;
                }
            }
            if (round_active) {
                e84_moip_submit_t submitted = e84_moip_ro_submit(
                    &moip, k_queries[index].ecu, k_queries[index].req, k_queries[index].len, now);
                if (submitted != E84_MOIP_SUBMIT_OK) {
                    ++queries[index].error;
                    if (++index == QUERY_COUNT) {
                        round_active = false;
                        next_round = now + 1000u;
                    }
                }
            }
        }
        if (moip.inflight && e84_moip_ro_poll(&moip, now, &result)) {
            record_result(moip_csv, &k_queries[index], &queries[index], round, now, &result);
            ++requests;
            if (++index == QUERY_COUNT) {
                round_active = false;
                ++rounds;
                next_round = now + 1000u;
            }
        }

        now = now_ms();
        wait_ms = deadline > now ? deadline - now : 1;
        if (build72 && next_sample > now && next_sample - now < wait_ms) wait_ms = next_sample - now;
        if (!round_active && next_round > now && next_round - now < wait_ms) wait_ms = next_round - now;
        if (wait_ms > 50) wait_ms = 50;
        if (wait_ms < 1) wait_ms = 1;

        if (moip.inflight && moip.fd >= 0) {
            fd_set readable;
            struct timeval tv = {(time_t)(wait_ms / 1000u), (suseconds_t)((wait_ms % 1000u) * 1000u)};
            FD_ZERO(&readable);
            FD_SET(moip.fd, &readable);
            select(moip.fd + 1, &readable, NULL, NULL, &tv);
        } else {
            struct timespec pause = {(time_t)(wait_ms / 1000u),
                                     (long)((wait_ms % 1000u) * 1000000L)};
            nanosleep(&pause, NULL);
        }
    }

    e84_moip_ro_close(&moip);
    if (build72) {
        proxy_count = e84_hmi_proxy_list(e84_hmi_as_read, &as, &proxy_head, proxies, PROXY_DUMP_CAP);
        object.address = vehicle ? vehicle : e84_hmi_find_vehicle_object(e84_hmi_as_read, &as);
        if (object.address) {
            object.fields = e84_hmi_field_probe(e84_hmi_as_read, &as, object.address,
                                                object.states, E84_HMI_FIELD_COUNT);
            object.conn_read = e84_hmi_as_read(&as, object.address + E84_CPXY_BASE_OFF_CONN_STATE,
                                               &object.conn_state, sizeof(object.conn_state));
            scan_object(&as, object.address, &object);
        }
    }
    e84_hmi_as_close(&as);
    {
        bool hmi_saved = close_output(hmi_csv, "HMI_FIELDS.CSV");
        bool moip_saved = close_output(moip_csv, "MOIP.CSV");
        if (!hmi_saved || !moip_saved) {
            fprintf(stderr, "Probe output could not be flushed\n");
            return 1;
        }
    }

    if (!write_summary(dir, hmi_pid, build72, vehicle, samples, missed, interval_sum_ms,
                       interval_max_ms, fields, moip_up, rounds, requests, queries, duration_s,
                       interval_ms, host, port, timeout_ms, proxy_head, proxies, proxy_count,
                       &object)) {
        fprintf(stderr, "SUMMARY.TXT could not be written\n");
        return 1;
    }

    if (stopped) rc = 130;
    else {
        bool hmi_data = false, moip_data = false;
        for (unsigned i = 0; i < E84_HMI_FIELD_COUNT; ++i) hmi_data |= fields[i].valid > 0;
        for (unsigned i = 0; i < QUERY_COUNT; ++i) moip_data |= queries[i].ok > 0;
        rc = (hmi_data && moip_data) ? 0 : (hmi_data || moip_data) ? 4 : 3;
    }
    if (!quiet) fprintf(stderr, "field probe exit=%d\n", rc);
    return rc;
}
