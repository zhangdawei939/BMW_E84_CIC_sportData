#define _POSIX_C_SOURCE 200809L
#include "hal_cic.h"
#include <pthread.h>
#include <string.h>
#include <time.h>

#define KCAN_Q_CAP    512
#define SAFETY_Q_CAP  64

static pthread_mutex_t g_q_mu = PTHREAD_MUTEX_INITIALIZER;
static kcan_msg_t      g_q[KCAN_Q_CAP];
static int             g_head = 0, g_tail = 0;

/* R2-02: Dedicated non-droppable safety priority queue for PDC (0x246) & Gear (0x1D2/0x304) */
static kcan_msg_t      g_sq[SAFETY_Q_CAP];
static int             g_shead = 0, g_stail = 0;
static uint64_t        g_drop_count = 0u;

/* R2-01/R2-03: Atomic out-of-band safety latch (zero-delay even under blocking UDS I/O) */
static uint32_t        g_oob_pdc_active  = 0u;
static uint32_t        g_oob_rev_latched = 0u;
static uint64_t        g_oob_pdc_ts      = 0u;
static bool            g_oob_pdc_seen    = false;
static uint64_t        g_oob_gear_ts     = 0u;
static bool            g_oob_gear_seen   = false;

static int16_t         g_iat_c = 32;
static int16_t         g_oil_c = 104;
static bool            g_uds_online = true;
static uint32_t        g_uds_sim_latency_ms = 0u;
static uint64_t        g_uds_bits_sent = 0u;
static uint64_t        g_bus_start_ms  = 0u;

static bool is_safety_can_id(uint16_t id) {
    return (id == KCAN_ID_PDC || id == KCAN_ID_GEAR || id == KCAN_ID_GEAR_ALT);
}

void emu_bus_reset(void) {
    pthread_mutex_lock(&g_q_mu);
    g_head = g_tail = 0;
    g_shead = g_stail = 0;
    g_drop_count = 0u;
    g_oob_pdc_ts = 0u;
    g_oob_pdc_seen = false;
    g_oob_gear_ts = 0u;
    g_oob_gear_seen = false;
    __atomic_store_n(&g_oob_pdc_active, 0u, __ATOMIC_RELEASE);
    __atomic_store_n(&g_oob_rev_latched, 0u, __ATOMIC_RELEASE);
    g_iat_c = 32;
    g_oil_c = 104;
    g_uds_online = true;
    g_uds_sim_latency_ms = 0u;
    g_uds_bits_sent = 0u;
    g_bus_start_ms  = cic_sys_now_ms();
    pthread_mutex_unlock(&g_q_mu);
}

void emu_bus_config_uds(int16_t iat_c, bool online, uint32_t latency_ms) {
    pthread_mutex_lock(&g_q_mu);
    g_iat_c              = iat_c;
    g_uds_online         = online;
    g_uds_sim_latency_ms = latency_ms;
    pthread_mutex_unlock(&g_q_mu);
}

void emu_bus_config_oil(int16_t oil_c) {
    pthread_mutex_lock(&g_q_mu);
    g_oil_c = oil_c;
    pthread_mutex_unlock(&g_q_mu);
}

static void update_oob_safety_locked(uint16_t id, uint8_t dlc, const uint8_t *d, uint64_t ts_ms) {
    if (!d) return;
    if (id == KCAN_ID_PDC && dlc >= 1u) {
        if (!g_oob_pdc_seen || ts_ms >= g_oob_pdc_ts) {
            g_oob_pdc_seen = true;
            g_oob_pdc_ts   = ts_ms;
            __atomic_store_n(&g_oob_pdc_active, (d[0] != 0u) ? 1u : 0u, __ATOMIC_RELEASE);
        }
    } else if ((id == KCAN_ID_GEAR || id == KCAN_ID_GEAR_ALT) && dlc >= 2u) {
        if (!g_oob_gear_seen || ts_ms >= g_oob_gear_ts) {
            uint8_t mode = d[0], g = d[1];
            if (mode == 0x02u) {
                g_oob_gear_seen = true;
                g_oob_gear_ts   = ts_ms;
                __atomic_store_n(&g_oob_rev_latched, 1u, __ATOMIC_RELEASE);
            } else if (mode == 0x01u || mode == 0x03u ||
                       ((mode == 0x04u || mode == 0x05u || mode == 0x06u) && g >= 1u && g <= 8u)) {
                g_oob_gear_seen = true;
                g_oob_gear_ts   = ts_ms;
                __atomic_store_n(&g_oob_rev_latched, 0u, __ATOMIC_RELEASE);
            }
        }
    }
}

