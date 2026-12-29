/* E84 Sport v3.0.0 — CFW 0.12.0 isolated app hosting the 8 user-approved 1:1 C99 themes
 * (#01, #04, #06 [fixed], #07 [fixed], #08, #09, #10, #16; #13 removed).
 *
 * Fixes vs v2.0.0:
 *  - Pixel-identical 1:1 C99 renderer + 9-face AA typography via LVGL 8.3 lv_canvas (dirty-rect blit).
 *  - Uses DME 12:22480B (accelerator pedal) instead of 12:224600 (throttle butterfly).
 *  - Scales CFW:234 by verified ~0.026 m/s^2/raw (~0.00265 G/raw); reserves lat_g for DSC decoding.
 *  - Background Data Matrix CSV logger (CFW_USB) records raw 29:2102, 29:2104, 12:224600 vs 12:22480B
 *    vs 18:2103, and sweeps 29:2106..29:211F round-robin (1 req/cycle) without slowing the UI.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#include "f1_host_gfx.h"
#include "e84_theme_abi.h"

/* ---- Minimal CFW 0.12.0 + LVGL 8.3 ABI declarations (no external headers needed) ---- */
#define CFW_APP_ABI            1u
#define CFW_APP_OWN_UI         2u
#define CICFW_DATA_SPEED       (1u << 1)
#define CICFW_DATA_ACCELERATION (1u << 4)
#define CICFW_UI_CONTRACT      "cfw-ui-1:cfw-lvgl8-1:12c1f084590d0b208f48801f9ced98567598507473821fcda4e1e4666bbc5582"
#define CFW_USB                2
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
extern int cfw_file_append(int where, const char *name, const void *bytes, uint32_t size);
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

/* ---- 8 approved theme entry points (renamed at compile time via -De84_theme_entry_v1=...) ---- */
extern const e84_theme_plugin_v1_t *theme_entry_01(void);
extern const e84_theme_plugin_v1_t *theme_entry_04(void);
extern const e84_theme_plugin_v1_t *theme_entry_06(void);
extern const e84_theme_plugin_v1_t *theme_entry_07(void);
extern const e84_theme_plugin_v1_t *theme_entry_08(void);
extern const e84_theme_plugin_v1_t *theme_entry_09(void);
extern const e84_theme_plugin_v1_t *theme_entry_10(void);
extern const e84_theme_plugin_v1_t *theme_entry_16(void);

#define THEME_COUNT 8

static const e84_theme_plugin_v1_t *get_theme(int idx) {
    switch (idx) {
    case 0: return theme_entry_01();
    case 1: return theme_entry_04();
    case 2: return theme_entry_06();
    case 3: return theme_entry_07();
    case 4: return theme_entry_08();
    case 5: return theme_entry_09();
    case 6: return theme_entry_10();
    case 7: return theme_entry_16();
    default: return theme_entry_01();
    }
}

/* ---- Static framebuffers & host state (zero malloc!) ---- */
static e84_theme_buf_t g_buf;
static e84_host_api_t  g_api;
static uint32_t        g_fb[CIC_SCREEN_W * CIC_SCREEN_H];     /* native 0xRRGGBBFF */
static uint32_t        g_lv_fb[CIC_SCREEN_W * CIC_SCREEN_H];  /* LVGL 32-bit LE 0xFFRRGGBB */
static e84_dirty_list_t g_dl;

static lv_obj_t *g_canvas = NULL;
static int g_visible = 0;
static int g_theme_idx = 0;
static int g_need_bake = 1;
static int g_poll_running = 0;
static uint32_t g_frame_seq = 0;
static uint32_t g_last_slow_ms = 0;
static uint32_t g_matrix_rows = 0;

