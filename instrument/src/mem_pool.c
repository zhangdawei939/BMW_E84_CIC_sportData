#include "mem_pool.h"
#include "hal_cic.h"
#include <string.h>

void mem_pool_init(telemetry_pool_t *pool) {
    if (!pool) return;
    memset(pool, 0, sizeof(*pool));
    pool->write_idx = 0u;
    pool->read_idx  = 2u;
    __atomic_store_n(&pool->shared_idx, 1u, __ATOMIC_RELEASE);
    __atomic_store_n(&pool->swap_count, 0u, __ATOMIC_RELEASE);
}

telemetry_snapshot_t *mem_pool_begin_write(telemetry_pool_t *pool) {
    if (!pool) return NULL;
    return &pool->slots[pool->write_idx];
}

void mem_pool_commit_write(telemetry_pool_t *pool) {
    uint32_t prev;
    if (!pool) return;
    prev = __atomic_exchange_n(&pool->shared_idx,
                               pool->write_idx | MEM_POOL_NEW_FLAG,
                               __ATOMIC_ACQ_REL);
    pool->write_idx = prev & 3u;
    __atomic_fetch_add(&pool->swap_count, 1u, __ATOMIC_RELEASE);
}

void mem_pool_read_snapshot(telemetry_pool_t *pool, telemetry_snapshot_t *out) {
    uint32_t cur;
    if (!pool || !out) return;
    cur = __atomic_load_n(&pool->shared_idx, __ATOMIC_ACQUIRE);
    if ((cur & MEM_POOL_NEW_FLAG) != 0u) {
        uint32_t prev = __atomic_exchange_n(&pool->shared_idx,
                                            pool->read_idx,
                                            __ATOMIC_ACQ_REL);
        pool->read_idx = prev & 3u;
    }
    *out = pool->slots[pool->read_idx];
    /* R2-01: Merge zero-delay out-of-band safety priority latch (immune to UDS I/O stalls) */
    if (cic_bus_oob_pdc_active())  out->pdc_active      = true;
    if (cic_bus_oob_rev_latched()) out->reverse_latched = true;
}

uint64_t mem_pool_get_swap_count(const telemetry_pool_t *pool) {
    if (!pool) return 0u;
    return (uint64_t)__atomic_load_n(&pool->swap_count, __ATOMIC_ACQUIRE);
}
