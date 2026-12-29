#include "e84_hmi_cache.h"
#include "../../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h"
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#ifdef __QNXNTO__
#include <sys/neutrino.h>
/* Exported by QNX 6.3.2 libc; the community sysroot omits the declaration. */
off64_t lseek64(int fd, off64_t offset, int whence);
#endif

/* Vtable addresses are from the Build 72 CPxyVehicle symbol map. */
const e84_hmi_field_t e84_hmi_fields[E84_HMI_FIELD_COUNT] = {
    [E84_HMI_F_RPM]    = {"rpm",    E84_VEH_OFF_ENGINE_SPEED,          0x092370a8u, 0xcbeu, 2u},
    [E84_HMI_F_SPEED]  = {"speed",  E84_VEH_OFF_CAR_SPEED2,            0x092388d4u, 0x621u, 2u},
    [E84_HMI_F_THR]    = {"thr",    E84_VEH_OFF_ANGLE_ACCEL_PEDAL,      0x092371fcu, 0xcb9u, 1u},
    [E84_HMI_F_STEER]  = {"steer",  E84_VEH_OFF_STEERING_ANGLE_DRIVER,  0x09238918u, 0x620u, 2u},
    [E84_HMI_F_TORQUE] = {"torque", E84_VEH_OFF_ACTUAL_VALUE_TORQUE,    0x09236dbcu, 0xccbu, 2u},
    [E84_HMI_F_ACCEL]  = {"accel",  E84_VEH_OFF_ACCEL_VEHICLE,          0x09238ab0u, 0x500u, 6u},
    [E84_HMI_F_GEAR]   = {"gear",   E84_VEH_OFF_GEAR_BOX,               0x09239000u, 0x228u, 4u},
    [E84_HMI_F_TEMP]   = {"temp",   E84_VEH_OFF_ENGINE_TEMPERATURE,     0x09237240u, 0xcb8u, 2u},
};

bool e84_hmi_build72(e84_hmi_read_fn read_mem, void *ctx) {
    static const char build[] = "B1203-490-1143A Build 72 - Rev:66393(+LC)  2011/10/21 15:40:11";
    static const uint8_t rpm_getter[] = {0x86, 0x2f, 0xc6, 0x2f, 0xe6, 0x2f, 0xcb, 0xff};
    char name[sizeof(build)];
    uint8_t code[sizeof(rpm_getter)];
    uint8_t elf[28];
    uint32_t entry;
    if (!read_mem(ctx, E84_HMIMAIN_RX_BASE, elf, sizeof(elf))) return false;
    memcpy(&entry, elf + 24, sizeof(entry));
    return memcmp(elf, "\177ELF\1\1\1", 7) == 0 && elf[16] == 2 && elf[18] == 42 &&
           elf[17] == 0 && elf[19] == 0 && entry == E84_HMIMAIN_ENTRY &&
           read_mem(ctx, 0x0913923cu, name, sizeof(name)) &&
           memcmp(name, build, sizeof(name)) == 0 &&
           read_mem(ctx, 0x08ce0cccu, code, sizeof(code)) &&
           memcmp(code, rpm_getter, sizeof(code)) == 0;
}

static bool address_ok(uint32_t address) {
    return address >= E84_HMIMAIN_RX_BASE && address <= UINT32_MAX - E84_CPXY_VEHICLE_SIZE &&
           (address & 3u) == 0u;
}

static bool vehicle_object(e84_hmi_read_fn read_mem, void *ctx, uint32_t address) {
    uint32_t vtable;
    uint8_t ids[2];
    return address_ok(address) && read_mem(ctx, address, &vtable, sizeof(vtable)) &&
           vtable == E84_VA_VTV_CPXY_VEHICLE + 8u &&
           read_mem(ctx, address + E84_CPXY_BASE_OFF_FBLOCK_ID, ids, sizeof(ids)) &&
           ids[0] == E84_CPXY_VEHICLE_FBLOCK_ID && ids[1] == E84_CPXY_VEHICLE_INST_ID_DEFAULT;
}