static telemetry_snapshot_t g_live;
static int32_t g_target_rpm = 0, g_target_spd = 0, g_target_trq = 0;
static int32_t g_smooth_rpm = 0, g_smooth_spd = 0, g_smooth_trq = 0;
static uint32_t g_push_spd_ms = 0;
static int g_has_push_spd = 0;
static uint8_t g_matrix_d02[24]; static uint32_t g_matrix_d02_len = 0;
static uint8_t g_matrix_d04[24]; static uint32_t g_matrix_d04_len = 0;
static uint8_t g_matrix_butterfly = 0;
static uint8_t g_matrix_egs_ped = 0;
static uint16_t g_matrix_ped_raw = 0;

static uint16_t get_u16be(const uint8_t *p) { return (uint16_t)(((uint16_t)p[0] << 8) | p[1]); }
static int16_t  get_s16be(const uint8_t *p) { return (int16_t)get_u16be(p); }
static int16_t  get_s16le(const uint8_t *p) { return (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8)); }
static uint32_t get_u32be(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static void fmt_hex(const uint8_t *b, uint32_t n, char *out, uint32_t cap) {
    static const char hx[] = "0123456789ABCDEF";
    uint32_t i, o = 0;
    for (i = 0; i < n && o + 3u < cap; ++i) {
        out[o++] = hx[b[i] >> 4];
        out[o++] = hx[b[i] & 0x0Fu];
    }
    out[o] = 0;
}

static int query_1(unsigned ecu, const uint8_t *req, uint32_t rlen, uint32_t max_age, CfwCarReply *rep) {
    CfwCarStep st;
    st.bytes = req;
    st.size = rlen;
    return cfw_car_query(ecu, &st, 1u, max_age, 600u, rep);
}

static char g_csv_buf[4096];
static uint32_t g_csv_len = 0;
static void matrix_flush(void) {
    if (g_csv_len == 0) return;
    (void)cfw_file_append(CFW_USB, "e84_dsc_matrix.csv", g_csv_buf, g_csv_len);
    g_csv_len = 0;
}
static void matrix_append_row(uint32_t now, uint8_t sweep_did, const uint8_t *sweep_b, uint32_t sweep_n,
                              int32_t spd_x10, int32_t acc_raw, int16_t str_x10, int16_t brk_raw,
                              uint16_t rpm, int16_t trq_x10, uint16_t ped_raw, uint8_t bfly, uint8_t e03,
                              const uint8_t *d02, uint32_t d02_n, const uint8_t *d04, uint32_t d04_n) {
    char h02[64], h04[64], hsw[64], line[360];
    if (g_matrix_rows >= 20000u) return;
    if (g_matrix_rows == 0 && g_csv_len == 0) {
        const char *hdr = "ts_ms,spd_x10,acc_raw,str_x10,brk_raw,rpm,trq_x10,ped_raw,thr_bfly_pct,egs_ped,d02_hex,d04_hex,sweep_did,sweep_hex\n";
        uint32_t hl = (uint32_t)strlen(hdr);
        memcpy(g_csv_buf, hdr, hl);
        g_csv_len = hl;
    }
    fmt_hex(d02, d02_n, h02, sizeof(h02));
    fmt_hex(d04, d04_n, h04, sizeof(h04));
    fmt_hex(sweep_b, sweep_n, hsw, sizeof(hsw));
    int n = snprintf(line, sizeof(line), "%u,%d,%d,%d,%d,%u,%d,%u,%u,%u,%s,%s,21%02X,%s\n",
                     now, (int)spd_x10, (int)acc_raw, (int)str_x10, (int)brk_raw,
                     (unsigned)rpm, (int)trq_x10, (unsigned)ped_raw, (unsigned)bfly, (unsigned)e03,
                     h02, h04, (unsigned)sweep_did, hsw);
    if (n > 0 && n < (int)sizeof(line)) {
        if (g_csv_len + (uint32_t)n >= sizeof(g_csv_buf)) matrix_flush();
        memcpy(g_csv_buf + g_csv_len, line, (uint32_t)n);
        g_csv_len += (uint32_t)n;
        g_matrix_rows++;
    }
}

/* ---- Background polling + data matrix job ---- */
static void poll_work(void *arg) {
    (void)arg;
    static const uint8_t r_4000[3] = {0x22, 0x40, 0x00};
    static const uint8_t r_480b[3] = {0x22, 0x48, 0x0B}; /* Accelerator pedal (FIX vs v2.0.0) */
    static const uint8_t r_4600[3] = {0x22, 0x46, 0x00}; /* Throttle butterfly (matrix compare) */
    static const uint8_t r_5881[3] = {0x22, 0x58, 0x81}; /* DME P/N check */
    static const uint8_t r_4402[3] = {0x22, 0x44, 0x02}; /* Oil temp */
    static const uint8_t r_e0a[2]  = {0x21, 0x0A};       /* EGS real 8-speed gear */
    static const uint8_t r_e03[2]  = {0x21, 0x03};       /* EGS pedal % (matrix compare) */
    static const uint8_t r_d02[2]  = {0x21, 0x02};       /* DSC steer/brake/lon */
    static const uint8_t r_d04[2]  = {0x21, 0x04};       /* DSC full raw for matrix */
    CfwCarReply rep;
    uint32_t cycle = 0;
    uint8_t sweep_did = 0x06;
    uint8_t gear_dme = 0;

    while (!cfw_job_cancelled()) {
        if (!g_visible) { cfw_sleep_ms(120); continue; }
        uint32_t now = cfw_time_ms();

        /* 1. Fast DME bundle: RPM, TRQ, CLT, IAT */
        if (query_1(0x12, r_4000, 3, 0, &rep) == 0 && rep.size >= 31) {
            uint16_t rpm = (uint16_t)(get_u16be(rep.bytes + 13) >> 2);
            int16_t  iat = (int16_t)((int32_t)rep.bytes[21] * 3 / 4 - 48);
            int16_t  clt = (int16_t)((int32_t)rep.bytes[22] * 3 / 4 - 48);
            int32_t  trq_x10 = (int32_t)get_s16be(rep.bytes + 29) * 5;
            cfw_lock();
            g_target_rpm = rpm;
            g_target_trq = trq_x10;
            g_live.rpm_valid = true;
            g_live.rpm_updated_ms = now;
            g_live.torque_valid = true;
            g_live.torque_updated_ms = now;
            g_live.iat.value_c = iat; g_live.iat.valid = true; g_live.iat.updated_ms = now;
            g_live.coolant.value_c = clt; g_live.coolant.valid = true; g_live.coolant.updated_ms = now;
            cfw_unlock();
            if (cycle == 0) cfw_log("POLL_4000 rpm=%u trq_x10=%d clt=%d iat=%d", (unsigned)rpm, (int)trq_x10, (int)clt, (int)iat);
        }

        /* 2. Accelerator pedal 12:22480B (FIX: real driver gas pedal!) */
        if (query_1(0x12, r_480b, 3, 0, &rep) == 0 && rep.size >= 5) {
            uint16_t praw = get_u16be(rep.bytes + 3);
            uint32_t pct = ((uint32_t)praw * 100u + 32768u) >> 16;
            if (pct > 100u) pct = 100u;
            cfw_lock();
            g_matrix_ped_raw = praw;
            g_live.thr_pct = (uint8_t)pct;
            g_live.thr_valid = true;
            g_live.thr_updated_ms = now;
            cfw_unlock();
        }

        /* 3. EGS real 8-speed gear; query DME 12:225881 only near standstill (< 2 km/h) for P/N */
        if (g_target_spd < 20 && query_1(0x12, r_5881, 3, 250, &rep) == 0 && rep.size >= 4) {
            gear_dme = rep.bytes[3];
        }
        if (query_1(0x18, r_e0a, 2, 0, &rep) == 0 && rep.size >= 4) {
            uint8_t ge = rep.bytes[3];
            cfw_lock();
            if (ge == 0x0A) { g_live.gear_mode = GEAR_R; g_live.gear_num = 0; }
            else if (gear_dme == 0 && g_target_spd < 10) { g_live.gear_mode = GEAR_P; g_live.gear_num = 0; }
            else if (ge >= 1 && ge <= 8) { g_live.gear_mode = GEAR_M; g_live.gear_num = ge; }
            else { g_live.gear_mode = GEAR_D; g_live.gear_num = 1; }
            g_live.gear_valid = true;
            g_live.gear_updated_ms = now;
            cfw_unlock();
        }

        /* 4. DSC 29:2102 steer / brake / raw tail for matrix */
        int16_t str_x10 = 0, brk_raw = 0;
        if (query_1(0x29, r_d02, 2, 0, &rep) == 0 && rep.size >= 12) {
            str_x10 = get_s16le(rep.bytes + 2);
            brk_raw = get_s16le(rep.bytes + 6);
            cfw_lock();
            g_live.steer_deg_x10 = str_x10;
            g_live.steer_valid = true;
            g_live.steer_updated_ms = now;
            g_live.brk_active = (brk_raw > 200);
            g_live.brk_valid = true;
            g_live.brk_updated_ms = now;
            g_matrix_d02_len = rep.size > 24 ? 24 : rep.size;
            memcpy(g_matrix_d02, rep.bytes, g_matrix_d02_len);
            cfw_unlock();
        }

        /* 5. Staggered slow/matrix tier: max 1 extra query per cycle (no burst stalls) */
        switch (cycle % 5u) {
        case 0u:
            if (query_1(0x12, r_4402, 3, 3000, &rep) == 0 && rep.size >= 5) {
                int16_t oil = (int16_t)((int32_t)get_u16be(rep.bytes + 3) * 3 / 4 - 48);
                cfw_lock();
                g_live.oil.value_c = oil; g_live.oil.valid = true; g_live.oil.updated_ms = now;
                cfw_unlock();
            }
            break;
        case 1u:
            if (query_1(0x12, r_4600, 3, 0, &rep) == 0 && rep.size >= 5) {
                g_matrix_butterfly = (uint8_t)(((uint32_t)get_u16be(rep.bytes + 3) * 100u) >> 12);
            }
            break;
        case 2u:
            if (query_1(0x18, r_e03, 2, 0, &rep) == 0 && rep.size >= 3) {
                g_matrix_egs_ped = rep.bytes[2];
            }
            break;
        case 3u:
            if (query_1(0x29, r_d04, 2, 0, &rep) == 0 && rep.size >= 12) {
                g_matrix_d04_len = rep.size > 24 ? 24 : rep.size;
                memcpy(g_matrix_d04, rep.bytes, g_matrix_d04_len);
            }
            break;
        case 4u: {
            /* Round-robin scan 29:2106 .. 29:211F for LAT G / Yaw Rate */
            uint8_t r_sw[2] = {0x21, sweep_did};
            uint8_t sw_buf[32]; uint32_t sw_len = 0;
            if (query_1(0x29, r_sw, 2, 0, &rep) == 0 && rep.size > 0) {
                sw_len = rep.size > 32 ? 32 : rep.size;
                memcpy(sw_buf, rep.bytes, sw_len);
            }
            cfw_lock();
            int32_t s_x10 = g_target_spd, r_trq = g_target_trq, acc_raw = (int32_t)g_live.g_lon_x100;
            uint16_t r_rpm = (uint16_t)g_target_rpm, r_ped = g_matrix_ped_raw;
            cfw_unlock();
            matrix_append_row(now, sweep_did, sw_buf, sw_len, s_x10, acc_raw, str_x10, brk_raw,
                              r_rpm, (int16_t)r_trq, r_ped, g_matrix_butterfly, g_matrix_egs_ped,
                              g_matrix_d02, g_matrix_d02_len, g_matrix_d04, g_matrix_d04_len);
            sweep_did++;
            if (sweep_did > 0x1F) sweep_did = 0x06;
            break;
        }
        }
        cycle++;
        cfw_sleep_ms(10);
    }
    cfw_lock();
    g_poll_running = 0;
    cfw_unlock();
}

/* ---- Copy dirty rects from 0xRRGGBBFF (DEV) -> 0xFFRRGGBB (LVGL 32-bit LE) ---- */
static void flush_dirty_to_lvgl(int full) {
    if (!g_canvas) return;
    if (!full && g_dl.count == 0) return;
    if (full) {
        int i, total = CIC_SCREEN_W * CIC_SCREEN_H;
        for (i = 0; i + 3 < total; i += 4) {
            g_lv_fb[i]     = (g_fb[i]     >> 8) | 0xFF000000u;
            g_lv_fb[i + 1] = (g_fb[i + 1] >> 8) | 0xFF000000u;
            g_lv_fb[i + 2] = (g_fb[i + 2] >> 8) | 0xFF000000u;
            g_lv_fb[i + 3] = (g_fb[i + 3] >> 8) | 0xFF000000u;
        }
        for (; i < total; ++i) g_lv_fb[i] = (g_fb[i] >> 8) | 0xFF000000u;
        lv_area_t a = {0, 0, CIC_SCREEN_W - 1, CIC_SCREEN_H - 1};
        lv_obj_invalidate_area(g_canvas, &a);
        return;
    }
    int k;
    for (k = 0; k < g_dl.count; ++k) {
        int x0 = g_dl.rects[k].x, y0 = g_dl.rects[k].y;
        int x1 = x0 + g_dl.rects[k].w - 1, y1 = y0 + g_dl.rects[k].h - 1;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= CIC_SCREEN_W) x1 = CIC_SCREEN_W - 1;
        if (y1 >= CIC_SCREEN_H) y1 = CIC_SCREEN_H - 1;
        if (x0 > x1 || y0 > y1) continue;
        int y, x;
        for (y = y0; y <= y1; ++y) {
            uint32_t *src = g_fb + y * CIC_SCREEN_W;
            uint32_t *dst = g_lv_fb + y * CIC_SCREEN_W;
            for (x = x0; x + 3 <= x1; x += 4) {
                dst[x]     = (src[x]     >> 8) | 0xFF000000u;
                dst[x + 1] = (src[x + 1] >> 8) | 0xFF000000u;
                dst[x + 2] = (src[x + 2] >> 8) | 0xFF000000u;
                dst[x + 3] = (src[x + 3] >> 8) | 0xFF000000u;
            }
            for (; x <= x1; ++x) dst[x] = (src[x] >> 8) | 0xFF000000u;
        }
        lv_area_t a = {x0, y0, x1, y1};
        lv_obj_invalidate_area(g_canvas, &a);
    }
}

