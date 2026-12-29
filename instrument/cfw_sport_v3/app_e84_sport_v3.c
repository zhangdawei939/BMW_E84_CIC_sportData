/* E84 Sport v3.3.0 — CFW 0.12.0 isolated app hosting 6 curated C99 themes
 * (#10 GT-R MFD v2 Flat default, #09 McLaren Brow, #06 GT3 Boost,
 *  #07 RS Runway HUD, #16 BMW iD8.5 Live Trace, #17 Ferrari 296 Corsa).
 *
 * Performance & lifecycle hardened for SH-4A (QNX 6.3.2):
 *  - Native LVGL 0xFFRRGGBB direct canvas rendering (single g_lv_fb, zero g_fb / zero byte-shift copy).
 *  - 15.15 Hz steady cadence (RENDER_PERIOD_MS=66) aligned 1:1 with LVGL + explicit lv_refr_now().
 *  - PDC hide/resume skips re-bake when theme unchanged; flushes fresh timestamps & clears trace gap.
 *  - Real-car-tuned polling (600ms timeout, skip <5 fails, 1.5s->3s backoff >=5 fails, 15ms gap, relaxed stale).
 *  - DME 12:225881 == 0 refreshes PN directly so EGS 18:210A hiccups never blank PN; CFW:231 speed held while parked.
 *  - Theme index persisted via CFW_DATA ("theme_v33") in app_start()/app_stop(); fail-fast 1280x480 check in app_open().
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#include "f1_host_gfx.h"
#include "e84_theme_abi.h"

/* ---- Tunable runtime parameters ---- */
#define RENDER_PERIOD_MS  66u    /* 15.15 Hz, 1:1 with LV_DISP_DEF_REFR_PERIOD (tunable: 50 / 33) */
#define EMA_TAU_MS        120u   /* time-constant smoothing across real ECU samples */
#define STALE_FAST_MS     8000u  /* mark polled fast channels '--' only if silent > 8s */
#define STALE_TEMP_MS     15000u /* CLT / IAT stale limit */
#define STALE_OIL_MS      20000u /* Oil temp stale limit */
#define QUERY_TIMEOUT_MS  600u   /* covers real-car mtp03 452-563ms tail spikes */
#define OIL_PERIOD_MS     3000u  /* real app-side throttle for 12:224402 */
#define BARO_PERIOD_MS    30000u /* real app-side throttle for 12:224201 */
#define PN_PERIOD_MS      250u   /* real app-side throttle for 12:225881 (< 2 km/h) */
#define POLL_GAP_MS       15u    /* yield between cycles so mtp03/ZGW is never flooded */
#define BACKOFF_FAILS     5u     /* skip transient timeouts; back off only after 5 straight fails */
#define BACKOFF_MAX_FAILS 8u     /* step from 1.5s probe to 3s cap for offline ECUs */
#define BACKOFF_INIT_MS   1500u
#define BACKOFF_MAX_MS    3000u
#define THEME_PREF_KEY    "theme_v33"

/* ---- Minimal CFW 0.12.0 + LVGL 8.3 ABI declarations ---- */
#define CFW_APP_ABI            1u
#define CFW_APP_OWN_UI         2u
#define CICFW_DATA_SPEED       (1u << 1)
#define CICFW_UI_CONTRACT      "cfw-ui-1:cfw-lvgl8-1:12c1f084590d0b208f48801f9ced98567598507473821fcda4e1e4666bbc5582"
#define CFW_DATA               0
#define CFW_CAR_REPLY_MAX      512u

#define CICFW_KEY_BACK  2u
#define CICFW_KEY_PUSH  8u
#define CICFW_KEY_UP    9u
#define CICFW_KEY_DOWN  10u
#define CICFW_KEY_LEFT  11u
#define CICFW_KEY_RIGHT 12u
#define CICFW_KEY_CW    13u
#define CICFW_KEY_CCW   14u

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

