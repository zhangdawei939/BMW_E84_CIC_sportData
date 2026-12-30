/* e84-shift-log: Minimal CFW 0.12.0 isolated app (native BMW list, open=NULL)
 * for dedicated ZF 8HP45 shift-logic CSV logging on BMW E84 X1 N20:
 *   Row 0: Start / Stop D-mode  -> USB CFW_DATA/e84-shift-log/shift_D.csv
 *   Row 1: Start / Stop DS-mode -> USB CFW_DATA/e84-shift-log/shift_DS.csv
 *   Row 2: Recording state / elapsed time / row count
 *   Row 3: Live snapshot (gear / rpm / pedal / speed / ATF)
 *   Row 4: USB flush status
 *
 * Strictly read-only (12:22xx / 18:21xx / 29:21xx + CFW:231/234).
 * Zero NOR writes, zero LVGL overlay, zero malloc.
 */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#define CFW_APP_ABI            1u
#define CFW_CAR_REPLY_MAX      512u
#define CFW_DATA               0
#define CFW_USB                2
#define CICFW_DATA_SPEED       (1u << 1)
#define CICFW_DATA_ACCEL       (1u << 4)

#define ROW_CAP                64u
#define NUM_ROWS               5u
#define LOG_BUF_CAP            4096u
#define FLUSH_ROWS             10u
#define FLUSH_MS               5000u
#define QUERY_TIMEOUT_MS       600u
#define POLL_GAP_MS            15u
#define IDLE_SLEEP_MS          200u
#define BACKOFF_FAILS          5u
#define BACKOFF_MAX_FAILS      8u
#define BACKOFF_INIT_MS        1500u
#define BACKOFF_MAX_MS         3000u
#define SLOW_TEMP_PERIOD_MS    10000u
#define BARO_PERIOD_MS         60000u
#define PN_PERIOD_MS           500u
#define UI_REFRESH_MS          1000u

#define MODE_NONE              0
#define MODE_D                 1
#define MODE_DS                2

#define FILE_D                 "shift_D.csv"
#define FILE_DS                "shift_DS.csv"
#define SESSION_KEY            "session"

#define ERR_4000               (1u << 0)
#define ERR_480B               (1u << 1)
#define ERR_210A               (1u << 2)
#define ERR_2105_EGS           (1u << 3)
#define ERR_2104               (1u << 4)
#define ERR_4205               (1u << 5)
#define ERR_2105_DSC           (1u << 6)
#define ERR_2101_EGS           (1u << 7)
#define ERR_4402               (1u << 8)
#define ERR_4201               (1u << 9)
#define ERR_5881               (1u << 10)

typedef struct { uint32_t struct_size, key, steps, pressed; } CicFwKeyEventV1;
typedef struct { const uint8_t *bytes; uint32_t size; } CfwCarStep;
typedef struct { uint32_t size, nrc, cached, age_ms; uint8_t bytes[CFW_CAR_REPLY_MAX]; } CfwCarReply;
typedef void (*CfwJobFn)(void *arg);

typedef struct CfwApp {
    uint32_t abi, struct_size, flags, data_mask;
    const char *contract;
    int (*start)(void);
    void (*stop)(void);
    int (*open)(void *ui, int width, int height);
    void (*visible)(int on);
    int (*key)(const CicFwKeyEventV1 *key);
    void (*action)(int action);
    void (*tick)(uint32_t elapsed_ms);
    void (*select)(int row);
    void (*hmi)(uint32_t id);
    void (*language)(uint32_t bmw_language);
    void (*data)(uint32_t id, const uint8_t *bytes, unsigned size);
} CfwApp;

