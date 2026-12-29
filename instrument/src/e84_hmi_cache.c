#include "e84_hmi_cache.h"
#include "../../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h"
#include <math.h>
#include <string.h>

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

static bool vehicle_connected(e84_hmi_read_fn read_mem, void *ctx, uint32_t address) {
    uint32_t vtable, state;
    uint8_t ids[2];
    return address_ok(address) && read_mem(ctx, address, &vtable, sizeof(vtable)) &&
           vtable == E84_VA_VTV_CPXY_VEHICLE + 8u &&
           read_mem(ctx, address + E84_CPXY_BASE_OFF_FBLOCK_ID, ids, sizeof(ids)) &&
           ids[0] == E84_CPXY_VEHICLE_FBLOCK_ID && ids[1] == E84_CPXY_VEHICLE_INST_ID_DEFAULT &&
           read_mem(ctx, address + E84_CPXY_BASE_OFF_CONN_STATE, &state, sizeof(state)) && state == 2u;
}

static uint32_t find_vehicle(e84_hmi_read_fn read_mem, void *ctx) {
    uint32_t node;
    if (!read_mem(ctx, E84_VA_SVC_CREATED_PROXIES, &node, sizeof(node))) return 0;
    for (unsigned i = 0; i < 64 && address_ok(node); ++i) {
        uint32_t words[3];
        if (!read_mem(ctx, node, words, sizeof(words))) break;
        if (vehicle_connected(read_mem, ctx, words[2])) return words[2];
        if (words[0] == node) break;
        node = words[0];
    }
    return 0;
}

/* Vtable addresses are from the Build 72 CPxyVehicle symbol map. */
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
    if (!vehicle_connected(read_mem, ctx, cache->vehicle)) {
        cache->vehicle = 0;
        cache->next_temp_ms = 0;
        *snap = (telemetry_snapshot_t){0};
        if (now < cache->retry_ms) return 0;
        cache->retry_ms = now + 1000u;
        cache->vehicle = find_vehicle(read_mem, ctx);
    }
    if (!cache->vehicle) return 0;

#define READ(off, vt, id, value) \
    field(read_mem, ctx, cache->vehicle + (off), (vt), (id), &(value), sizeof(value))

    uint16_t raw;
    if (READ(E84_VEH_OFF_ENGINE_SPEED, 0x092370a8u, 0xcbeu, raw) && raw < 40000u) {
        next.rpm = e84_scale_rpm_0xcbe(raw);
        next.rpm_valid = true;
        ++fields;
    }
    if (READ(E84_VEH_OFF_CAR_SPEED2, 0x092388d4u, 0x621u, raw) && raw < 400u * 64u) {
        next.speed_kmh = e84_scale_speed_0x621_kmh_int(raw);
        next.speed_valid = true;
        ++fields;
    }
    uint8_t pedal;
    if (READ(E84_VEH_OFF_ANGLE_ACCEL_PEDAL, 0x092371fcu, 0xcb9u, pedal)) {
        next.thr_pct = (uint8_t)(e84_scale_accel_pedal_0xcb9_pct(pedal) + 0.5);
        next.thr_valid = true;
        ++fields;
    }
    double angle;
    if (READ(E84_VEH_OFF_STEERING_ANGLE_DRIVER, 0x09238918u, 0x620u, raw) &&
        e84_scale_steering_0x620_deg(raw, &angle)) {
        next.steer_deg_x10 = (int16_t)lround(angle * 10.0);
        next.steer_valid = true;
        ++fields;
    }
    int16_t torque;
    if (READ(E84_VEH_OFF_ACTUAL_VALUE_TORQUE, 0x09236dbcu, 0xccbu, torque) &&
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
    if (READ(E84_VEH_OFF_ACCEL_VEHICLE, 0x09238ab0u, 0x500u, accel) &&
        accel[1] != UINT16_MAX && accel[2] != UINT16_MAX) {
        next.g_lat_x100 = (int16_t)lround(e84_scale_accel_0x500_mps2((int16_t)accel[1]) * (100.0 / 9.80665));
        next.g_lon_x100 = (int16_t)lround(e84_scale_accel_0x500_mps2((int16_t)accel[2]) * (100.0 / 9.80665));
        next.g_total_x100 = (uint16_t)lround(hypot(next.g_lat_x100, next.g_lon_x100));
        if (next.g_total_x100 > next.g_max_x100) next.g_max_x100 = next.g_total_x100;
        next.g_valid = true;
        ++fields;
    }
    uint32_t gear;
    if (READ(E84_VEH_OFF_GEAR_BOX, 0x09239000u, 0x228u, gear) && gear == E84_GEARBOX_REVERSE) {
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
        if (READ(E84_VEH_OFF_ENGINE_TEMPERATURE, 0x09237240u, 0xcb8u, temperature)) {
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
    if (!vehicle_connected(read_mem, ctx, cache->vehicle)) {
        *cache = (e84_hmi_cache_t){.retry_ms = now + 1000u};
        *snap = (telemetry_snapshot_t){0};
        return 0;
    }
    next.snapshot_ms = now;
    *snap = next;
    return fields;
}
