#include "f1_collector.h"
#include <math.h>
#include <string.h>

/*
 * Strict read-only UDS allowlist (R2-10):
 * ONLY strictly read-only services with exact length & subfunction validation.
 * 0x2C removed (not required for read-only telemetry).
 */
bool cic_bus_uds_allowlist_ok(const uint8_t *req, uint8_t len) {
    if (!req || len < 2u || len > 8u) return false;
    switch (req[0]) {
        case 0x22u: /* ReadDataByIdentifier: 1 SID + N*2B DIDs (odd len: 3, 5, or 7) */
            return (len == 3u || len == 5u || len == 7u);
        case 0x1Au: /* ReadEcuIdentification: 1 SID + 1B option */
        case 0x21u: /* ReadDataByLocalIdentifier: 1 SID + 1B local ID */
            return (len == 2u);
        case 0x3Eu: /* TesterPresent: 1 SID + subfunction 0x00 or 0x80 only */
            return (len == 2u && (req[1] == 0x00u || req[1] == 0x80u));
        default:
            return false;
    }
}

void f1_collector_init(f1_collector_t *col, telemetry_pool_t *pool) {
    if (col) {
        memset(col, 0, sizeof(*col));
        __atomic_store_n(&col->reset_gmax_req, 0u, __ATOMIC_RELEASE);
        __atomic_store_n(&col->atomic_bus_mode, (uint32_t)BUS_MODE_PASSIVE_KCAN, __ATOMIC_RELEASE);
    }
    if (pool) mem_pool_init(pool);
}

void f1_collector_request_gmax_reset(f1_collector_t *col) {
    if (col) __atomic_store_n(&col->reset_gmax_req, 1u, __ATOMIC_RELEASE);
}

/* R2-09: Strict enum validation -> invalid mode forces fail-closed PASSIVE_KCAN */
void f1_collector_set_bus_mode(f1_collector_t *col, bus_mode_t mode) {
    uint32_t safe = (mode == BUS_MODE_HYBRID_UDS)
                    ? (uint32_t)BUS_MODE_HYBRID_UDS
                    : (uint32_t)BUS_MODE_PASSIVE_KCAN;
    if (col) __atomic_store_n(&col->atomic_bus_mode, safe, __ATOMIC_RELEASE);
}

bus_mode_t f1_collector_get_bus_mode(const f1_collector_t *col) {
    uint32_t v;
    if (!col) return BUS_MODE_PASSIVE_KCAN;
    v = __atomic_load_n(&col->atomic_bus_mode, __ATOMIC_ACQUIRE);
    return (v == (uint32_t)BUS_MODE_HYBRID_UDS) ? BUS_MODE_HYBRID_UDS : BUS_MODE_PASSIVE_KCAN;
}

uds_res_t f1_collector_uds_query_safe(f1_collector_t *col, uds_req_t *req) {
    uds_res_t res;
    if (!col || !req) return UDS_NEG_RESP;
    if (!cic_bus_uds_allowlist_ok(req->req, req->req_len)) {
        col->uds_blocked_count++;
        return UDS_BLOCKED_WRITE;
    }
    res = cic_bus_uds_query(req);
    if (res == UDS_OK) col->uds_ok_count++;
    else if (res == UDS_BLOCKED_WRITE) col->uds_blocked_count++;
    else col->uds_err_count++;
    return res;
}

static void recompute_g_total(telemetry_snapshot_t *w) {
    double lat = (double)w->g_lat_x100;
    double lon = (double)w->g_lon_x100;
    double mag = sqrt(lat * lat + lon * lon);
    if (mag > 500.0) mag = 500.0;
    w->g_total_x100 = (uint16_t)(mag + 0.5);
    if (w->g_total_x100 > w->g_max_x100) {
        w->g_max_x100 = w->g_total_x100;
    }
}