bool e84_hmi_vehicle_connected(e84_hmi_read_fn read_mem, void *ctx, uint32_t address) {
    uint32_t state;
    return vehicle_object(read_mem, ctx, address) &&
           read_mem(ctx, address + E84_CPXY_BASE_OFF_CONN_STATE, &state, sizeof(state)) && state == 2u;
}

static uint32_t walk_proxies(e84_hmi_read_fn read_mem, void *ctx,
                             bool (*match)(e84_hmi_read_fn, void *, uint32_t)) {
    uint32_t node;
    if (!read_mem(ctx, E84_VA_SVC_CREATED_PROXIES, &node, sizeof(node))) return 0;
    for (unsigned i = 0; i < 64 && node != 0u && (node & 3u) == 0u; ++i) {
        uint32_t words[3];
        if (!read_mem(ctx, node, words, sizeof(words))) break;
        if (match(read_mem, ctx, words[2])) return words[2];
        if (words[0] == node) break;
        node = words[0];
    }
    return 0;
}

uint32_t e84_hmi_find_vehicle(e84_hmi_read_fn read_mem, void *ctx) {
    return walk_proxies(read_mem, ctx, e84_hmi_vehicle_connected);
}

uint32_t e84_hmi_find_vehicle_object(e84_hmi_read_fn read_mem, void *ctx) {
    return walk_proxies(read_mem, ctx, vehicle_object);
}

uint32_t e84_hmi_vehicle_vtable(void) {
    return (uint32_t)E84_VA_VTV_CPXY_VEHICLE + 8u;
}

unsigned e84_hmi_proxy_list(e84_hmi_read_fn read_mem, void *ctx, uint32_t *head,
                            e84_hmi_proxy_node_t *out, unsigned cap) {
    uint32_t node;
    unsigned count = 0;

    *head = 0;
    if (!read_mem(ctx, E84_VA_SVC_CREATED_PROXIES, &node, sizeof(node))) return 0;
    *head = node;

    while (count < cap && count < 64u && node != 0u && (node & 3u) == 0u) {
        e84_hmi_proxy_node_t *entry = &out[count++];
        uint32_t words[3];

        *entry = (e84_hmi_proxy_node_t){.node = node};
        if (!read_mem(ctx, node, words, sizeof(words))) break;
        entry->next = words[0];
        entry->proxy = words[2];

        if (address_ok(entry->proxy)) {
            uint8_t ids[2];
            entry->proxy_read =
                read_mem(ctx, entry->proxy, &entry->vtable, sizeof(entry->vtable)) &&
                read_mem(ctx, entry->proxy + E84_CPXY_BASE_OFF_FBLOCK_ID, ids, sizeof(ids)) &&
                read_mem(ctx, entry->proxy + E84_CPXY_BASE_OFF_CONN_STATE, &entry->conn_state,
                         sizeof(entry->conn_state));
            entry->fblock_id = entry->proxy_read ? ids[0] : 0u;
            entry->inst_id = entry->proxy_read ? ids[1] : 0u;
        }
        if (entry->next == node) break;
        node = entry->next;
    }
    return count;
}

static bool field(e84_hmi_read_fn read_mem, void *ctx, uint32_t address,
                  uint32_t vtable, uint16_t id, void *out, size_t size) {
    uint8_t bytes[E84_SUB_OFF_PAYLOAD + 6];
    uint32_t actual_vtable, valid;
    uint16_t actual_id;
    if (!read_mem(ctx, address, bytes, E84_SUB_OFF_PAYLOAD + size)) return false;
    memcpy(&actual_vtable, bytes, sizeof(actual_vtable));
    memcpy(&actual_id, bytes + E84_SUB_OFF_FKT_ID, sizeof(actual_id));
    memcpy(&valid, bytes + E84_SUB_OFF_VALID, sizeof(valid));
    if (actual_vtable != vtable + 8u || actual_id != id || valid != 1u) return false;
    memcpy(out, bytes + E84_SUB_OFF_PAYLOAD, size);
    return true;
}

