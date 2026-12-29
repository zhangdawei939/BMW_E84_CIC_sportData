#include "e84_hmi_cache.h"
#include "../../docs/research/e84-passive-telemetry/e84_telemetry_probe_spec.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

enum { NODE = 0x10000000u, VEHICLE = 0x10001000u };

typedef struct {
    uint8_t elf[28];
    char build[sizeof("B1203-490-1143A Build 72 - Rev:66393(+LC)  2011/10/21 15:40:11")];
    uint8_t getter[8];
    uint32_t head;
    uint32_t node[3];
    uint8_t vehicle[E84_CPXY_VEHICLE_SIZE];
    uint32_t unreadable;
} fixture_t;

static bool read_fixture(void *ctx, uint32_t address, void *out, size_t size) {
    fixture_t *f = ctx;
    if (address == f->unreadable) return false;
    const void *data = NULL;
    if (address == E84_HMIMAIN_RX_BASE && size == sizeof(f->elf)) data = f->elf;
    if (address == 0x0913923cu && size == sizeof(f->build)) data = f->build;
    if (address == 0x08ce0cccu && size == sizeof(f->getter)) data = f->getter;
    if (address == E84_VA_SVC_CREATED_PROXIES && size == sizeof(f->head)) data = &f->head;
    if (address == NODE && size == sizeof(f->node)) data = f->node;
    if (address >= VEHICLE && address - VEHICLE < sizeof(f->vehicle) &&
        size <= sizeof(f->vehicle) - (address - VEHICLE)) data = f->vehicle + (address - VEHICLE);
    if (!data) return false;
    memcpy(out, data, size);
    return true;
}

static void put16(uint8_t *at, uint16_t value) { memcpy(at, &value, sizeof(value)); }
static void put32(uint8_t *at, uint32_t value) { memcpy(at, &value, sizeof(value)); }

static uint8_t *field(fixture_t *f, size_t offset, uint32_t vtable, uint16_t id) {
    uint8_t *sub = f->vehicle + offset;
    put32(sub, vtable + 8u);
    put16(sub + E84_SUB_OFF_FKT_ID, id);
    put32(sub + E84_SUB_OFF_VALID, 1u);
    return sub + E84_SUB_OFF_PAYLOAD;
}