void f1_collector_decode_kcan(f1_collector_t *col, const f1_config_t *cfg, const kcan_msg_t *msg) {
    telemetry_snapshot_t *w;
    const uint8_t *d;
    uint64_t ts;
    if (!col || !cfg || !msg) return;
    w  = &col->work;
    d  = msg->data;
    ts = msg->ts_ms;
    col->kcan_rx_count++;

    switch (msg->can_id) {
        case KCAN_ID_RPM_THR: {
            if (msg->dlc < 6u) return;
            {
                uint16_t raw_rpm = (uint16_t)(((uint16_t)d[5] << 8) | d[4]);
                uint16_t rpm = (uint16_t)(raw_rpm >> 2);
                if (rpm <= 9000u) {
                    w->rpm = rpm;
                    w->rpm_valid = true;
                    w->rpm_updated_ms = ts;
                }
            }
            if (d[3] != 0xFFu) {
                uint32_t pct = ((uint32_t)d[3] * 100u + 127u) / 254u;
                if (pct > 100u) pct = 100u;
                w->thr_pct = (uint8_t)pct;
                w->thr_valid = true;
                w->thr_updated_ms = ts;
            }
            break;
        }

        case KCAN_ID_TRQ_BRK: {
            if (msg->dlc < 8u) return;
            {
                int32_t raw12 = (int32_t)(((uint16_t)d[2] << 4) | ((uint16_t)d[1] >> 4));
                int32_t raw_x10, alpha;
                if (raw12 & 0x800) raw12 -= 4096;
                w->torque_raw_nm = (int16_t)(raw12 / 2);
                raw_x10 = raw12 * 5;
                alpha = (int32_t)cfg->torque_ema_permille;
                if (!col->ema_init) {
                    w->torque_ema_x10 = raw_x10;
                    col->ema_init = true;
                } else {
                    w->torque_ema_x10 = (alpha * raw_x10 + (1000 - alpha) * w->torque_ema_x10) / 1000;
                }
                w->torque_valid = true;
                w->torque_updated_ms = ts;
            }
            w->brk_active = ((d[7] & 0x10u) != 0u);
            w->brk_valid = true;
            w->brk_updated_ms = ts;
            break;
        }

        case KCAN_ID_SPEED: {
            if (msg->dlc < 2u) return;
            {
                uint16_t raw = (uint16_t)(((uint16_t)(d[1] & 0x0Fu) << 8) | d[0]);
                uint16_t kmh = (uint16_t)(raw / 10u);
                if (kmh <= 320u) {
                    w->speed_kmh = kmh;
                    w->speed_valid = true;
                    w->speed_updated_ms = ts;
                }
            }
            break;
        }

        case KCAN_ID_STEER:
        case KCAN_ID_STEER_ALT: {
            if (msg->dlc < 2u) return;
            {
                int16_t raw = (int16_t)(((uint16_t)d[1] << 8) | d[0]);
                if (raw >= -7200 && raw <= 7200) {
                    w->steer_deg_x10 = raw;
                    w->steer_valid = true;
                    w->steer_updated_ms = ts;
                }
            }
            break;
        }

        case KCAN_ID_WHEELS: {
            if (msg->dlc < 2u) return;
            {
                uint16_t avg_kmh_x10 = (uint16_t)(((uint16_t)d[1] << 8) | d[0]);
                if (avg_kmh_x10 > 3500u) return;

                if (col->wheel_count > 0u) {
                    uint32_t last_idx = (col->wheel_head + WHEEL_HIST_CAP - 1u) % WHEEL_HIST_CAP;
                    if (ts < col->wheel_hist[last_idx].ts_ms) {
                        col->wheel_count = 0u;
                        col->wheel_head  = 0u;
                    }
                }
                col->wheel_hist[col->wheel_head].kmh_x10 = avg_kmh_x10;
                col->wheel_hist[col->wheel_head].ts_ms   = ts;
                col->wheel_head = (col->wheel_head + 1u) % WHEEL_HIST_CAP;
                if (col->wheel_count < WHEEL_HIST_CAP) col->wheel_count++;
                col->last_wheel_ms = ts;

                if (w->g_lon_used_fallback && col->wheel_count >= 2u) {
                    uint32_t best_idx = 0u;
                    bool found = false;
                    uint32_t i;
                    for (i = 1u; i < col->wheel_count; i++) {
                        uint32_t idx = (col->wheel_head + WHEEL_HIST_CAP - 1u - i) % WHEEL_HIST_CAP;
                        uint64_t dt = ts - col->wheel_hist[idx].ts_ms;
                        if (dt >= 50u && dt <= 1000u) {
                            best_idx = idx;
                            found = true;
                            if (dt >= 180u) break;
                        }
                    }
                    if (found) {
                        uint64_t dt = ts - col->wheel_hist[best_idx].ts_ms;
                        double dv_ms = ((double)avg_kmh_x10 - (double)col->wheel_hist[best_idx].kmh_x10) / 36.0;
                        double g_lon_d = (dv_ms / ((double)dt / 1000.0)) / 9.80665;
                        double g_x100_d = g_lon_d * 100.0;
                        if (g_x100_d > 250.0)  g_x100_d = 250.0;
                        if (g_x100_d < -250.0) g_x100_d = -250.0;
                        w->g_lon_x100 = (int16_t)(g_x100_d >= 0.0 ? (g_x100_d + 0.5) : (g_x100_d - 0.5));
                        w->g_valid = true;
                        w->g_updated_ms = ts;
                        recompute_g_total(w);
                    }
                }
            }
            break;
        }

        case KCAN_ID_DSC_ACCEL: {
            if (msg->dlc < 4u) return;
            {
                int16_t lat_x100 = (int16_t)(((uint16_t)d[1] << 8) | d[0]);
                uint16_t lon_u16 = (uint16_t)(((uint16_t)d[3] << 8) | d[2]);
                if (lat_x100 > 250) lat_x100 = 250;
                if (lat_x100 < -250) lat_x100 = -250;
                w->g_lat_x100 = lat_x100;
                if (lon_u16 == DSC_ACCEL_SENTINEL_RAW) {
                    if (!w->g_lon_used_fallback) {
                        w->g_lon_x100 = 0;
                    }
                    w->g_lon_used_fallback = true;
                } else {
                    int16_t lon_x100 = (int16_t)lon_u16;
                    if (lon_x100 > 250) lon_x100 = 250;
                    if (lon_x100 < -250) lon_x100 = -250;
                    w->g_lon_x100 = lon_x100;
                    w->g_lon_used_fallback = false;
                }
                w->g_valid = true;
                w->g_updated_ms = ts;
                recompute_g_total(w);
            }
            break;
        }

        case KCAN_ID_TEMPS: {
            if (msg->dlc < 2u) return;
            if (d[0] != 0xFFu) {
                w->coolant.value_c = (int16_t)d[0] - 48;
                w->coolant.valid = true;
                w->coolant.updated_ms = ts;
            }
            if (d[1] != 0xFFu) {
                w->oil.value_c = (int16_t)d[1] - 48;
                w->oil.valid = true;
                w->oil.updated_ms = ts;
                col->oil_from_uds = false;
            }
            break;
        }

        case KCAN_ID_GEAR:
        case KCAN_ID_GEAR_ALT: {
            if (msg->dlc < 2u) return;
            /* R2-03: Ignore out-of-order stale gear timestamps */
            if (col->last_gear_ts_ms != 0u && ts < col->last_gear_ts_ms) return;
            {
                uint8_t mode = d[0], g = d[1];
                bool ok = true;
                switch (mode) {
                    case 0x01u: w->gear_mode = GEAR_P; w->gear_num = 0u; w->reverse_latched = false; break;
                    case 0x02u: w->gear_mode = GEAR_R; w->gear_num = 0u; w->reverse_latched = true;  break;
                    case 0x03u: w->gear_mode = GEAR_N; w->gear_num = 0u; w->reverse_latched = false; break;
                    case 0x04u:
                        if (g >= 1u && g <= 8u) { w->gear_mode = GEAR_D; w->gear_num = g; w->reverse_latched = false; }
                        else ok = false;
                        break;
                    case 0x05u:
                        if (g >= 1u && g <= 8u) { w->gear_mode = GEAR_S; w->gear_num = g; w->reverse_latched = false; }
                        else ok = false;
                        break;
                    case 0x06u:
                        if (g >= 1u && g <= 8u) { w->gear_mode = GEAR_M; w->gear_num = g; w->reverse_latched = false; }
                        else ok = false;
                        break;
                    default:
                        ok = false;
                        break;
                }
                if (ok) {
                    w->gear_valid = true;
                    w->gear_updated_ms = ts;
                    col->last_gear_ts_ms = ts;
                } else {
                    w->gear_valid = false;
                    w->gear_mode  = GEAR_UNKNOWN;
                    w->gear_num   = 0u;
                }
            }
            break;
        }

        case KCAN_ID_PDC: {
            if (msg->dlc < 1u) return;
            /* R2-03: Monotonic PDC timestamp — stale PDC=0 can NEVER overwrite newer PDC=1 */
            if (col->last_pdc_ts_ms != 0u && ts < col->last_pdc_ts_ms) return;
            w->pdc_active = (d[0] != 0u);
            w->pdc_updated_ms = ts;
            col->last_pdc_ts_ms = ts;
            break;
        }

        default:
            break;
    }
}

