#ifndef E84_PROBE_DISPLAY_H
#define E84_PROBE_DISPLAY_H

#include "e84_shm_telemetry.h"

static inline bool e84_probe_fresh(uint64_t sample, uint64_t now, uint64_t max_age)
{
    return sample != 0 && sample <= now && now - sample <= max_age;
}

static inline bool e84_probe_parked(const e84_telemetry_read_t *tr, uint64_t now)
{
    const telemetry_snapshot_t *s = &tr->snap;
    return tr->source_tag == E84_SRC_REAL_KCAN && tr->bus_mode == BUS_MODE_PASSIVE_KCAN &&
           tr->backend_pid > 1 && tr->backend_pid <= INT32_MAX &&
           e84_shm_is_fresh(tr, (uint32_t)now, 1500) &&
           s->gear_valid && s->gear_mode == GEAR_P && !s->reverse_latched &&
           s->speed_valid && s->speed_kmh == 0 && !s->pdc_active &&
           (tr->safety_flags & E84_SAFETY_EXACT_ZERO_SPEED) != 0 &&
           e84_probe_fresh(s->gear_updated_ms, now, 1500) &&
           e84_probe_fresh(s->speed_updated_ms, now, 1500) &&
           e84_probe_fresh(s->pdc_updated_ms, now, 3500);
}

#endif