/* ---- CFW App callbacks ---- */
static int app_start(void) {
    memset(&g_live, 0, sizeof(g_live));
    f1_host_gfx_init(&g_api, &g_buf);
    return 0;
}

static int app_open(void *ui, int width, int height) {
    (void)ui; (void)width; (void)height;
    lv_disp_t *disp = lv_disp_get_default();
    lv_obj_t *scr = lv_disp_get_scr_act(disp);
    if (!scr) return -1;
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
    return 0;
}

static void app_visible(int on) {
    g_visible = on ? 1 : 0;
    if (!on) matrix_flush();
    if (on) {
        g_need_bake = 1;
        cfw_lock();
        int run = g_poll_running;
        if (!run) g_poll_running = 1;
        cfw_unlock();
        if (!run) cfw_job(poll_work, NULL, NULL);
    }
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
    if (!bytes || size < 8) return;
    uint32_t now = cfw_time_ms();
    cfw_lock();
    if (id == 231u) {
        uint32_t v = get_u32be(bytes + 4);
        g_target_spd = (int32_t)v; /* km/h * 10 */
        g_live.speed_valid = true;
        g_live.speed_updated_ms = now;
        g_push_spd_ms = now;
        g_has_push_spd = 1;
    } else if (id == 234u) {
        int32_t raw = (int32_t)get_u32be(bytes + 4);
        /* Verified scale from e84_matrix_v3.csv: ~0.026 m/s^2/raw = ~0.00265 G/raw */
        int32_t glon_x100 = (raw * 265) / 1000;
        if (glon_x100 > 200) glon_x100 = 200;
        if (glon_x100 < -200) glon_x100 = -200;
        g_live.g_lon_x100 = (int16_t)glon_x100;
        g_live.g_lat_x100 = 0; /* Reserved for DSC 29:2106..211F / road-speed 29:2102[12..18] */
        uint32_t ag = (uint32_t)(glon_x100 < 0 ? -glon_x100 : glon_x100);
        g_live.g_total_x100 = (uint16_t)ag;
        if (ag > g_live.g_max_x100) g_live.g_max_x100 = (uint16_t)ag;
        g_live.g_valid = true;
        g_live.g_updated_ms = now;
    }
    cfw_unlock();
}