void f1_collector_apply_timeouts(f1_collector_t *col, const f1_config_t *cfg, uint64_t now_ms) {
    telemetry_snapshot_t *w;
    uint64_t to;
    if (!col || !cfg) return;
    w  = &col->work;
    to = cfg->sensor_timeout_ms;

    if (w->rpm_valid    && now_ms > w->rpm_updated_ms    && (now_ms - w->rpm_updated_ms)    > to) w->rpm_valid = false;
    if (w->thr_valid    && now_ms > w->thr_updated_ms    && (now_ms - w->thr_updated_ms)    > to) w->thr_valid = false;
    if (w->brk_valid    && now_ms > w->brk_updated_ms    && (now_ms - w->brk_updated_ms)    > to) w->brk_valid = false;
    if (w->speed_valid  && now_ms > w->speed_updated_ms  && (now_ms - w->speed_updated_ms)  > to) w->speed_valid = false;
    if (w->steer_valid  && now_ms > w->steer_updated_ms  && (now_ms - w->steer_updated_ms)  > to) w->steer_valid = false;
    if (w->torque_valid && now_ms > w->torque_updated_ms && (now_ms - w->torque_updated_ms) > to) w->torque_valid = false;
    if (w->g_valid      && now_ms > w->g_updated_ms      && (now_ms - w->g_updated_ms)      > to) w->g_valid = false;
    /* R2-11: Wheel-speed lon G fallback expires independently of DSC heartbeats */
    if (w->g_lon_used_fallback && col->wheel_count > 0u &&
        now_ms > col->last_wheel_ms && (now_ms - col->last_wheel_ms) > to) {
        w->g_lon_x100 = 0;
        col->wheel_count = 0u;
        col->wheel_head  = 0u;
        recompute_g_total(w);
    }
    /* R2-03: Gear timeout invalidates display digit, NEVER clears reverse_latched! */
    if (w->gear_valid   && now_ms > w->gear_updated_ms   && (now_ms - w->gear_updated_ms)   > to) w->gear_valid = false;
    if (w->coolant.valid && now_ms > w->coolant.updated_ms && (now_ms - w->coolant.updated_ms) > to) w->coolant.valid = false;
    if (w->oil.valid     && now_ms > w->oil.updated_ms     && (now_ms - w->oil.updated_ms)     > to) {
        w->oil.valid = false;
        col->oil_from_uds = false;
    }
    if (w->iat.valid     && now_ms > w->iat.updated_ms     && (now_ms - w->iat.updated_ms)     > to) w->iat.valid = false;
    /* C02: Never auto-clear pdc_active on silence; only explicit PDC=0 clears it */
}