unsigned e84_hmi_cache_sample(e84_hmi_cache_t *cache, e84_hmi_read_fn read_mem, void *ctx,
                             const f1_config_t *cfg, uint64_t now, bool reset_gmax,
                             telemetry_snapshot_t *snap) {
    telemetry_snapshot_t next = {0};
    unsigned fields = 0;
    if (!e84_hmi_vehicle_connected(read_mem, ctx, cache->vehicle)) {
        cache->vehicle = 0;
        cache->next_temp_ms = 0;
        *snap = (telemetry_snapshot_t){0};
        if (now < cache->retry_ms) return 0;
        cache->retry_ms = now + 1000u;
        cache->vehicle = e84_hmi_find_vehicle(read_mem, ctx);
    }
    if (!cache->vehicle) return 0;

#define READ(idx, value) \
    field(read_mem, ctx, cache->vehicle + e84_hmi_fields[idx].offset, \
          e84_hmi_fields[idx].vtable, e84_hmi_fields[idx].id, &(value), sizeof(value))

    uint16_t raw;
    if (READ(E84_HMI_F_RPM, raw) && raw < 40000u) {
        next.rpm = e84_scale_rpm_0xcbe(raw);
        next.rpm_valid = true;
        ++fields;
    }
    if (READ(E84_HMI_F_SPEED, raw) && raw < 400u * 64u) {
        next.speed_kmh = e84_scale_speed_0x621_kmh_int(raw);
        next.speed_valid = true;
        ++fields;
    }
    uint8_t pedal;
    if (READ(E84_HMI_F_THR, pedal)) {
        next.thr_pct = (uint8_t)(e84_scale_accel_pedal_0xcb9_pct(pedal) + 0.5);
        next.thr_valid = true;
        ++fields;
    }
    double angle;
    if (READ(E84_HMI_F_STEER, raw) &&
        e84_scale_steering_0x620_deg(raw, &angle)) {
        next.steer_deg_x10 = (int16_t)lround(angle * 10.0);
        next.steer_valid = true;
        ++fields;
    }
    int16_t torque;
    if (READ(E84_HMI_F_TORQUE, torque) &&
        torque > -4000 && torque < 4000) {
        int32_t torque_x10 = torque * 5;
        int32_t last = snap->torque_ema_x10;
        next.torque_raw_nm = torque / 2;
        next.torque_ema_x10 = snap->torque_valid ?
            last + (torque_x10 - last) * cfg->torque_ema_permille / 1000 : torque_x10;
        next.torque_valid = true;
        ++fields;
    }
    /* CAccelerationVehicle's two signed 12-bit channels are display-only. */
    uint16_t accel[3];
    next.g_max_x100 = reset_gmax ? 0 : snap->g_max_x100;
    if (READ(E84_HMI_F_ACCEL, accel) &&
        accel[1] != UINT16_MAX && accel[2] != UINT16_MAX) {
        next.g_lat_x100 = (int16_t)lround(e84_scale_accel_0x500_mps2((int16_t)accel[1]) * (100.0 / 9.80665));
        next.g_lon_x100 = (int16_t)lround(e84_scale_accel_0x500_mps2((int16_t)accel[2]) * (100.0 / 9.80665));
        next.g_total_x100 = (uint16_t)lround(hypot(next.g_lat_x100, next.g_lon_x100));
        if (next.g_total_x100 > next.g_max_x100) next.g_max_x100 = next.g_total_x100;
        next.g_valid = true;
        ++fields;
    }
    uint32_t gear;
    if (READ(E84_HMI_F_GEAR, gear) && gear == E84_GEARBOX_REVERSE) {
        next.gear_mode = GEAR_R;
        next.gear_valid = true;
        ++fields;
    }

    /* Slow passive cache. Do not probe a diagnostic service from the fast loop. */
    next.coolant = snap->coolant;
    next.oil = snap->oil;
    if (now >= cache->next_temp_ms) {
        cache->next_temp_ms = now + cfg->slow_period_ms;
        next.coolant.valid = false;
        next.oil.valid = false;
        uint8_t temperature[2];
        if (READ(E84_HMI_F_TEMP, temperature)) {
            if (temperature[0] != UINT8_MAX)
                next.coolant = (temp_slot_t){.value_c = e84_scale_engine_temp_0xcb8_c(temperature[0]), .valid = true};
            if (temperature[1] != UINT8_MAX)
                next.oil = (temp_slot_t){.value_c = e84_scale_engine_temp_0xcb8_c(temperature[1]), .valid = true};
        }
    }
    fields += next.coolant.valid + next.oil.valid;
#undef READ

    /* Cache reads do not establish the time of any ECU sample. In particular,
       never set gear_updated_ms or speed_updated_ms from the poll clock. */
    if (!e84_hmi_vehicle_connected(read_mem, ctx, cache->vehicle)) {
        *cache = (e84_hmi_cache_t){.retry_ms = now + 1000u};
        *snap = (telemetry_snapshot_t){0};
        return 0;
    }
    next.snapshot_ms = now;
    *snap = next;
    return fields;
}