static void app_tick(uint32_t elapsed_ms) {
    (void)elapsed_ms;
    if (!g_visible || !g_canvas) return;
    uint32_t now = cfw_time_ms();

    telemetry_snapshot_t snap;
    cfw_lock();
    g_smooth_rpm += (g_target_rpm - g_smooth_rpm) / 2;
    g_smooth_spd += (g_target_spd - g_smooth_spd) / 2;
    g_smooth_trq += (g_target_trq - g_smooth_trq) / 2;
    if (g_target_rpm - g_smooth_rpm <= 1 && g_smooth_rpm - g_target_rpm <= 1) g_smooth_rpm = g_target_rpm;
    if (g_target_spd - g_smooth_spd <= 1 && g_smooth_spd - g_target_spd <= 1) g_smooth_spd = g_target_spd;
    if (g_target_trq - g_smooth_trq <= 1 && g_smooth_trq - g_target_trq <= 1) g_smooth_trq = g_target_trq;
    snap = g_live;
    snap.rpm = (uint16_t)(g_smooth_rpm < 0 ? 0 : g_smooth_rpm);
    snap.speed_kmh = (uint16_t)(g_smooth_spd < 0 ? 0 : (g_smooth_spd + 5) / 10);
    snap.torque_raw_nm = (int16_t)((g_smooth_trq + 5) / 10);
    snap.torque_ema_x10 = g_smooth_trq;
    cfw_unlock();

    const e84_theme_plugin_v1_t *tp = get_theme(g_theme_idx);
    int full = 0;
    if (g_need_bake) {
        g_need_bake = 0;
        full = 1;
        g_api.reset_buf_state();
        tp->bake(NULL, &g_api, g_fb, CIC_SCREEN_W, g_theme_idx, THEME_COUNT);
        g_last_slow_ms = now;
    }

    bool do_slow = full || (now - g_last_slow_ms >= 1000u);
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
    ctx.force_full = (full != 0);
    ctx.theme_slot_idx = g_theme_idx;
    ctx.theme_slot_total = THEME_COUNT;

    g_dl.count = 0;
    g_dl.drawn_px = 0;
    tp->render(NULL, &g_api, g_fb, CIC_SCREEN_W, &ctx, &g_dl);
    flush_dirty_to_lvgl(full);
}

static const CfwApp g_app = {
    CFW_APP_ABI,
    sizeof(CfwApp),
    CFW_APP_OWN_UI,
    CICFW_DATA_SPEED | CICFW_DATA_ACCELERATION,
    CICFW_UI_CONTRACT,
    app_start,
    NULL,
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