static void publish_snapshot(f1_collector_t *col, telemetry_pool_t *pool, uint64_t now_ms) {
    telemetry_snapshot_t *dst = mem_pool_begin_write(pool);
    if (!dst) return;
    col->work.snapshot_ms = now_ms;
    *dst = col->work;
    mem_pool_commit_write(pool);
}

static void poll_uds_slow_temps(f1_collector_t *col, const f1_config_t *cfg, uint64_t now_ms) {
    uds_req_t req;
    bool need_oil_uds;
    bool poll_oil;
    uint32_t min_iv = (cfg->iat_uds_interval_ms < 1000u) ? 1000u : cfg->iat_uds_interval_ms;

    if (col->uds_ever_polled &&
        (now_ms < col->last_uds_ms || (now_ms - col->last_uds_ms) < (uint64_t)min_iv)) {
        return;
    }

    /* R2-12: Proactively alternate 1:1 IAT <-> Oil whenever passive Oil is absent or UDS-sourced
     * so Oil refreshes every 2000 ms (< 2500 ms timeout) with 100% steady-state availability! */
    need_oil_uds = (!col->work.oil.valid) || col->oil_from_uds;
    poll_oil = need_oil_uds && col->uds_poll_oil_next;

    memset(&req, 0, sizeof(req));
    req.ecu_addr = UDS_ECU_DME;
    req.req[0]   = 0x22u;
    if (poll_oil) {
        req.req[1] = (uint8_t)(UDS_DID_OIL >> 8);
        req.req[2] = (uint8_t)(UDS_DID_OIL & 0xFFu);
    } else {
        req.req[1] = (uint8_t)(UDS_DID_IAT >> 8);
        req.req[2] = (uint8_t)(UDS_DID_IAT & 0xFFu);
    }
    req.req_len = 3u;

    /* Record poll timestamp BEFORE I/O to enforce strict <= 1.0 Hz budget */
    col->last_uds_ms     = now_ms;
    col->uds_ever_polled = true;
    col->uds_poll_oil_next = need_oil_uds ? !poll_oil : false;

    /* R2-10: Strict UDS response validation (exact len==4, matching 0x62 + DID, non-0xFF sentinel) */
    if (f1_collector_uds_query_safe(col, &req) == UDS_OK &&
        req.resp_len == 4u &&
        req.resp[0] == 0x62u &&
        req.resp[1] == req.req[1] &&
        req.resp[2] == req.req[2] &&
        req.resp[3] != 0xFFu) {
        if (poll_oil) {
            col->work.oil.value_c    = (int16_t)req.resp[3] - 48;
            col->work.oil.valid      = true;
            col->work.oil.updated_ms = now_ms;
            col->oil_from_uds        = true;
        } else {
            col->work.iat.value_c    = (int16_t)req.resp[3] - 40;
            col->work.iat.valid      = true;
            col->work.iat.updated_ms = now_ms;
        }
    }
}