/* CFW host imports (exported by cicfw-app) */
extern uint32_t cfw_time_ms(void);
extern void cfw_exit(void);
extern int cfw_job(CfwJobFn work, CfwJobFn done, void *arg);
extern int cfw_job_cancelled(void);
extern void cfw_sleep_ms(uint32_t ms);
extern void cfw_lock(void);
extern void cfw_unlock(void);
extern long cfw_file_size(int where, const char *name);
extern long cfw_file_read(int where, const char *name, uint32_t offset, void *buffer, uint32_t size);
extern int cfw_file_write(int where, const char *name, const void *bytes, uint32_t size);
extern void cfw_log(const char *fmt, ...);
extern int cfw_car_query(unsigned ecu, const CfwCarStep *steps, unsigned count,
                         uint32_t max_age_ms, uint32_t timeout_ms, CfwCarReply *reply);

/* LVGL 8.3 imports (exported by cicfw-app, LV_COLOR_DEPTH=32) */
typedef struct { int16_t x1, y1, x2, y2; } lv_area_t;
typedef void lv_obj_t;
typedef void lv_disp_t;
#define LV_IMG_CF_TRUE_COLOR 4u
#define LV_OBJ_FLAG_SCROLLABLE (1u << 4)
#define LV_OPA_COVER 255u

extern lv_disp_t *lv_disp_get_default(void);
extern lv_obj_t *lv_disp_get_scr_act(lv_disp_t *disp);
extern void lv_refr_now(lv_disp_t *disp);
extern lv_obj_t *lv_canvas_create(lv_obj_t *parent);
extern void lv_canvas_set_buffer(lv_obj_t *canvas, void *buf, int16_t w, int16_t h, uint32_t cf);
extern void lv_obj_set_pos(lv_obj_t *obj, int16_t x, int16_t y);
extern void lv_obj_set_size(lv_obj_t *obj, int16_t w, int16_t h);
extern void lv_obj_clear_flag(lv_obj_t *obj, uint32_t flag);
extern void lv_obj_set_style_bg_opa(lv_obj_t *obj, uint8_t value, uint32_t selector);
extern void lv_obj_set_style_bg_color(lv_obj_t *obj, uint32_t color, uint32_t selector);
extern void lv_obj_set_style_border_width(lv_obj_t *obj, int16_t value, uint32_t selector);
extern void lv_obj_set_style_pad_left(lv_obj_t *obj, int16_t value, uint32_t selector);
extern void lv_obj_set_style_pad_right(lv_obj_t *obj, int16_t value, uint32_t selector);
extern void lv_obj_set_style_pad_top(lv_obj_t *obj, int16_t value, uint32_t selector);
extern void lv_obj_set_style_pad_bottom(lv_obj_t *obj, int16_t value, uint32_t selector);
extern void lv_obj_invalidate_area(const lv_obj_t *obj, const lv_area_t *area_p);

/* ---- 6 curated theme entry points (5 redesigned v3.1 + #17 Ferrari 296 Corsa) ---- */
extern const e84_theme_plugin_v1_t *theme_entry_06(void);
extern const e84_theme_plugin_v1_t *theme_entry_07(void);
extern const e84_theme_plugin_v1_t *theme_entry_09(void);
extern const e84_theme_plugin_v1_t *theme_entry_10(void);
extern const e84_theme_plugin_v1_t *theme_entry_16(void);
extern const e84_theme_plugin_v1_t *theme_entry_17(void);

#define THEME_COUNT 6

static const e84_theme_plugin_v1_t *get_theme(int idx) {
    switch (idx) {
    case 0: return theme_entry_10(); /* Default: #10 GT-R MFD v2 Flat (fastest 37ms bake) */
    case 1: return theme_entry_09(); /* #09 McLaren 720S */
    case 2: return theme_entry_06(); /* #06 GT3 Boost */
    case 3: return theme_entry_07(); /* #07 RS Runway HUD */
    case 4: return theme_entry_16(); /* #16 BMW iD8.5 Live Trace */
    case 5: return theme_entry_17(); /* #17 Ferrari 296 Corsa */
    default: return theme_entry_10();
    }
}

/* ---- Static framebuffers & host state (zero malloc, single LVGL 0xFFRRGGBB buffer!) ---- */
static e84_theme_buf_t g_buf;
static e84_host_api_t  g_api;
static uint32_t        g_lv_fb[CIC_SCREEN_W * CIC_SCREEN_H];
static e84_dirty_list_t g_dl;

