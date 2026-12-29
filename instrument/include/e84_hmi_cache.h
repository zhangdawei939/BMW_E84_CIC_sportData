#ifndef E84_HMI_CACHE_H
#define E84_HMI_CACHE_H

#include "f1_config.h"

typedef bool (*e84_hmi_read_fn)(void *ctx, uint32_t address, void *out, size_t size);

typedef struct {
    uint32_t vehicle;
    uint64_t retry_ms;
    uint64_t next_temp_ms;
} e84_hmi_cache_t;

typedef struct {
    const char *name;
    uint32_t offset;
    uint32_t vtable;
    uint16_t id;
    uint8_t  size;
} e84_hmi_field_t;

enum {
    E84_HMI_F_RPM = 0,
    E84_HMI_F_SPEED,
    E84_HMI_F_THR,
    E84_HMI_F_STEER,
    E84_HMI_F_TORQUE,
    E84_HMI_F_ACCEL,
    E84_HMI_F_GEAR,
    E84_HMI_F_TEMP,
    E84_HMI_FIELD_COUNT
};

extern const e84_hmi_field_t e84_hmi_fields[E84_HMI_FIELD_COUNT];

typedef struct {
    const char *name;
    uint32_t offset;
    uint32_t vtable;
    uint16_t id;
    uint8_t  size;
    bool     read_ok;
    bool     vtable_ok;
    bool     id_ok;
    bool     valid_flag;
    uint32_t actual_vtable;
    uint16_t actual_id;
    uint8_t  raw[8];
} e84_hmi_field_state_t;

typedef struct {
    int fd;
} e84_hmi_as_t;

typedef struct {
    uint32_t node;
    uint32_t next;
    uint32_t proxy;
    bool     proxy_read;
    uint32_t vtable;
    uint8_t  fblock_id;
    uint8_t  inst_id;
    uint32_t conn_state;
} e84_hmi_proxy_node_t;

bool e84_hmi_build72(e84_hmi_read_fn read_mem, void *ctx);
unsigned e84_hmi_cache_sample(e84_hmi_cache_t *cache, e84_hmi_read_fn read_mem, void *ctx,
                             const f1_config_t *cfg, uint64_t now, bool reset_gmax,
                             telemetry_snapshot_t *snap);

uint32_t e84_hmi_find_vehicle(e84_hmi_read_fn read_mem, void *ctx);
bool e84_hmi_vehicle_connected(e84_hmi_read_fn read_mem, void *ctx, uint32_t vehicle);

/* CPxyVehicle object even when its connection state is not "connected"; read-only structural use. */
uint32_t e84_hmi_find_vehicle_object(e84_hmi_read_fn read_mem, void *ctx);

/* Expected CPxyVehicle vtable pointer as stored in a live object. */
uint32_t e84_hmi_vehicle_vtable(void);

/* Read-only dump of CSvcFactory::m_CreatedProxies, used when no vehicle is found. */
unsigned e84_hmi_proxy_list(e84_hmi_read_fn read_mem, void *ctx, uint32_t *head,
                            e84_hmi_proxy_node_t *out, unsigned cap);

/* Reports the raw subobject state of every known field instead of a scaled snapshot. */
unsigned e84_hmi_field_probe(e84_hmi_read_fn read_mem, void *ctx, uint32_t vehicle,
                             e84_hmi_field_state_t *out, unsigned cap);

bool e84_hmi_as_open(e84_hmi_as_t *as, long pid);
void e84_hmi_as_close(e84_hmi_as_t *as);
bool e84_hmi_as_read(void *ctx, uint32_t address, void *out, size_t size);

#endif
