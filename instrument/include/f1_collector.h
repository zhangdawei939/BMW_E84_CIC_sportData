#ifndef E84_F1_COLLECTOR_H
#define E84_F1_COLLECTOR_H

#include "f1_types.h"
#include "f1_config.h"
#include "mem_pool.h"
#include "hal_cic.h"

#define WHEEL_HIST_CAP 32u

typedef struct {
    uint16_t kmh_x10;
    uint64_t ts_ms;
} wheel_sample_t;

typedef struct {
    telemetry_snapshot_t work;
    uint64_t kcan_rx_count;
    uint64_t uds_ok_count;
    uint64_t uds_blocked_count;
    uint64_t uds_err_count;
    uint64_t last_uds_ms;
    bool     uds_ever_polled;
    bool     uds_poll_oil_next;   /* Alternates IAT & Oil fallback within strict 1.0 Hz budget (D15) */
    bool     ema_init;
    /* 200ms sliding window for 100Hz 0x0CE wheel-speed longitudinal G fallback (D06) */
    wheel_sample_t wheel_hist[WHEEL_HIST_CAP];
    uint32_t       wheel_head;
    uint32_t       wheel_count;
    uint64_t       last_wheel_ms;
    uint64_t       last_pdc_ts_ms;
    uint64_t       last_gear_ts_ms;
    bool           oil_from_uds;
    /* Lock-free atomic cross-thread control channels from UI thread (D05) */
    uint32_t       reset_gmax_req;
    uint32_t       atomic_bus_mode;
} f1_collector_t;

void       f1_collector_init(f1_collector_t *col, telemetry_pool_t *pool);
void       f1_collector_request_gmax_reset(f1_collector_t *col);
void       f1_collector_set_bus_mode(f1_collector_t *col, bus_mode_t mode);
bus_mode_t f1_collector_get_bus_mode(const f1_collector_t *col);
void       f1_collector_decode_kcan(f1_collector_t *col, const f1_config_t *cfg, const kcan_msg_t *msg);
uds_res_t  f1_collector_uds_query_safe(f1_collector_t *col, uds_req_t *req);
void       f1_collector_step(f1_collector_t *col, const f1_config_t *cfg, telemetry_pool_t *pool, uint64_t now_ms);
void       f1_collector_apply_timeouts(f1_collector_t *col, const f1_config_t *cfg, uint64_t now_ms);

#endif /* E84_F1_COLLECTOR_H */