static lv_obj_t *g_canvas = NULL;
static int g_visible = 0;
static int g_theme_idx = 0;
static int g_baked_theme_idx = -1;
static int g_need_bake = 1;
static int g_force_widgets = 0;
static int g_poll_running = 0;
static uint32_t g_frame_seq = 0;
static uint32_t g_last_slow_ms = 0;
static uint32_t g_last_render_ms = 0;

/* ---- Host fast-gfx helper for waveform ring buffer ---- */
extern void e84_fast_set_boost_trace(const uint8_t *hist, int32_t cnt, uint32_t seq,
                                     int32_t map_mbar, int32_t baro_mbar);

static telemetry_snapshot_t g_live;
static int32_t g_target_rpm = 0, g_target_spd = 0, g_target_trq = 0, g_target_boost_x100 = 0;
static int32_t g_smooth_rpm = 0, g_smooth_spd = 0, g_smooth_trq = 0, g_smooth_boost_x100 = 0;
static int32_t g_baro_mbar = 1013;
static int32_t g_last_map_mbar = 0;
static int32_t g_boost_peak_x100 = 0;
static int g_boost_valid = 0;
static uint8_t  g_boost_hist[48];
static int32_t  g_boost_hist_cnt = 0;
static uint32_t g_boost_hist_seq = 0;