extern uint32_t cfw_time_ms(void);
extern int cfw_job(CfwJobFn work, CfwJobFn done, void *arg);
extern int cfw_job_cancelled(void);
extern void cfw_sleep_ms(uint32_t ms);
extern void cfw_lock(void);
extern void cfw_unlock(void);
extern long cfw_file_size(int where, const char *name);
extern long cfw_file_read(int where, const char *name, uint32_t offset, void *buffer, uint32_t size);
extern int cfw_file_write(int where, const char *name, const void *bytes, uint32_t size);
extern int cfw_file_append(int where, const char *name, const void *bytes, uint32_t size);
extern void cfw_log(const char *fmt, ...);
extern int cfw_hmi_rows(const char *const *rows, unsigned count);
extern int cfw_car_query(unsigned ecu, const CfwCarStep *steps, unsigned count,
                         uint32_t max_age_ms, uint32_t timeout_ms, CfwCarReply *reply);

static const char CSV_HEADER[] =
    "session,mode,ts_ms,dt_ms,spd_x10,acc_raw,rpm,trq_x10,ped_raw,ped_pct_x10,"
    "gear_egs,gear_dme,turb_rpm,out_rpm,map_mbar,baro_mbar,boost_mbar,brk_sw,"
    "clt_c,iat_c,oil_c,atf_c,err_mask\n";