bool emu_bus_push(uint16_t id, uint8_t dlc, const uint8_t *d, uint64_t ts_ms) {
    bool ok = false;
    uint8_t cd = dlc > 8u ? 8u : dlc;
    pthread_mutex_lock(&g_q_mu);
    if (is_safety_can_id(id)) {
        /* Priority safety queue: NEVER dropped on normal queue overflow! */
        int next = (g_stail + 1) % SAFETY_Q_CAP;
        if (next == g_shead) {
            /* Evict oldest safety frame to preserve newest safety state */
            g_shead = (g_shead + 1) % SAFETY_Q_CAP;
        }
        g_sq[g_stail].can_id = id;
        g_sq[g_stail].dlc    = cd;
        g_sq[g_stail].ts_ms  = ts_ms;
        memset(g_sq[g_stail].data, 0, 8);
        if (d && cd > 0u) memcpy(g_sq[g_stail].data, d, cd);
        g_stail = next;
        update_oob_safety_locked(id, cd, d, ts_ms);
        ok = true;
    } else {
        int next = (g_tail + 1) % KCAN_Q_CAP;
        if (next != g_head) {
            g_q[g_tail].can_id = id;
            g_q[g_tail].dlc    = cd;
            g_q[g_tail].ts_ms  = ts_ms;
            memset(g_q[g_tail].data, 0, 8);
            if (d && cd > 0u) memcpy(g_q[g_tail].data, d, cd);
            g_tail = next;
            ok = true;
        } else {
            g_drop_count++;
        }
    }
    pthread_mutex_unlock(&g_q_mu);
    return ok;
}

void emu_bus_inject_rpm_thr(uint16_t rpm, uint8_t thr_pct, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    uint16_t raw = (uint16_t)(rpm << 2);
    d[3] = (uint8_t)((thr_pct * 254u) / 100u);
    d[4] = (uint8_t)(raw & 0xFFu);
    d[5] = (uint8_t)(raw >> 8);
    emu_bus_push(KCAN_ID_RPM_THR, 8, d, ts_ms);
}

void emu_bus_inject_trq_brk(int16_t torque_nm, bool brk_on, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    uint16_t u12 = (uint16_t)((int16_t)(torque_nm * 2)) & 0x0FFFu;
    d[1] = (uint8_t)((u12 & 0x000Fu) << 4);
    d[2] = (uint8_t)((u12 >> 4) & 0xFFu);
    d[7] = brk_on ? 0x10u : 0x00u;
    emu_bus_push(KCAN_ID_TRQ_BRK, 8, d, ts_ms);
}

void emu_bus_inject_speed(uint16_t kmh, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    uint16_t raw = (uint16_t)(kmh * 10u);
    d[0] = (uint8_t)(raw & 0xFFu);
    d[1] = (uint8_t)((raw >> 8) & 0x0Fu);
    emu_bus_push(KCAN_ID_SPEED, 8, d, ts_ms);
}

void emu_bus_inject_wheels(uint16_t kmh_x10, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    d[0] = (uint8_t)(kmh_x10 & 0xFFu);
    d[1] = (uint8_t)(kmh_x10 >> 8);
    emu_bus_push(KCAN_ID_WHEELS, 8, d, ts_ms);
}

void emu_bus_inject_steer(int16_t deg_x10, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    uint16_t u = (uint16_t)deg_x10;
    d[0] = (uint8_t)(u & 0xFFu);
    d[1] = (uint8_t)(u >> 8);
    emu_bus_push(KCAN_ID_STEER, 8, d, ts_ms);
}

void emu_bus_inject_dsc_accel(int16_t lat_x100, uint16_t lon_raw_or_sentinel, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    uint16_t lu = (uint16_t)lat_x100;
    d[0] = (uint8_t)(lu & 0xFFu);
    d[1] = (uint8_t)(lu >> 8);
    d[2] = (uint8_t)(lon_raw_or_sentinel & 0xFFu);
    d[3] = (uint8_t)(lon_raw_or_sentinel >> 8);
    emu_bus_push(KCAN_ID_DSC_ACCEL, 8, d, ts_ms);
}

void emu_bus_inject_temps(int16_t coolant_c, int16_t oil_c, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    d[0] = (uint8_t)(coolant_c + 48);
    d[1] = (uint8_t)(oil_c + 48);
    emu_bus_push(KCAN_ID_TEMPS, 8, d, ts_ms);
}

