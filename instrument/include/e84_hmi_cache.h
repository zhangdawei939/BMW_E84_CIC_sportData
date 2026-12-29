#ifndef E84_HMI_CACHE_H
#define E84_HMI_CACHE_H

#include "f1_config.h"

typedef bool (*e84_hmi_read_fn)(void *ctx, uint32_t address, void *out, size_t size);

typedef struct {
    uint32_t vehicle;
    uint64_t retry_ms;
    uint64_t next_temp_ms;
} e84_hmi_cache_t;

bool e84_hmi_build72(e84_hmi_read_fn read_mem, void *ctx);
unsigned e84_hmi_cache_sample(e84_hmi_cache_t *cache, e84_hmi_read_fn read_mem, void *ctx,
                             const f1_config_t *cfg, uint64_t now, bool reset_gmax,
                             telemetry_snapshot_t *snap);

#endif