unsigned e84_hmi_field_probe(e84_hmi_read_fn read_mem, void *ctx, uint32_t vehicle,
                             e84_hmi_field_state_t *out, unsigned cap) {
    unsigned count = 0;

    for (unsigned i = 0; i < E84_HMI_FIELD_COUNT && i < cap; ++i) {
        const e84_hmi_field_t *known = &e84_hmi_fields[i];
        e84_hmi_field_state_t *state = &out[count++];
        uint8_t bytes[E84_SUB_OFF_PAYLOAD + sizeof(state->raw)];
        uint32_t vtable, valid;
        uint16_t id;

        *state = (e84_hmi_field_state_t){
            .name = known->name, .offset = known->offset, .vtable = known->vtable,
            .id = known->id, .size = known->size,
        };
        if (!read_mem(ctx, vehicle + known->offset, bytes, E84_SUB_OFF_PAYLOAD + known->size))
            continue;

        state->read_ok = true;
        memcpy(&vtable, bytes, sizeof(vtable));
        memcpy(&id, bytes + E84_SUB_OFF_FKT_ID, sizeof(id));
        memcpy(&valid, bytes + E84_SUB_OFF_VALID, sizeof(valid));
        state->actual_vtable = vtable;
        state->actual_id = id;
        state->vtable_ok = vtable == known->vtable + 8u;
        state->id_ok = id == known->id;
        state->valid_flag = valid == 1u;
        memcpy(state->raw, bytes + E84_SUB_OFF_PAYLOAD, known->size);
    }
    return count;
}

#ifdef __QNXNTO__
static void bound_proc_io(void) {
    const uint64_t timeout_ns = 5000000u;
    (void)TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY,
                       NULL, &timeout_ns, NULL);
}

bool e84_hmi_as_open(e84_hmi_as_t *as, long pid) {
    char path[48];
    as->fd = -1;
    snprintf(path, sizeof(path), "/proc/%ld/as", pid);
    bound_proc_io();
    as->fd = open(path, O_RDONLY);
    return as->fd >= 0;
}

void e84_hmi_as_close(e84_hmi_as_t *as) {
    if (as->fd >= 0) close(as->fd);
    as->fd = -1;
}

bool e84_hmi_as_read(void *ctx, uint32_t address, void *out, size_t size) {
    e84_hmi_as_t *as = ctx;
    if (as->fd < 0) return false;
    bound_proc_io();
    if (lseek64(as->fd, (off64_t)address, SEEK_SET) != (off64_t)address) return false;
    bound_proc_io();
    return read(as->fd, out, size) == (ssize_t)size;
}
#else
bool e84_hmi_as_open(e84_hmi_as_t *as, long pid) {
    (void)pid;
    as->fd = -1;
    return false;
}

void e84_hmi_as_close(e84_hmi_as_t *as) {
    as->fd = -1;
}

bool e84_hmi_as_read(void *ctx, uint32_t address, void *out, size_t size) {
    (void)ctx;
    (void)address;
    (void)out;
    (void)size;
    return false;
}
#endif