static uint16_t get_u16be(const uint8_t *p) { return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }
static int16_t  get_s16be(const uint8_t *p) { return (int16_t)get_u16be(p); }
static int16_t  get_s16le(const uint8_t *p) { return (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8)); }
static uint32_t get_u32be(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static int is_visible(void) {
    int v;
    cfw_lock();
    v = g_visible;
    cfw_unlock();
    return v;
}

static int ecu_slot(unsigned ecu) {
    if (ecu == 0x12u) return 0;
    if (ecu == 0x18u) return 1;
    if (ecu == 0x29u) return 2;
    return -1;
}

static uint32_t g_ecu_fail[3];
static uint32_t g_ecu_next_ms[3];
static uint8_t  g_ecu_backoff[3];
static int      g_poll_did_query = 0;

static int ecu_ready(unsigned ecu, uint32_t now) {
    int idx = ecu_slot(ecu);
    if (idx < 0 || !g_ecu_backoff[idx]) return 1;
    return ((int32_t)(now - g_ecu_next_ms[idx]) >= 0);
}

static int query_1(unsigned ecu, const uint8_t *req, uint32_t rlen, uint32_t max_age, CfwCarReply *rep) {
    CfwCarStep st;
    int idx = ecu_slot(ecu);
    uint32_t now = cfw_time_ms();
    if (!is_visible() || cfw_job_cancelled()) return -1;
    if (!ecu_ready(ecu, now)) return 2;
    g_poll_did_query = 1;
    st.bytes = req;
    st.size = rlen;
    int rc = cfw_car_query(ecu, &st, 1u, max_age, QUERY_TIMEOUT_MS, rep);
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

static int32_t smooth_step(int32_t cur, int32_t tgt, uint32_t alpha_256) {
    int32_t d = tgt - cur;
    if (d >= -1 && d <= 1) return tgt;
    int32_t step = (d * (int32_t)alpha_256) / 256;
    if (step == 0) step = (d > 0) ? 1 : -1;
    return cur + step;
}

/* ---- Background polling job: real app-side throttling, full-speed Boost, early hide abort ---- */
static void poll_work(void *arg) {
    (void)arg;
    static const uint8_t r_4000[3] = {0x22, 0x40, 0x00}; /* DME bundle: RPM, TRQ, CLT, IAT */
    static const uint8_t r_480b[3] = {0x22, 0x48, 0x0B}; /* DME accelerator pedal */
    static const uint8_t r_4205[3] = {0x22, 0x42, 0x05}; /* DME MAP boost pressure (mbar) */
    static const uint8_t r_4201[3] = {0x22, 0x42, 0x01}; /* DME barometric pressure (mbar) */
    static const uint8_t r_5881[3] = {0x22, 0x58, 0x81}; /* DME P/N check (< 2 km/h only) */
    static const uint8_t r_4402[3] = {0x22, 0x44, 0x02}; /* DME oil temp (3s throttle) */
    static const uint8_t r_e0a[2]  = {0x21, 0x0A};       /* EGS real 8-speed gear */
    static const uint8_t r_d02[2]  = {0x21, 0x02};       /* DSC steer / brake */
    CfwCarReply rep;
    uint32_t cycle = 0;
    uint32_t hide_since_ms = 0;
    uint32_t last_oil_ms = 0, last_baro_ms = 0, last_5881_ms = 0;
    int has_oil = 0, has_baro = 0, has_5881 = 0, gear_dme_valid = 0;
    uint8_t gear_dme = 1;

    while (!cfw_job_cancelled()) {
        if (!is_visible()) {
            uint32_t t = cfw_time_ms();
            if (hide_since_ms == 0u) hide_since_ms = t;
            cfw_sleep_ms((t - hide_since_ms > 1000u) ? 500u : 250u);
            continue;
        }
        hide_since_ms = 0u;
        g_poll_did_query = 0;

        /* 0. Read BARO BEFORE first MAP sample so high-altitude startup never skews initial boost */
        uint32_t now = cfw_time_ms();
        if (!has_baro || (now - last_baro_ms) >= BARO_PERIOD_MS) {
            if (query_1(0x12, r_4201, 3, 30000u, &rep) == 0 && rep.size >= 5) {
                int32_t baro = (int32_t)(((uint32_t)get_u16be(rep.bytes + 3) * 5u + 64u) / 128u);
                if (baro >= 700 && baro <= 1150) {
                    cfw_lock();
                    g_baro_mbar = baro;
                    cfw_unlock();
                }
                has_baro = 1;
                last_baro_ms = cfw_time_ms();
            }
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 1. Fast DME bundle: RPM, TRQ, CLT, IAT */
        if (query_1(0x12, r_4000, 3, 0u, &rep) == 0 && rep.size >= 31) {
            uint32_t ts = cfw_time_ms();
            uint16_t rpm = (uint16_t)(get_u16be(rep.bytes + 13) >> 2);
            int16_t  iat = (int16_t)((int32_t)rep.bytes[21] * 3 / 4 - 48);
            int16_t  clt = (int16_t)((int32_t)rep.bytes[22] * 3 / 4 - 48);
            int32_t  trq_x10 = (int32_t)get_s16be(rep.bytes + 29) * 5;
            cfw_lock();
            g_target_rpm = rpm;
            g_target_trq = trq_x10;
            g_live.rpm_valid = true;    g_live.rpm_updated_ms = ts;
            g_live.torque_valid = true; g_live.torque_updated_ms = ts;
            g_live.iat.value_c = iat;   g_live.iat.valid = true;     g_live.iat.updated_ms = ts;
            g_live.coolant.value_c = clt; g_live.coolant.valid = true; g_live.coolant.updated_ms = ts;
            cfw_unlock();
            if (cycle == 0u) cfw_log("POLL_4000 rpm=%u trq_x10=%d clt=%d iat=%d", (unsigned)rpm, (int)trq_x10, (int)clt, (int)iat);
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 2. Accelerator pedal 12:22480B */
        if (query_1(0x12, r_480b, 3, 0u, &rep) == 0 && rep.size >= 5) {
            uint32_t ts = cfw_time_ms();
            uint16_t praw = get_u16be(rep.bytes + 3);
            uint32_t pct = ((uint32_t)praw * 100u + 32768u) >> 16;
            if (pct > 100u) pct = 100u;
            cfw_lock();
            g_live.thr_pct = (uint8_t)pct;
            g_live.thr_valid = true;
            g_live.thr_updated_ms = ts;
            cfw_unlock();
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 3. Boost 12:224205 EVERY cycle (full-speed boost + real-sample waveform) */
        if (query_1(0x12, r_4205, 3, 0u, &rep) == 0 && rep.size >= 5) {
            uint32_t ts = cfw_time_ms();
            int32_t map_mbar = (int32_t)(((uint32_t)get_u16be(rep.bytes + 3) * 5u + 32u) / 64u);
            if (map_mbar >= 500) {
                cfw_lock();
                int32_t b_mbar = map_mbar - g_baro_mbar;
                if (b_mbar < 0) b_mbar = 0;
                int32_t b_x100 = (b_mbar + 5) / 10;
                if (b_x100 > 150) b_x100 = 150;
                g_target_boost_x100 = b_x100;
                if (b_x100 > g_boost_peak_x100) g_boost_peak_x100 = b_x100;
                g_last_map_mbar = map_mbar;
                if (g_boost_hist_cnt < 48) {
                    g_boost_hist[g_boost_hist_cnt++] = (uint8_t)b_x100;
                } else {
                    memmove(g_boost_hist, g_boost_hist + 1, 47);
                    g_boost_hist[47] = (uint8_t)b_x100;
                }
                g_boost_hist_seq++;
                g_boost_valid = 1;
                g_live.g_updated_ms = ts;
                cfw_unlock();
            }
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 4. EGS real 8-speed gear EVERY cycle; locked speed read & safe gear_dme handling */
        int32_t spd_x10;
        cfw_lock();
        spd_x10 = g_target_spd;
        cfw_unlock();
        if (spd_x10 >= 20) {
            gear_dme = 1u; /* moving: definitively NOT P/N */
            gear_dme_valid = 1;
        } else {
            now = cfw_time_ms();
            if (!has_5881 || (now - last_5881_ms) >= PN_PERIOD_MS) {
                if (query_1(0x12, r_5881, 3, 250u, &rep) == 0 && rep.size >= 4) {
                    uint32_t ts = cfw_time_ms();
                    gear_dme = rep.bytes[3];
                    gear_dme_valid = 1;
                    /* Refresh PN directly from DME so EGS 18:210A timeouts never drop PN to '-' */
                    if (gear_dme == 0u) {
                        cfw_lock();
                        if (g_target_spd < 10) {
                            g_live.gear_mode = GEAR_P;
                            g_live.gear_num = 0;
                            g_live.gear_valid = true;
                            g_live.gear_updated_ms = ts;
                        }
                        cfw_unlock();
                    }
                }
                has_5881 = 1;
                last_5881_ms = cfw_time_ms();
            }
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        if (query_1(0x18, r_e0a, 2, 0u, &rep) == 0 && rep.size >= 4) {
            uint32_t ts = cfw_time_ms();
            uint8_t ge = rep.bytes[3];
            cfw_lock();
            if (ge == 0x0Au) {
                g_live.gear_mode = GEAR_R; g_live.gear_num = 0;
                g_live.gear_valid = true;  g_live.gear_updated_ms = ts;
            } else if (gear_dme_valid && gear_dme == 0u && g_target_spd < 10) {
                g_live.gear_mode = GEAR_P; g_live.gear_num = 0;
                g_live.gear_valid = true;  g_live.gear_updated_ms = ts;
            } else if (ge >= 1u && ge <= 8u) {
                g_live.gear_mode = GEAR_D; g_live.gear_num = ge;
                g_live.gear_valid = true;  g_live.gear_updated_ms = ts;
            } else if (!g_live.gear_valid) {
                g_live.gear_mode = GEAR_UNKNOWN; g_live.gear_num = 0;
                g_live.gear_valid = true;        g_live.gear_updated_ms = ts;
            }
            cfw_unlock();
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 5. DSC steer / brake every 2nd cycle (and cycle 0) */
        if (cycle == 0u || (cycle & 1u) == 1u) {
            if (query_1(0x29, r_d02, 2, 0u, &rep) == 0 && rep.size >= 12) {
                uint32_t ts = cfw_time_ms();
                int16_t str_x10 = get_s16le(rep.bytes + 2);
                int16_t brk_raw = get_s16le(rep.bytes + 6);
                cfw_lock();
                g_live.steer_deg_x10 = str_x10;
                g_live.steer_valid = true;
                g_live.steer_updated_ms = ts;
                g_live.brk_active = (brk_raw > 200);
                g_live.brk_valid = true;
                g_live.brk_updated_ms = ts;
                cfw_unlock();
            }
        }
        if (!is_visible() || cfw_job_cancelled()) continue;

        /* 6. Real app-side 3s oil temp throttle */
        now = cfw_time_ms();
        if (!has_oil || (now - last_oil_ms) >= OIL_PERIOD_MS) {
            if (query_1(0x12, r_4402, 3, 3000u, &rep) == 0 && rep.size >= 5) {
                uint32_t ts = cfw_time_ms();
                int16_t oil = (int16_t)((int32_t)get_u16be(rep.bytes + 3) * 3 / 4 - 48);
                cfw_lock();
                g_live.oil.value_c = oil; g_live.oil.valid = true; g_live.oil.updated_ms = ts;
                cfw_unlock();
                has_oil = 1;
                last_oil_ms = ts;
            }
        }
        cycle++;
        /* Sleep 200ms when all ECUs are in backoff (prevents 100% CPU busy-spin);
         * otherwise yield 15ms so mtp03/ZGW is never flooded back-to-back. */
        cfw_sleep_ms(g_poll_did_query ? POLL_GAP_MS : 200u);
    }
    cfw_lock();
    g_poll_running = 0;
    cfw_unlock();
}

/* ---- Direct LVGL invalidation (zero pixel copy/shift!) + synchronous frame commit ---- */
static void flush_dirty_to_lvgl(int full) {
    if (!g_canvas) return;
    if (!full && g_dl.count == 0) return;
    if (full) {
        lv_area_t a = {0, 0, CIC_SCREEN_W - 1, CIC_SCREEN_H - 1};
        lv_obj_invalidate_area(g_canvas, &a);
    } else {
        for (int k = 0; k < g_dl.count; ++k) {
            int x0 = g_dl.rects[k].x, y0 = g_dl.rects[k].y;
            int x1 = x0 + g_dl.rects[k].w - 1, y1 = y0 + g_dl.rects[k].h - 1;
            if (x0 < 0) x0 = 0;
            if (y0 < 0) y0 = 0;
            if (x1 >= CIC_SCREEN_W) x1 = CIC_SCREEN_W - 1;
            if (y1 >= CIC_SCREEN_H) y1 = CIC_SCREEN_H - 1;
            if (x0 > x1 || y0 > y1) continue;
            lv_area_t a = {(int16_t)x0, (int16_t)y0, (int16_t)x1, (int16_t)y1};
            lv_obj_invalidate_area(g_canvas, &a);
        }
    }
    /* Force immediate LVGL commit so paint() presents on this exact tick (zero black first frame / 800ms lag) */
    lv_refr_now(lv_disp_get_default());
}

/* ---- CFW App callbacks ---- */
static int app_start(void) {
    memset(&g_live, 0, sizeof(g_live));
    f1_host_gfx_init(&g_api, &g_buf);
    if (cfw_file_size(CFW_DATA, THEME_PREF_KEY) >= 1) {
        uint8_t ch = 0;
        if (cfw_file_read(CFW_DATA, THEME_PREF_KEY, 0u, &ch, 1u) == 1 && ch >= '0' && ch < (uint8_t)('0' + THEME_COUNT)) {
            g_theme_idx = (int)(ch - '0');
        }
    }
    return 0;
}

static void app_stop(void) {
    uint8_t ch = (uint8_t)('0' + (g_theme_idx >= 0 && g_theme_idx < THEME_COUNT ? g_theme_idx : 0));
    cfw_lock();
    g_visible = 0;
    cfw_unlock();
    (void)cfw_file_write(CFW_DATA, THEME_PREF_KEY, &ch, 1u);
}

static int app_open(void *ui, int width, int height) {
    (void)ui;
    cfw_log("e84-sport: open %dx%d theme=%d", width, height, g_theme_idx);
    if (width != CIC_SCREEN_W || height != CIC_SCREEN_H) {
        cfw_log("e84-sport: unsupported screen %dx%d (need %dx%d)", width, height, CIC_SCREEN_W, CIC_SCREEN_H);
        return -1;
    }
    lv_disp_t *disp = lv_disp_get_default();
    lv_obj_t *scr = lv_disp_get_scr_act(disp);
    if (!scr) {
        cfw_log("e84-sport: lv_disp_get_scr_act returned NULL");
        return -1;
    }
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(scr, 0x050608u, 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(scr, 0, 0);
    lv_obj_set_style_pad_left(scr, 0, 0);
    lv_obj_set_style_pad_right(scr, 0, 0);
    lv_obj_set_style_pad_top(scr, 0, 0);
    lv_obj_set_style_pad_bottom(scr, 0, 0);

    g_canvas = lv_canvas_create(scr);
    lv_canvas_set_buffer(g_canvas, g_lv_fb, CIC_SCREEN_W, CIC_SCREEN_H, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_pos(g_canvas, 0, 0);
    lv_obj_set_size(g_canvas, CIC_SCREEN_W, CIC_SCREEN_H);
    g_need_bake = 1;
    g_baked_theme_idx = -1;
    return 0;
}

static void app_visible(int on) {
    cfw_lock();
    g_visible = on ? 1 : 0;
    if (on) {
        if (g_baked_theme_idx != g_theme_idx) {
            g_need_bake = 1;
        } else {
            /* Returning from PDC / hide on the SAME theme: keep baked bg & LUTs, clear trace gap! */
            g_boost_hist_cnt = 0;
            g_boost_hist_seq++;
            g_force_widgets = 1;
            g_last_slow_ms = 0u;
            g_last_render_ms = 0u;
        }
        int run = g_poll_running;
        if (!run) g_poll_running = 1;
        cfw_unlock();
        if (!run && cfw_job(poll_work, NULL, NULL) != 0) {
            cfw_lock();
            g_poll_running = 0;
            cfw_unlock();
        }
        return;
    }
    cfw_unlock();
}

static int app_key(const CicFwKeyEventV1 *k) {
    if (!k || !k->pressed) return 0;
    if (k->key == CICFW_KEY_BACK) { cfw_exit(); return 1; }
    if (k->key == CICFW_KEY_CW || k->key == CICFW_KEY_PUSH ||
        k->key == CICFW_KEY_RIGHT || k->key == CICFW_KEY_DOWN) {
        g_theme_idx = (g_theme_idx + 1) % THEME_COUNT;
        g_need_bake = 1;
        return 1;
    }
    if (k->key == CICFW_KEY_CCW || k->key == CICFW_KEY_LEFT || k->key == CICFW_KEY_UP) {
        g_theme_idx = (g_theme_idx + THEME_COUNT - 1) % THEME_COUNT;
        g_need_bake = 1;
        return 1;
    }
    return 0;
}

static void app_data(uint32_t id, const uint8_t *bytes, unsigned size) {
    if (!bytes || size < 8 || id != 231u) return;
    uint32_t now = cfw_time_ms();
    cfw_lock();
    g_target_spd = (int32_t)get_u32be(bytes + 4); /* km/h * 10 */
    g_live.speed_valid = true;
    g_live.speed_updated_ms = now;
    cfw_unlock();
}

static void app_tick(uint32_t elapsed_ms) {
    (void)elapsed_ms;
    if (!is_visible() || !g_canvas) return;
    uint32_t now = cfw_time_ms();

    /* Align non-bake renders 1:1 with LVGL 66ms (15.15 Hz); bake/switch bypasses throttle */
    bool need_bake = (g_need_bake != 0) || (g_baked_theme_idx != g_theme_idx);
    if (!need_bake && g_last_render_ms != 0u && (now - g_last_render_ms) < RENDER_PERIOD_MS) return;

    uint32_t dt = (g_last_render_ms == 0u) ? RENDER_PERIOD_MS : (now - g_last_render_ms);
    if (dt < 1u) dt = 1u;
    if (dt > 500u) dt = 500u;
    uint32_t alpha_256 = (dt * 256u) / (dt + EMA_TAU_MS);
    if (alpha_256 < 32u) alpha_256 = 32u;
    if (alpha_256 > 256u) alpha_256 = 256u;
    g_last_render_ms = now;

    telemetry_snapshot_t snap;
    uint8_t hist_copy[48];
    int32_t hist_cnt, map_mb, baro_mb;
    uint32_t hist_seq;
    int force_widgets = g_force_widgets;
    g_force_widgets = 0;

    cfw_lock();
    g_smooth_rpm = smooth_step(g_smooth_rpm, g_target_rpm, alpha_256);
    g_smooth_spd = smooth_step(g_smooth_spd, g_target_spd, alpha_256);
    g_smooth_trq = smooth_step(g_smooth_trq, g_target_trq, alpha_256);
    g_smooth_boost_x100 = smooth_step(g_smooth_boost_x100, g_target_boost_x100, alpha_256);
    snap = g_live;
    snap.rpm = (uint16_t)(g_smooth_rpm < 0 ? 0 : g_smooth_rpm);
    snap.speed_kmh = (uint16_t)(g_smooth_spd < 0 ? 0 : (g_smooth_spd + 5) / 10);
    snap.torque_raw_nm = (int16_t)((g_smooth_trq + 5) / 10);
    snap.torque_ema_x10 = g_smooth_trq;
    snap.g_total_x100 = (uint16_t)(g_smooth_boost_x100 < 0 ? 0 : g_smooth_boost_x100);
    snap.g_max_x100 = (uint16_t)(g_boost_peak_x100 < 0 ? 0 : g_boost_peak_x100);
    snap.g_valid = (g_boost_valid != 0);
    hist_cnt = g_boost_hist_cnt;
    hist_seq = g_boost_hist_seq;
    map_mb = g_last_map_mbar;
    baro_mb = g_baro_mbar;
    if (hist_cnt > 0) memcpy(hist_copy, g_boost_hist, (size_t)hist_cnt);
    cfw_unlock();

    /* Expire stale polled values after prolonged ECU silence (show '--' instead of frozen old data).
     * CFW:231 speed is pushed over HmiMain's local pipe (not mtp03), so keep it valid while parked at 0 km/h. */
    if (snap.rpm_valid && (now - snap.rpm_updated_ms) > STALE_FAST_MS) snap.rpm_valid = false;
    if (snap.torque_valid && (now - snap.torque_updated_ms) > STALE_FAST_MS) snap.torque_valid = false;
    if (snap.gear_valid && (now - snap.gear_updated_ms) > STALE_FAST_MS) snap.gear_valid = false;
    if (snap.thr_valid && (now - snap.thr_updated_ms) > STALE_FAST_MS) snap.thr_valid = false;
    if (snap.brk_valid && (now - snap.brk_updated_ms) > STALE_FAST_MS) snap.brk_valid = false;
    if (snap.steer_valid && (now - snap.steer_updated_ms) > STALE_FAST_MS) snap.steer_valid = false;
    if (snap.g_valid && (now - snap.g_updated_ms) > STALE_FAST_MS) snap.g_valid = false;
    if (snap.coolant.valid && (now - snap.coolant.updated_ms) > STALE_TEMP_MS) snap.coolant.valid = false;
    if (snap.iat.valid && (now - snap.iat.updated_ms) > STALE_TEMP_MS) snap.iat.valid = false;
    if (snap.oil.valid && (now - snap.oil.updated_ms) > STALE_OIL_MS) snap.oil.valid = false;

    e84_fast_set_boost_trace(hist_copy, hist_cnt, hist_seq, map_mb, baro_mb);

    const e84_theme_plugin_v1_t *tp = get_theme(g_theme_idx);
    int full = 0;
    if (need_bake) {
        g_need_bake = 0;
        g_baked_theme_idx = g_theme_idx;
        full = 1;
        g_api.reset_buf_state();
        tp->bake(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, g_theme_idx, THEME_COUNT);
        g_last_slow_ms = now;
    }

    bool do_slow = full || force_widgets || (g_last_slow_ms == 0u) || (now - g_last_slow_ms >= 1000u);
    if (do_slow) g_last_slow_ms = now;

    e84_theme_frame_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.snap = &snap;
    ctx.bus_mode = BUS_MODE_HYBRID_UDS;
    ctx.rpm_shift_flash = 6500;
    ctx.rpm_redline = 7000;
    ctx.torque_max_nm = 350;
    ctx.frame_seq = g_frame_seq++;
    ctx.now_ms_lo = now;
    ctx.do_slow = do_slow;
    ctx.force_full = (full != 0) || (force_widgets != 0);
    ctx.theme_slot_idx = g_theme_idx;
    ctx.theme_slot_total = THEME_COUNT;

    g_dl.count = 0;
    g_dl.drawn_px = 0;
    tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
    flush_dirty_to_lvgl(full);
}

static const CfwApp g_app = {
    CFW_APP_ABI,
    sizeof(CfwApp),
    CFW_APP_OWN_UI,
    CICFW_DATA_SPEED,
    CICFW_UI_CONTRACT,
    app_start,
    app_stop,
    app_open,
    app_visible,
    app_key,
    NULL,
    app_tick,
    NULL,
    NULL,
    NULL,
    app_data
};

const CfwApp *cfw_app_query(void) { return &g_app; }