void f1_collector_step(f1_collector_t *col, const f1_config_t *cfg,
                       telemetry_pool_t *pool, uint64_t now_ms) {
    kcan_msg_t msg;
    int n = 0;
    uint32_t raw_mode;

    if (!col || !cfg || !pool) return;

    while (n < 64 && cic_bus_poll_kcan(&msg)) {
        /* R2-13: Clamp future timestamps to now_ms so spoofed future clocks never extend validity */
        if (msg.ts_ms > now_ms) msg.ts_ms = now_ms;
        f1_collector_decode_kcan(col, cfg, &msg);
        n++;
    }

    if (__atomic_exchange_n(&col->reset_gmax_req, 0u, __ATOMIC_ACQ_REL) != 0u) {
        col->work.g_max_x100 = col->work.g_total_x100;
    }

    /* Apply timeouts BEFORE UDS scheduling & BEFORE snapshot publish (R2-12) */
    f1_collector_apply_timeouts(col, cfg, now_ms);

    /* R2-09: Explicit whitelist check — any invalid enum (e.g. 99) fails closed to PASSIVE_KCAN */
    raw_mode = __atomic_load_n(&col->atomic_bus_mode, __ATOMIC_ACQUIRE);
    if (raw_mode != (uint32_t)BUS_MODE_HYBRID_UDS) {
        /* C03 / R2-12: Immediately invalidate all UDS-sourced slots in passive mode */
        col->work.iat.valid = false;
        if (col->oil_from_uds) {
            col->work.oil.valid = false;
            col->oil_from_uds   = false;
        }
        publish_snapshot(col, pool, now_ms);
        return;
    }

    /* R2-01: Publish K-CAN/Safety snapshot BEFORE any potentially blocking UDS I/O */
    publish_snapshot(col, pool, now_ms);

    poll_uds_slow_temps(col, cfg, now_ms);

    /* Republish updated UDS temp snapshot if anything changed */
    publish_snapshot(col, pool, now_ms);
}