void emu_bus_inject_gear(uint8_t mode_code, uint8_t gear_num, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    d[0] = mode_code; d[1] = gear_num;
    emu_bus_push(KCAN_ID_GEAR, 8, d, ts_ms);
}

void emu_bus_inject_pdc(bool active, uint64_t ts_ms) {
    uint8_t d[8] = {0};
    d[0] = active ? 1u : 0u;
    emu_bus_push(KCAN_ID_PDC, 8, d, ts_ms);
}

bool cic_bus_init(void) { emu_bus_reset(); return true; }
void cic_bus_shutdown(void) { emu_bus_reset(); }

bool cic_bus_poll_kcan(kcan_msg_t *out) {
    bool ok = false;
    if (!out) return false;
    pthread_mutex_lock(&g_q_mu);
    /* Always drain safety priority queue BEFORE normal telemetry queue (R2-02) */
    if (g_shead != g_stail) {
        *out = g_sq[g_shead];
        g_shead = (g_shead + 1) % SAFETY_Q_CAP;
        ok = true;
    } else if (g_head != g_tail) {
        *out = g_q[g_head];
        g_head = (g_head + 1) % KCAN_Q_CAP;
        ok = true;
    }
    pthread_mutex_unlock(&g_q_mu);
    return ok;
}

uds_res_t cic_bus_uds_query(uds_req_t *txn) {
    uint32_t lat_ms;
    int16_t iat, oil;
    bool online;
    if (!txn) return UDS_NEG_RESP;
    if (!cic_bus_uds_allowlist_ok(txn->req, txn->req_len)) {
        return UDS_BLOCKED_WRITE;
    }

    pthread_mutex_lock(&g_q_mu);
    lat_ms = g_uds_sim_latency_ms;
    iat    = g_iat_c;
    oil    = g_oil_c;
    online = g_uds_online;
    g_uds_bits_sent += 256u;
    pthread_mutex_unlock(&g_q_mu);

    if (lat_ms > 0u) {
        struct timespec ts;
        ts.tv_sec  = (time_t)(lat_ms / 1000u);
        ts.tv_nsec = (long)((lat_ms % 1000u) * 1000000L);
        nanosleep(&ts, NULL);
    }
    txn->latency_ms = lat_ms;
    if (!online) return UDS_TIMEOUT;

    if (txn->req[0] == 0x22u && txn->req_len >= 3u) {
        uint16_t did = ((uint16_t)txn->req[1] << 8) | txn->req[2];
        if (did == UDS_DID_IAT) {
            txn->resp[0] = 0x62u;
            txn->resp[1] = txn->req[1];
            txn->resp[2] = txn->req[2];
            txn->resp[3] = (uint8_t)(iat + 40);
            txn->resp_len = 4u;
            return UDS_OK;
        }
        if (did == UDS_DID_OIL) {
            txn->resp[0] = 0x62u;
            txn->resp[1] = txn->req[1];
            txn->resp[2] = txn->req[2];
            txn->resp[3] = (uint8_t)(oil + 48);
            txn->resp_len = 4u;
            return UDS_OK;
        }
    }
    return UDS_NEG_RESP;
}

/* R2-17: Synchronized read of UDS bandwidth counters (0 TSan data races) */
double cic_bus_get_uds_bandwidth_pct(void) {
    uint64_t now = cic_sys_now_ms();
    uint64_t bits_sent, start_ms, elapsed_ms;
    pthread_mutex_lock(&g_q_mu);
    bits_sent = g_uds_bits_sent;
    start_ms  = g_bus_start_ms;
    pthread_mutex_unlock(&g_q_mu);
    elapsed_ms = (now > start_ms) ? (now - start_ms) : 1000u;
    if (elapsed_ms < 1000u) elapsed_ms = 1000u;
    return ((double)bits_sent / ((double)elapsed_ms * 100.0)) * 100.0;
}

uint64_t cic_bus_get_drop_count(void) {
    uint64_t d;
    pthread_mutex_lock(&g_q_mu);
    d = g_drop_count;
    pthread_mutex_unlock(&g_q_mu);
    return d;
}

bool cic_bus_oob_pdc_active(void) {
    return (__atomic_load_n(&g_oob_pdc_active, __ATOMIC_ACQUIRE) != 0u);
}

bool cic_bus_oob_rev_latched(void) {
    return (__atomic_load_n(&g_oob_rev_latched, __ATOMIC_ACQUIRE) != 0u);
}
