#ifndef E84_MEM_POOL_H
#define E84_MEM_POOL_H

#include "f1_types.h"

/*
 * Wait-Free SPSC Triple-Buffer Memory Pool (Zero-Mutex, Zero-Race, Zero-Torn-Read).
 * - Producer (Bus Collector Thread) owns `write_idx` exclusively.
 * - Consumer (UI Render Thread) owns `read_idx` exclusively.
 * - `shared_idx` (32-bit atomic) holds the middle handoff slot + NEW_DATA bit (0x80000000u).
 *   Atomic exchange swaps ownership in O(1) with zero locks and zero possibility of
 *   the producer overwriting a slot while the consumer is copying it, even at >1MHz.
 * - `swap_count` is strictly 32-bit atomic for native Renesas SH7785 (SH-4) compatibility
 *   without requiring libatomic 64-bit helpers (__atomic_*_8).
 */
#define MEM_POOL_NEW_FLAG 0x80000000u

typedef struct {
    telemetry_snapshot_t slots[3];
    uint32_t             write_idx;   /* Producer-private */
    uint32_t             read_idx;    /* Consumer-private */
    uint32_t             shared_idx;  /* Atomic handoff slot | NEW_FLAG */
    uint32_t             swap_count;  /* 32-bit native SH-4 atomic commit counter */
} telemetry_pool_t;

void mem_pool_init(telemetry_pool_t *pool);

/* Writer API (Collector Thread only) */
telemetry_snapshot_t *mem_pool_begin_write(telemetry_pool_t *pool);
void                  mem_pool_commit_write(telemetry_pool_t *pool);

/* Reader API (UI Render Thread only — non-blocking, wait-free) */
void                  mem_pool_read_snapshot(telemetry_pool_t *pool, telemetry_snapshot_t *out);
uint64_t              mem_pool_get_swap_count(const telemetry_pool_t *pool);

#endif /* E84_MEM_POOL_H */