static uint16_t get_u16be(const uint8_t *p) { return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }
static int16_t  get_s16be(const uint8_t *p) { return (int16_t)get_u16be(p); }
static uint32_t get_u32be(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
static int32_t  get_s32be(const uint8_t *p) { return (int32_t)get_u32be(p); }

static const char *mode_file(int mode) { return (mode == MODE_DS) ? FILE_DS : FILE_D; }
static const char *mode_tag(int mode)  { return (mode == MODE_DS) ? "DS" : "D"; }

/* ---- Shared state protected by cfw_lock() ---- */
static volatile int g_want_mode = MODE_NONE;
static int          g_job_running = 0;
static int32_t      g_spd_x10 = -1;
static int32_t      g_acc_raw = 0;
static int          g_has_spd = 0;
static int          g_has_acc = 0;

static char         g_logbuf[LOG_BUF_CAP];
static uint32_t     g_loglen = 0;
static uint32_t     g_pending_rows = 0;
static int          g_buf_mode = MODE_NONE;
static uint32_t     g_session_seq = 0;
static uint32_t     g_cur_session = 0;
static uint32_t     g_session_rows = 0;
static uint32_t     g_session_start_ms = 0;
static uint32_t     g_last_flush_ms = 0;

static char         g_rows[NUM_ROWS][ROW_CAP];
static char         g_state_str[ROW_CAP] = "State: IDLE";
static char         g_live_str[ROW_CAP]  = "Live: --";
static char         g_usb_str[ROW_CAP]   = "USB: CFW_DATA/e84-shift-log/shift_{D,DS}.csv";

/* ---- ECU backoff state (job thread only) ---- */
static uint32_t g_ecu_fail[3];
static uint32_t g_ecu_next_ms[3];
static uint8_t  g_ecu_backoff[3];
static int      g_did_query = 0;

static int ecu_slot(unsigned ecu) {
    if (ecu == 0x12u) return 0;
    if (ecu == 0x18u) return 1;
    if (ecu == 0x29u) return 2;
    return -1;
}

static int ecu_ready(unsigned ecu, uint32_t now) {
    int idx = ecu_slot(ecu);
    if (idx < 0 || !g_ecu_backoff[idx]) return 1;
    return ((int32_t)(now - g_ecu_next_ms[idx]) >= 0);
}

static int query_1(unsigned ecu, const uint8_t *req, uint32_t rlen, CfwCarReply *rep) {
    CfwCarStep st;
    int idx = ecu_slot(ecu);
    uint32_t now = cfw_time_ms();
    if (cfw_job_cancelled()) return -1;
    if (!ecu_ready(ecu, now)) return 2;
    g_did_query = 1;
    st.bytes = req;
    st.size = rlen;
    int rc = cfw_car_query(ecu, &st, 1u, 0u, QUERY_TIMEOUT_MS, rep);
    if (idx >= 0) {
        if (rc == 0 || rc == 1) {
            g_ecu_fail[idx] = 0u;
            g_ecu_backoff[idx] = 0u;
        } else if (rc == 2 || rc < 0) {
            uint32_t n = ++g_ecu_fail[idx];
            if (n >= BACKOFF_FAILS) {
                uint32_t wait_ms = (n >= BACKOFF_MAX_FAILS) ? BACKOFF_MAX_MS : BACKOFF_INIT_MS;
                g_ecu_backoff[idx] = 1u;
                g_ecu_next_ms[idx] = cfw_time_ms() + wait_ms;
            }
        }
    }
    return rc;
}

static void push_rows(void) {
    int wm;
    char st_copy[ROW_CAP], lv_copy[ROW_CAP], usb_copy[ROW_CAP];
    cfw_lock();
    wm = g_want_mode;
    memcpy(st_copy, g_state_str, ROW_CAP);
    memcpy(lv_copy, g_live_str, ROW_CAP);
    memcpy(usb_copy, g_usb_str, ROW_CAP);
    cfw_unlock();

    snprintf(g_rows[0], ROW_CAP, "%s",
             (wm == MODE_D)  ? "[STOP D]  Recording -> shift_D.csv" : "[Start D]  Record D-mode -> shift_D.csv");
    snprintf(g_rows[1], ROW_CAP, "%s",
             (wm == MODE_DS) ? "[STOP DS] Recording -> shift_DS.csv" : "[Start DS] Record DS-mode -> shift_DS.csv");
    snprintf(g_rows[2], ROW_CAP, "%s", st_copy);
    snprintf(g_rows[3], ROW_CAP, "%s", lv_copy);
    snprintf(g_rows[4], ROW_CAP, "%s", usb_copy);
    const char *ptrs[NUM_ROWS] = { g_rows[0], g_rows[1], g_rows[2], g_rows[3], g_rows[4] };
    (void)cfw_hmi_rows(ptrs, NUM_ROWS);
}

/* Flush buffered CSV lines to USB (caller MUST NOT hold cfw_lock). */
static void flush_buf(void) {
    static char tx[LOG_BUF_CAP];
    uint32_t len, rows;
    int mode;
    cfw_lock();
    if (g_loglen == 0u || g_buf_mode == MODE_NONE) {
        cfw_unlock();
        return;
    }
    len = g_loglen;
    rows = g_pending_rows;
    mode = g_buf_mode;
    memcpy(tx, g_logbuf, len);
    g_loglen = 0u;
    g_pending_rows = 0u;
    cfw_unlock();

    const char *fname = mode_file(mode);
    long sz = cfw_file_size(CFW_USB, fname);
    int rc = 0;
    if (sz <= 0) {
        rc = cfw_file_append(CFW_USB, fname, CSV_HEADER, (uint32_t)(sizeof(CSV_HEADER) - 1u));
    }
    if (rc == 0) {
        rc = cfw_file_append(CFW_USB, fname, tx, len);
    }

    cfw_lock();
    g_last_flush_ms = cfw_time_ms();
    if (rc == 0) {
        snprintf(g_usb_str, ROW_CAP, "USB: %s +%uB (%ur) OK", fname, (unsigned)len, (unsigned)rows);
    } else {
        snprintf(g_usb_str, ROW_CAP, "USB: NO USB (/fs/usb0), lost %ur", (unsigned)rows);
    }
    cfw_unlock();
}

static void buffer_line(int mode, const char *line, uint32_t len) {
    int need_flush = 0;
    cfw_lock();
    if (g_buf_mode != MODE_NONE && g_buf_mode != mode && g_loglen > 0u) {
        cfw_unlock();
        flush_buf();
        cfw_lock();
    }
    if (g_loglen + len >= LOG_BUF_CAP) {
        cfw_unlock();
        flush_buf();
        cfw_lock();
    }
    g_buf_mode = mode;
    if (len < LOG_BUF_CAP) {
        memcpy(g_logbuf + g_loglen, line, len);
        g_loglen += len;
        g_pending_rows++;
    }
    g_session_rows++;
    if (g_pending_rows >= FLUSH_ROWS || (cfw_time_ms() - g_last_flush_ms) >= FLUSH_MS) {
        need_flush = 1;
    }
    cfw_unlock();
    if (need_flush) flush_buf();
}

static void save_session_seq(uint32_t seq) {
    (void)cfw_file_write(CFW_DATA, SESSION_KEY, &seq, (uint32_t)sizeof(seq));
}

static void poll_job(void *arg) {
    (void)arg;
    static const uint8_t r_4000[3] = {0x22, 0x40, 0x00}; /* DME bundle: RPM, TRQ, IAT, CLT */
    static const uint8_t r_480b[3] = {0x22, 0x48, 0x0B}; /* DME pedal */
    static const uint8_t r_4205[3] = {0x22, 0x42, 0x05}; /* DME MAP */
    static const uint8_t r_4201[3] = {0x22, 0x42, 0x01}; /* DME BARO */
    static const uint8_t r_4402[3] = {0x22, 0x44, 0x02}; /* DME OIL */
    static const uint8_t r_5881[3] = {0x22, 0x58, 0x81}; /* DME P/N check (<2 km/h) */
    static const uint8_t r_e0a[2]  = {0x21, 0x0A};       /* EGS real 8-speed gear */
    static const uint8_t r_e05[2]  = {0x21, 0x05};       /* EGS turbine rpm */
    static const uint8_t r_e04[2]  = {0x21, 0x04};       /* EGS output rpm */
    static const uint8_t r_e01[2]  = {0x21, 0x01};       /* EGS ATF temp */
    static const uint8_t r_d05[2]  = {0x21, 0x05};       /* DSC brake switch */

    CfwCarReply rep;
    int active_mode = MODE_NONE;
    uint32_t cycle = 0, last_ts = 0, last_ui_ms = 0;
    uint32_t last_slow_ms = 0, last_baro_ms = 0, last_pn_ms = 0;
    int has_slow = 0, has_baro = 0;

    /* Last known values (explicit -1/-999 sentinel until first valid read) */
    int32_t rpm = -1, trq_x10 = 0, iat_c = -999, clt_c = -999;
    int32_t ped_raw = -1, ped_pct_x10 = -1;
    int32_t gear_egs = -1, gear_dme = -1, turb_rpm = -1, out_rpm = -1;
    int32_t map_mbar = -1, baro_mbar = -1, boost_mbar = -1;
    int32_t brk_sw = -1, oil_c = -999, atf_c = -999;
    int has_trq = 0;

    while (!cfw_job_cancelled()) {
        int want;
        cfw_lock();
        want = g_want_mode;
        cfw_unlock();

        if (want != active_mode) {
            if (active_mode != MODE_NONE) {
                flush_buf();
                cfw_lock();
                cfw_log("e84-shift-log: stop mode=%s session=%u rows=%u",
                        mode_tag(active_mode), (unsigned)g_cur_session, (unsigned)g_session_rows);
                cfw_unlock();
            }
            active_mode = want;
            if (active_mode == MODE_NONE) {
                cfw_lock();
                snprintf(g_state_str, ROW_CAP, "State: IDLE (last %ur)", (unsigned)g_session_rows);
                cfw_unlock();
                push_rows();
                break;
            }
            /* Begin new recording session */
            uint32_t now = cfw_time_ms();
            cfw_lock();
            g_session_seq++;
            g_cur_session = g_session_seq;
            g_session_rows = 0u;
            g_session_start_ms = now;
            g_last_flush_ms = now;
            g_buf_mode = active_mode;
            snprintf(g_state_str, ROW_CAP, "State: REC [%s] s%u 00:00 0r",
                     mode_tag(active_mode), (unsigned)g_cur_session);
            cfw_unlock();
            save_session_seq(g_cur_session);
            cfw_log("e84-shift-log: start mode=%s session=%u",
                    mode_tag(active_mode), (unsigned)g_cur_session);
            cycle = 0u;
            last_ts = 0u;
            last_ui_ms = now;
            last_slow_ms = 0u;
            last_baro_ms = 0u;
            last_pn_ms = 0u;
            has_slow = 0;
            has_baro = 0;
            memset(g_ecu_fail, 0, sizeof(g_ecu_fail));
            memset(g_ecu_next_ms, 0, sizeof(g_ecu_next_ms));
            memset(g_ecu_backoff, 0, sizeof(g_ecu_backoff));
            push_rows();
        }

        uint32_t err_mask = 0u;
        uint32_t now = cfw_time_ms();
        g_did_query = 0;

        /* 0. Low-freq BARO (startup + 60s) before first MAP sample */
        if (!has_baro || (now - last_baro_ms) >= BARO_PERIOD_MS) {
            if (query_1(0x12u, r_4201, 3u, &rep) == 0 && rep.size >= 5u) {
                int32_t b = (int32_t)(((uint32_t)get_u16be(rep.bytes + 3) * 5u + 64u) / 128u);
                if (b >= 700 && b <= 1150) {
                    baro_mbar = b;
                    has_baro = 1;
                    last_baro_ms = cfw_time_ms();
                }
            } else {
                err_mask |= ERR_4201;
            }
        }
        if (cfw_job_cancelled()) break;

        /* 1. Fast core: DME 12:224000 (RPM, TRQ, IAT, CLT) */
        if (query_1(0x12u, r_4000, 3u, &rep) == 0 && rep.size >= 31u) {
            rpm = (int32_t)(get_u16be(rep.bytes + 13) >> 2);
            iat_c = (int32_t)rep.bytes[21] * 3 / 4 - 48;
            clt_c = (int32_t)rep.bytes[22] * 3 / 4 - 48;
            trq_x10 = (int32_t)get_s16be(rep.bytes + 29) * 5;
            has_trq = 1;
        } else {
            err_mask |= ERR_4000;
        }
        if (cfw_job_cancelled()) break;

        /* 2. Fast core: DME 12:22480B (driver pedal) */
        if (query_1(0x12u, r_480b, 3u, &rep) == 0 && rep.size >= 5u) {
            uint16_t raw = get_u16be(rep.bytes + 3);
            uint32_t p10 = ((uint32_t)raw * 1000u + 32768u) >> 16;
            if (p10 > 1000u) p10 = 1000u;
            ped_raw = (int32_t)raw;
            ped_pct_x10 = (int32_t)p10;
        } else {
            err_mask |= ERR_480B;
        }
        if (cfw_job_cancelled()) break;

        /* 3. Fast core: EGS 18:210A (true 8-speed gear) */
        if (query_1(0x18u, r_e0a, 2u, &rep) == 0 && rep.size >= 4u) {
            gear_egs = (int32_t)rep.bytes[3];
        } else {
            err_mask |= ERR_210A;
        }
        if (cfw_job_cancelled()) break;

        /* 4. Fast core: EGS 18:2105 (turbine rpm -> TC slip/lockup) */
        if (query_1(0x18u, r_e05, 2u, &rep) == 0 && rep.size >= 4u) {
            turb_rpm = (int32_t)get_u16be(rep.bytes + 2);
        } else {
            err_mask |= ERR_2105_EGS;
        }
        if (cfw_job_cancelled()) break;

        /* 5. Fast core: EGS 18:2104 (output shaft rpm -> ratio check) */
        if (query_1(0x18u, r_e04, 2u, &rep) == 0 && rep.size >= 4u) {
            out_rpm = (int32_t)get_u16be(rep.bytes + 2);
        } else {
            err_mask |= ERR_2104;
        }
        if (cfw_job_cancelled()) break;

        /* 6. Medium (every 2nd cycle + cycle 0): MAP boost & DSC brake switch */
        if (cycle == 0u || (cycle & 1u) == 1u) {
            if (query_1(0x12u, r_4205, 3u, &rep) == 0 && rep.size >= 5u) {
                int32_t mp = (int32_t)(((uint32_t)get_u16be(rep.bytes + 3) * 5u + 32u) / 64u);
                if (mp >= 400) {
                    map_mbar = mp;
                    boost_mbar = (baro_mbar > 0) ? (mp > baro_mbar ? mp - baro_mbar : 0) : -1;
                }
            } else {
                err_mask |= ERR_4205;
            }
            if (cfw_job_cancelled()) break;

            if (query_1(0x29u, r_d05, 2u, &rep) == 0 && rep.size >= 3u) {
                brk_sw = (rep.bytes[2] & 0x20u) ? 1 : 0;
            } else {
                err_mask |= ERR_2105_DSC;
            }
            if (cfw_job_cancelled()) break;
        }

        /* 7. Low-freq temps (startup + 10s): ATF & Oil */
        now = cfw_time_ms();
        if (!has_slow || (now - last_slow_ms) >= SLOW_TEMP_PERIOD_MS) {
            if (query_1(0x18u, r_e01, 2u, &rep) == 0 && rep.size >= 4u) {
                atf_c = (int32_t)rep.bytes[3] - 40;
            } else {
                err_mask |= ERR_2101_EGS;
            }
            if (cfw_job_cancelled()) break;

            if (query_1(0x12u, r_4402, 3u, &rep) == 0 && rep.size >= 5u) {
                oil_c = (int32_t)get_u16be(rep.bytes + 3) * 3 / 4 - 48;
            } else {
                err_mask |= ERR_4402;
            }
            has_slow = 1;
            last_slow_ms = cfw_time_ms();
        }
        if (cfw_job_cancelled()) break;

        /* 8. Snapshot passive push speed/accel + P/N check only when stopped */
        int32_t spd_x10, acc_raw;
        int has_spd;
        cfw_lock();
        spd_x10 = g_spd_x10;
        acc_raw = g_acc_raw;
        has_spd = g_has_spd;
        cfw_unlock();

        if (has_spd && spd_x10 >= 20) {
            gear_dme = 1; /* moving: definitely not P/N */
        } else {
            now = cfw_time_ms();
            if (last_pn_ms == 0u || (now - last_pn_ms) >= PN_PERIOD_MS) {
                if (query_1(0x12u, r_5881, 3u, &rep) == 0 && rep.size >= 4u) {
                    gear_dme = (int32_t)rep.bytes[3];
                } else {
                    err_mask |= ERR_5881;
                }
                last_pn_ms = cfw_time_ms();
            }
        }

        /* 9. Format & buffer CSV row */
        uint32_t ts = cfw_time_ms();
        uint32_t dt = (last_ts == 0u) ? 0u : (ts - last_ts);
        last_ts = ts;

        uint32_t sess;
        cfw_lock();
        sess = g_cur_session;
        cfw_unlock();

        char line[224];
        int n = snprintf(line, sizeof(line),
                         "%u,%s,%u,%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%u\n",
                         (unsigned)sess, mode_tag(active_mode),
                         (unsigned)ts, (unsigned)dt,
                         (int)(has_spd ? spd_x10 : -1),
                         (int)(g_has_acc ? acc_raw : 0),
                         (int)rpm,
                         (int)(has_trq ? trq_x10 : 0),
                         (int)ped_raw,
                         (int)ped_pct_x10,
                         (int)gear_egs,
                         (int)gear_dme,
                         (int)turb_rpm,
                         (int)out_rpm,
                         (int)map_mbar,
                         (int)baro_mbar,
                         (int)boost_mbar,
                         (int)brk_sw,
                         (int)clt_c,
                         (int)iat_c,
                         (int)oil_c,
                         (int)atf_c,
                         (unsigned)err_mask);
        if (n > 0 && (size_t)n < sizeof(line)) {
            buffer_line(active_mode, line, (uint32_t)n);
        }

        /* 10. Refresh native BMW menu status at ~1 Hz */
        now = cfw_time_ms();
        if ((now - last_ui_ms) >= UI_REFRESH_MS) {
            last_ui_ms = now;
            cfw_lock();
            uint32_t elapsed_s = (now - g_session_start_ms) / 1000u;
            uint32_t rcnt = g_session_rows;
            snprintf(g_state_str, ROW_CAP, "State: REC [%s] s%u %02u:%02u %ur",
                     mode_tag(active_mode), (unsigned)g_cur_session,
                     (unsigned)(elapsed_s / 60u), (unsigned)(elapsed_s % 60u), (unsigned)rcnt);
            int p_int = (ped_pct_x10 >= 0) ? (int)(ped_pct_x10 / 10) : -1;
            int s_int = has_spd ? (int)(spd_x10 / 10) : -1;
            snprintf(g_live_str, ROW_CAP, "Live: G%d %drpm P%d%% %dkm/h ATF%dC",
                     (int)gear_egs, (int)rpm, p_int, s_int, (int)atf_c);
            cfw_unlock();
            push_rows();
        }

        cycle++;
        cfw_sleep_ms(g_did_query ? POLL_GAP_MS : IDLE_SLEEP_MS);
    }

    flush_buf();
    cfw_lock();
    g_job_running = 0;
    cfw_unlock();
}

static void app_data(uint32_t id, const uint8_t *bytes, unsigned size) {
    if (!bytes || size < 8u) return;
    cfw_lock();
    if (id == 231u) {
        g_spd_x10 = (int32_t)get_u32be(bytes + 4);
        g_has_spd = 1;
    } else if (id == 234u) {
        g_acc_raw = get_s32be(bytes + 4);
        g_has_acc = 1;
    }
    cfw_unlock();
}

static int app_start(void) {
    uint32_t seq = 0u;
    if (cfw_file_size(CFW_DATA, SESSION_KEY) >= (long)sizeof(seq)) {
        if (cfw_file_read(CFW_DATA, SESSION_KEY, 0u, &seq, (uint32_t)sizeof(seq)) == (long)sizeof(seq)) {
            g_session_seq = seq;
        }
    }
    cfw_log("e84-shift-log started (last_session=%u)", (unsigned)g_session_seq);
    push_rows();
    return 0;
}

static void app_stop(void) {
    cfw_lock();
    g_want_mode = MODE_NONE;
    cfw_unlock();
    flush_buf();
}

static void app_select(int row) {
    int target = MODE_NONE;
    int need_spawn = 0;
    if (row == 0) target = MODE_D;
    else if (row == 1) target = MODE_DS;
    else return;

    cfw_lock();
    if (g_want_mode == target) {
        g_want_mode = MODE_NONE;
    } else {
        g_want_mode = target;
        if (!g_job_running) {
            g_job_running = 1;
            need_spawn = 1;
        }
    }
    cfw_unlock();

    if (need_spawn && cfw_job(poll_job, NULL, NULL) != 0) {
        cfw_lock();
        g_job_running = 0;
        g_want_mode = MODE_NONE;
        snprintf(g_state_str, ROW_CAP, "State: cfw_job failed");
        cfw_unlock();
    }
    push_rows();
}

static const CfwApp g_app = {
    CFW_APP_ABI,
    sizeof(CfwApp),
    0u,                              /* list-only: no OWN_UI */
    CICFW_DATA_SPEED | CICFW_DATA_ACCEL,
    NULL,                            /* contract: NULL when open == NULL */
    app_start,
    app_stop,
    NULL,                            /* open: NULL = pure BMW list, zero graphics */
    NULL,
    NULL,
    NULL,
    NULL,
    app_select,
    NULL,
    NULL,
    app_data
};

const CfwApp *cfw_app_query(void) { return &g_app; }