int main(void) {
    fixture_t f = {
        .elf = {0x7f, 'E', 'L', 'F', 1, 1, 1, [16] = 2, [18] = 42},
        .build = "B1203-490-1143A Build 72 - Rev:66393(+LC)  2011/10/21 15:40:11",
        .getter = {0x86, 0x2f, 0xc6, 0x2f, 0xe6, 0x2f, 0xcb, 0xff},
        .head = NODE, .node = {0, 0, VEHICLE},
    };
    put32(f.elf + 24, E84_HMIMAIN_ENTRY);
    assert(e84_hmi_build72(read_fixture, &f));
    f.elf[5] = 2;
    assert(!e84_hmi_build72(read_fixture, &f));
    f.elf[5] = 1;
    f.build[0] = 'X';
    assert(!e84_hmi_build72(read_fixture, &f));
    f.build[0] = 'B';
    f.getter[7] = 0;
    assert(!e84_hmi_build72(read_fixture, &f));

    put32(f.vehicle, E84_VA_VTV_CPXY_VEHICLE + 8u);
    f.vehicle[E84_CPXY_BASE_OFF_FBLOCK_ID] = E84_CPXY_VEHICLE_FBLOCK_ID;
    put32(f.vehicle + E84_CPXY_BASE_OFF_CONN_STATE, 2u);
    put16(field(&f, E84_VEH_OFF_ENGINE_SPEED, 0x092370a8u, 0xcbeu), 12000u);
    put16(field(&f, E84_VEH_OFF_CAR_SPEED2, 0x092388d4u, 0x621u), 6401u);
    *field(&f, E84_VEH_OFF_ANGLE_ACCEL_PEDAL, 0x092371fcu, 0xcb9u) = 128u;
    put16(field(&f, E84_VEH_OFF_STEERING_ANGLE_DRIVER, 0x09238918u, 0x620u), 34000u);
    uint8_t *torque = field(&f, E84_VEH_OFF_ACTUAL_VALUE_TORQUE, 0x09236dbcu, 0xccbu);
    put16(torque, (uint16_t)-121);
    uint8_t *accel = field(&f, E84_VEH_OFF_ACCEL_VEHICLE, 0x09238ab0u, 0x500u);
    put16(accel + 2, 0x0f38u); /* -200 * 0.025 m/s² */
    put16(accel + 4, 400u);
    uint8_t *gear = field(&f, E84_VEH_OFF_GEAR_BOX, 0x09239000u, 0x228u);
    put32(gear, E84_GEARBOX_REVERSE);
    uint8_t *temp = field(&f, E84_VEH_OFF_ENGINE_TEMPERATURE, 0x09237240u, 0xcb8u);
    temp[0] = 138u;
    temp[1] = 158u;

    f1_config_t cfg;
    f1_config_defaults(&cfg);
    e84_hmi_cache_t cache = {0};
    telemetry_snapshot_t snap = {0};
    assert(e84_hmi_cache_sample(&cache, read_fixture, &f, &cfg, 1000u, false, &snap) == 9);
    assert(snap.rpm_valid && snap.rpm == 3000 && snap.speed_valid && snap.speed_kmh == 100);
    assert(snap.thr_valid && snap.thr_pct == 50 && snap.steer_valid && snap.steer_deg_x10 == 542);
    assert(snap.torque_valid && snap.torque_raw_nm == -60 && snap.torque_ema_x10 == -605);
    assert(snap.g_valid && snap.g_lat_x100 == -51 && snap.g_lon_x100 == 102 && snap.g_max_x100 == 114);
    assert(snap.gear_valid && snap.gear_mode == GEAR_R && !snap.reverse_latched && snap.gear_num == 0);
    assert(snap.coolant.valid && snap.coolant.value_c == 90 && snap.oil.valid && snap.oil.value_c == 110);
    assert(!snap.brk_valid && !snap.iat.valid && !snap.pdc_active);
    assert(!snap.speed_updated_ms && !snap.gear_updated_ms && !snap.pdc_updated_ms);
    assert(!snap.rpm_updated_ms && !snap.g_updated_ms && !snap.coolant.updated_ms && !snap.oil.updated_ms);

    e84_hmi_field_state_t states[E84_HMI_FIELD_COUNT];
    e84_hmi_proxy_node_t proxies[4];
    uint32_t head = 0;
    uint8_t expect[8];
    assert(e84_hmi_find_vehicle(read_fixture, &f) == VEHICLE);
    assert(e84_hmi_vehicle_connected(read_fixture, &f, VEHICLE));

    assert(e84_hmi_vehicle_vtable() == E84_VA_VTV_CPXY_VEHICLE + 8u);
    assert(e84_hmi_proxy_list(read_fixture, &f, &head, proxies, 4) == 1);
    assert(head == NODE && proxies[0].node == NODE && proxies[0].next == 0 &&
           proxies[0].proxy == VEHICLE && proxies[0].proxy_read &&
           proxies[0].vtable == E84_VA_VTV_CPXY_VEHICLE + 8u &&
           proxies[0].fblock_id == E84_CPXY_VEHICLE_FBLOCK_ID &&
           proxies[0].inst_id == E84_CPXY_VEHICLE_INST_ID_DEFAULT &&
           proxies[0].conn_state == 2u);
    f.head = 0;
    assert(e84_hmi_proxy_list(read_fixture, &f, &head, proxies, 4) == 0 && head == 0);
    f.head = NODE;
    f.unreadable = E84_VA_SVC_CREATED_PROXIES;
    assert(e84_hmi_proxy_list(read_fixture, &f, &head, proxies, 4) == 0 && head == 0);
    f.unreadable = 0;
    f.node[2] = 0;
    assert(e84_hmi_proxy_list(read_fixture, &f, &head, proxies, 4) == 1);
    assert(proxies[0].proxy == 0 && !proxies[0].proxy_read);
    f.node[2] = VEHICLE;

    assert(e84_hmi_find_vehicle_object(read_fixture, &f) == VEHICLE);
    put32(f.vehicle + E84_CPXY_BASE_OFF_CONN_STATE, 0);
    assert(e84_hmi_find_vehicle(read_fixture, &f) == 0);
    assert(e84_hmi_find_vehicle_object(read_fixture, &f) == VEHICLE);
    f.vehicle[E84_CPXY_BASE_OFF_FBLOCK_ID] = 0x06;
    assert(e84_hmi_find_vehicle_object(read_fixture, &f) == 0);
    f.vehicle[E84_CPXY_BASE_OFF_FBLOCK_ID] = E84_CPXY_VEHICLE_FBLOCK_ID;
    put32(f.vehicle + E84_CPXY_BASE_OFF_CONN_STATE, 2u);
    assert(e84_hmi_find_vehicle(read_fixture, &f) == VEHICLE);

    assert(e84_hmi_field_probe(read_fixture, &f, VEHICLE, states, E84_HMI_FIELD_COUNT) ==
           E84_HMI_FIELD_COUNT);
    for (unsigned i = 0; i < E84_HMI_FIELD_COUNT; ++i) {
        assert(states[i].name && states[i].size >= 1 && states[i].size <= sizeof(states[i].raw));
        assert(states[i].read_ok && states[i].vtable_ok && states[i].id_ok && states[i].valid_flag);
        assert(states[i].actual_vtable == e84_hmi_fields[i].vtable + 8u);
        assert(states[i].actual_id == e84_hmi_fields[i].id);
    }
    put16(expect, 12000u);
    assert(memcmp(states[E84_HMI_F_RPM].raw, expect, 2) == 0);
    put16(expect, 6401u);
    assert(memcmp(states[E84_HMI_F_SPEED].raw, expect, 2) == 0);
    expect[0] = 128u;
    assert(memcmp(states[E84_HMI_F_THR].raw, expect, 1) == 0);
    put16(expect, 34000u);
    assert(memcmp(states[E84_HMI_F_STEER].raw, expect, 2) == 0);
    put16(expect, (uint16_t)-121);
    assert(memcmp(states[E84_HMI_F_TORQUE].raw, expect, 2) == 0);
    put32(expect, E84_GEARBOX_REVERSE);
    assert(memcmp(states[E84_HMI_F_GEAR].raw, expect, 4) == 0);
    expect[0] = 138u;
    expect[1] = 158u;
    assert(memcmp(states[E84_HMI_F_TEMP].raw, expect, 2) == 0);
    assert(states[E84_HMI_F_ACCEL].size == 6);

    temp[1] = UINT8_MAX;
    put16(accel + 2, 0);
    put16(accel + 4, 16);
    put16(torque, 0);
    put32(gear, 3u);
    assert(e84_hmi_cache_sample(&cache, read_fixture, &f, &cfg, 1016u, false, &snap) == 8);
    assert(snap.oil.valid && !snap.gear_valid && snap.g_total_x100 == 4 && snap.g_max_x100 == 114);
    assert(snap.torque_ema_x10 == -454);

    f.unreadable = VEHICLE + E84_VEH_OFF_ENGINE_SPEED;
    put32(f.vehicle + E84_VEH_OFF_CAR_SPEED2, 0);
    put16(f.vehicle + E84_VEH_OFF_ANGLE_ACCEL_PEDAL + E84_SUB_OFF_FKT_ID, 0);
    put32(f.vehicle + E84_VEH_OFF_STEERING_ANGLE_DRIVER + E84_SUB_OFF_VALID, 0);
    assert(e84_hmi_cache_sample(&cache, read_fixture, &f, &cfg, 2000u, true, &snap) == 3);
    assert(!snap.rpm_valid && !snap.speed_valid && !snap.thr_valid && !snap.steer_valid && !snap.oil.valid);
    assert(snap.coolant.valid && snap.g_max_x100 == 4);

    assert(e84_hmi_field_probe(read_fixture, &f, VEHICLE, states, E84_HMI_FIELD_COUNT) ==
           E84_HMI_FIELD_COUNT);
    assert(!states[E84_HMI_F_RPM].read_ok);
    assert(states[E84_HMI_F_SPEED].read_ok && !states[E84_HMI_F_SPEED].vtable_ok &&
           states[E84_HMI_F_SPEED].id_ok && states[E84_HMI_F_SPEED].valid_flag);
    assert(states[E84_HMI_F_THR].read_ok && states[E84_HMI_F_THR].vtable_ok &&
           !states[E84_HMI_F_THR].id_ok && states[E84_HMI_F_THR].valid_flag);
    assert(states[E84_HMI_F_STEER].read_ok && states[E84_HMI_F_STEER].vtable_ok &&
           states[E84_HMI_F_STEER].id_ok && !states[E84_HMI_F_STEER].valid_flag);

    put32(f.vehicle + E84_CPXY_BASE_OFF_CONN_STATE, 0);
    assert(e84_hmi_cache_sample(&cache, read_fixture, &f, &cfg, 2016u, false, &snap) == 0);
    assert(!snap.coolant.valid && !snap.g_valid && !snap.torque_valid && snap.g_max_x100 == 0);
    put32(f.vehicle + E84_CPXY_BASE_OFF_CONN_STATE, 2u);
    assert(e84_hmi_cache_sample(&cache, read_fixture, &f, &cfg, 3016u, false, &snap) == 3);
    puts("Build 72 HMI cache fixtures passed");
    return 0;
}
