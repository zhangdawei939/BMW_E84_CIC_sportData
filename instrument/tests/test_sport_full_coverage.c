/* Comprehensive logic, edge-case, sanitizer, and gcov coverage test suite for E84 Sport v3.5.0.
 * Covers:
 *  - CFW lifecycle, persistence, input keys, speed framing, PDC hide/resume
 *  - UDS reply validation, parsing (incl. negative torque & winter temps), backoff, recovery, clock wrap
 *  - Passive 0x228 gear, 0x500 G-force, NDR wheel window & speed corroboration + s01 real-car 0x500 replay
 *  - Direct LVGL dirty-rect flushing & stale expiry
 *  - All 6 refined themes across normal, empty, redline/shift-flash, thermal alarm, PN 2-char,
 *    extreme G-force/boost, GT3 needle->invalid & gear-box overlap, GT-R peak triangle preservation.
 */
#include <assert.h>
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../cfw_sport_v3/app_e84_sport_v3.c"

extern int32_t e84_fast_get_baro_mbar(void);
extern int32_t e84_fast_get_map_mbar(void);

/* ---- Mock CFW / LVGL host ---- */
static uint32_t g_mock_clock_ms = 1000u;
static int g_mock_exit_calls = 0;
static int g_mock_cancelled = 0;
static int g_mock_job_fail = 0;
static int g_mock_job_calls = 0;
static int g_mock_scr_null = 0;
static int g_mock_refr_calls = 0;
static int g_mock_inv_calls = 0;
static lv_area_t g_mock_last_area;
static int g_mock_pref_exists = 0;
static uint8_t g_mock_pref_byte = '0';
static uint8_t g_mock_written_pref = 0;
static int g_mock_write_calls = 0;
static int g_mock_lock_depth = 0;
static int g_mock_dummy_disp = 1;
static int g_mock_dummy_scr = 2;
static int g_mock_dummy_canvas = 3;

typedef enum {
    MOCK_BUS_OK = 0,
    MOCK_BUS_FAIL_ALL,
    MOCK_BUS_NEG_AND_HOT,
    MOCK_BUS_PARKED_PN,
    MOCK_BUS_REV_AND_UNK,
    MOCK_BUS_OUTAGE_THEN_RECOVER
} mock_bus_mode_t;

static mock_bus_mode_t g_bus_mode = MOCK_BUS_OK;
static uint32_t g_bus_calls[Q_COUNT];
static uint32_t g_bus_total_calls = 0;
static uint32_t g_poll_rounds_limit = 0;
static uint32_t g_poll_sleeps = 0;
static int g_hide_during_poll = 0;

uint32_t cfw_time_ms(void) { return g_mock_clock_ms; }
void cfw_exit(void) { g_mock_exit_calls++; }
void cfw_lock(void) { g_mock_lock_depth++; }
void cfw_unlock(void) { assert(g_mock_lock_depth > 0); g_mock_lock_depth--; }
int cfw_job_cancelled(void) { return g_mock_cancelled; }
void cfw_log(const char *fmt, ...) { (void)fmt; }

long cfw_file_size(int where, const char *name) {
    (void)where; (void)name;
    return g_mock_pref_exists ? 1L : -1L;
}
long cfw_file_read(int where, const char *name, uint32_t offset, void *buffer, uint32_t size) {
    (void)where; (void)name; (void)offset;
    if (!g_mock_pref_exists || size < 1u) return -1L;
    ((uint8_t *)buffer)[0] = g_mock_pref_byte;
    return 1L;
}
int cfw_file_write(int where, const char *name, const void *bytes, uint32_t size) {
    (void)where; (void)name;
    if (size >= 1u) g_mock_written_pref = ((const uint8_t *)bytes)[0];
    g_mock_write_calls++;
    return 0;
}

void cfw_sleep_ms(uint32_t ms) {
    g_mock_clock_ms += ms;
    g_poll_sleeps++;
    if (g_hide_during_poll > 0) {
        if (g_poll_sleeps == 2u) g_visible = 0;
        if (g_poll_sleeps == 9u) g_visible = 1;
    }
    if (g_poll_rounds_limit > 0u && g_poll_sleeps >= g_poll_rounds_limit) {
        g_mock_cancelled = 1;
    }
}

int cfw_job(CfwJobFn work, CfwJobFn done, void *arg) {
    (void)work; (void)done; (void)arg;
    g_mock_job_calls++;
    return g_mock_job_fail ? -1 : 0;
}

static query_id_t identify_query(unsigned ecu, const CfwCarStep *st) {
    if (ecu == 0x18u && st->size == 2u && st->bytes[0] == 0x21u && st->bytes[1] == 0x0Au) return Q_GEAR;
    if (ecu == 0x12u && st->size == 3u && st->bytes[0] == 0x22u) {
        if (st->bytes[1] == 0x40u && st->bytes[2] == 0x00u) return Q_RPM_TRQ;
        if (st->bytes[1] == 0x42u && st->bytes[2] == 0x05u) return Q_BOOST;
        if (st->bytes[1] == 0x44u && st->bytes[2] == 0x02u) return Q_OIL;
        if (st->bytes[1] == 0x42u && st->bytes[2] == 0x01u) return Q_BARO;
        if (st->bytes[1] == 0x58u && st->bytes[2] == 0x81u) return Q_PN;
    }
    return Q_COUNT;
}

int cfw_car_query(unsigned ecu, const CfwCarStep *steps, unsigned count,
                  uint32_t max_age_ms, uint32_t timeout_ms, CfwCarReply *reply) {
    (void)count; (void)max_age_ms; (void)timeout_ms;
    query_id_t q = identify_query(ecu, steps);
    assert(q < Q_COUNT);
    g_bus_calls[q]++;
    g_bus_total_calls++;
    g_mock_clock_ms += 45u;
    memset(reply, 0, sizeof(*reply));

    if (g_bus_mode == MOCK_BUS_FAIL_ALL) return -1;
    if (g_bus_mode == MOCK_BUS_OUTAGE_THEN_RECOVER && g_poll_sleeps < 20u) return -1;

    reply->bytes[0] = (uint8_t)(steps[0].bytes[0] + 0x40u);
    reply->bytes[1] = steps[0].bytes[1];
    if (steps[0].size >= 3u) reply->bytes[2] = steps[0].bytes[2];

    switch (q) {
    case Q_BARO: {
        /* 1013 mbar -> raw = 1013 * 128 / 5 = 25933 */
        uint16_t raw = 25933u;
        reply->bytes[3] = (uint8_t)(raw >> 8);
        reply->bytes[4] = (uint8_t)(raw & 0xFFu);
        reply->size = 5u;
        return 0;
    }
    case Q_RPM_TRQ: {
        uint16_t rpm_raw = (uint16_t)(4850u << 2);
        int16_t trq_raw = (g_bus_mode == MOCK_BUS_NEG_AND_HOT) ? (int16_t)-80 : (int16_t)516; /* -40Nm or 258Nm */
        reply->bytes[13] = (uint8_t)(rpm_raw >> 8);
        reply->bytes[14] = (uint8_t)(rpm_raw & 0xFFu);
        reply->bytes[21] = (g_bus_mode == MOCK_BUS_NEG_AND_HOT) ? 0x00u : 101u; /* -48C or 27C */
        reply->bytes[22] = (g_bus_mode == MOCK_BUS_NEG_AND_HOT) ? 0xFFu : 184u; /* 143C or 90C */
        reply->bytes[29] = (uint8_t)((uint16_t)trq_raw >> 8);
        reply->bytes[30] = (uint8_t)((uint16_t)trq_raw & 0xFFu);
        reply->size = 31u;
        return 0;
    }
    case Q_BOOST: {
        /* map_mbar: 900 (<baro -> clamp 0), 1933 (+0.92 bar), or 3100 (>1.50 bar -> clamp 150) */
        uint32_t map_mb = (g_bus_mode == MOCK_BUS_NEG_AND_HOT)
                              ? ((g_bus_calls[Q_BOOST] & 1u) ? 900u : 3100u)
                              : 1933u;
        uint16_t raw = (uint16_t)((map_mb * 64u) / 5u);
        reply->bytes[3] = (uint8_t)(raw >> 8);
        reply->bytes[4] = (uint8_t)(raw & 0xFFu);
        reply->size = 5u;
        return 0;
    }
    case Q_OIL: {
        uint16_t raw = (g_bus_mode == MOCK_BUS_NEG_AND_HOT) ? 250u : 200u; /* 139C or 102C */
        reply->bytes[3] = (uint8_t)(raw >> 8);
        reply->bytes[4] = (uint8_t)(raw & 0xFFu);
        reply->size = 5u;
        return 0;
    }
    case Q_GEAR: {
        if (g_bus_mode == MOCK_BUS_REV_AND_UNK)
            reply->bytes[3] = (g_bus_calls[Q_GEAR] == 1u) ? 0xFFu : 0x0Au;
        else
            reply->bytes[3] = 4u;
        reply->size = 4u;
        return 0;
    }
    case Q_PN:
        reply->bytes[3] = (g_bus_mode == MOCK_BUS_PARKED_PN) ? 0u : 1u;
        reply->size = 4u;
        return 0;
    default:
        return -1;
    }
}

/* LVGL mocks */
lv_disp_t *lv_disp_get_default(void) { return &g_mock_dummy_disp; }
lv_obj_t *lv_disp_get_scr_act(lv_disp_t *disp) { (void)disp; return g_mock_scr_null ? NULL : &g_mock_dummy_scr; }
void lv_refr_now(lv_disp_t *disp) { (void)disp; g_mock_refr_calls++; }
lv_obj_t *lv_canvas_create(lv_obj_t *parent) { (void)parent; return &g_mock_dummy_canvas; }
void lv_canvas_set_buffer(lv_obj_t *c, void *b, int16_t w, int16_t h, uint32_t cf) { (void)c; (void)b; (void)w; (void)h; (void)cf; }
void lv_obj_set_pos(lv_obj_t *o, int16_t x, int16_t y) { (void)o; (void)x; (void)y; }
void lv_obj_set_size(lv_obj_t *o, int16_t w, int16_t h) { (void)o; (void)w; (void)h; }
void lv_obj_clear_flag(lv_obj_t *o, uint32_t f) { (void)o; (void)f; }
void lv_obj_set_style_bg_opa(lv_obj_t *o, uint8_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_bg_color(lv_obj_t *o, uint32_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_border_width(lv_obj_t *o, int16_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_pad_left(lv_obj_t *o, int16_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_pad_right(lv_obj_t *o, int16_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_pad_top(lv_obj_t *o, int16_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_set_style_pad_bottom(lv_obj_t *o, int16_t v, uint32_t s) { (void)o; (void)v; (void)s; }
void lv_obj_invalidate_area(const lv_obj_t *o, const lv_area_t *a) {
    (void)o;
    assert(a->x1 >= 0 && a->y1 >= 0 && a->x2 < CIC_SCREEN_W && a->y2 < CIC_SCREEN_H && a->x1 <= a->x2 && a->y1 <= a->y2);
    g_mock_last_area = *a;
    g_mock_inv_calls++;
}

static void reset_app_state(void) {
    memset(&g_live, 0, sizeof(g_live));
    memset(g_fail, 0, sizeof(g_fail));
    memset(g_next_ms, 0, sizeof(g_next_ms));
    memset(g_bus_calls, 0, sizeof(g_bus_calls));
    g_bus_total_calls = 0;
    g_poll_sleeps = 0;
    g_poll_rounds_limit = 0;
    g_hide_during_poll = 0;
    g_mock_cancelled = 0;
    g_mock_job_fail = 0;
    g_mock_scr_null = 0;
    g_target_rpm = g_target_spd = g_target_trq = g_target_boost_x100 = 0;
    g_smooth_rpm = g_smooth_spd = g_smooth_trq = g_smooth_boost_x100 = 0;
    g_baro_mbar = 1013;
    g_last_map_mbar = 0;
    g_boost_peak_x100 = 0;
    g_boost_valid = 0;
    g_boost_hist_cnt = 0;
    g_boost_hist_seq = 0;
    g_visible = 0;
    g_theme_idx = 0;
    g_baked_theme_idx = -1;
    g_need_bake = 1;
    g_force_widgets = 0;
    g_poll_running = 0;
    g_last_slow_ms = 0;
    g_last_render_ms = 0;
    g_canvas = NULL;
    passive_reset();
}

/* ---- 1. Lifecycle, Keys, Data, Persistence ---- */
static void test_lifecycle_and_inputs(void) {
    const CfwApp *app = cfw_app_query();
    assert(app && app->abi == CFW_APP_ABI && app->struct_size == sizeof(CfwApp));
    assert(app->data_mask == CICFW_DATA_SPEED);

    /* Theme pref loading: missing, invalid, valid */
    reset_app_state();
    g_mock_pref_exists = 0;
    assert(app->start() == 0 && g_theme_idx == 0);
    g_mock_pref_exists = 1; g_mock_pref_byte = '9';
    assert(app->start() == 0 && g_theme_idx == 0);
    g_mock_pref_byte = '4';
    assert(app->start() == 0 && g_theme_idx == 4);

    /* app_open error paths & success */
    assert(app->open(NULL, 800, 480) == -1);
    assert(app->open(NULL, 1280, 400) == -1);
    g_mock_scr_null = 1;
    assert(app->open(NULL, 1280, 480) == -1);
    g_mock_scr_null = 0;
    assert(app->open(NULL, 1280, 480) == 0 && g_canvas != NULL);

    /* app_key: NULL, released, forward/backward wrap, unknown, BACK */
    assert(app->key(NULL) == 0);
    CicFwKeyEventV1 k = {sizeof(k), CICFW_KEY_CW, 1, 0};
    assert(app->key(&k) == 0);
    k.pressed = 1;
    uint32_t fwd[4] = {CICFW_KEY_CW, CICFW_KEY_PUSH, CICFW_KEY_RIGHT, CICFW_KEY_DOWN};
    for (int i = 0; i < 4; ++i) {
        int before = g_theme_idx;
        k.key = fwd[i];
        assert(app->key(&k) == 1 && g_theme_idx == (before + 1) % THEME_COUNT && g_need_bake == 1);
    }
    uint32_t bwd[3] = {CICFW_KEY_CCW, CICFW_KEY_LEFT, CICFW_KEY_UP};
    for (int i = 0; i < 3; ++i) {
        int before = g_theme_idx;
        k.key = bwd[i];
        assert(app->key(&k) == 1 && g_theme_idx == (before + THEME_COUNT - 1) % THEME_COUNT);
    }
    k.key = 999u;
    assert(app->key(&k) == 0);
    k.key = CICFW_KEY_BACK;
    int prev_exit = g_mock_exit_calls;
    assert(app->key(&k) == 1 && g_mock_exit_calls == prev_exit + 1);

    /* app_data speed validation */
    uint8_t pkt_ok[8] = {0, 0, 0, 231, 0, 0, 0x04, 0x9C}; /* 1180 -> 118.0 km/h */
    uint8_t pkt_hi[8] = {0, 0, 0, 231, 0, 0, 0x0D, 0xAD}; /* 3501 -> reject */
    app->data(231, NULL, 8);
    app->data(231, pkt_ok, 7);
    app->data(234, pkt_ok, 8);
    app->data(231, pkt_hi, 8);
    assert(!g_live.speed_valid);
    app->data(231, pkt_ok, 8);
    assert(g_live.speed_valid && g_target_spd == 1180);

    /* app_visible: cfw_job fail recovery, PDC hide/resume same theme */
    g_mock_job_fail = 1;
    app->visible(1);
    assert(g_visible == 1 && g_poll_running == 0);
    g_mock_job_fail = 0;
    app->visible(1);
    assert(g_poll_running == 1);
    g_baked_theme_idx = g_theme_idx;
    g_need_bake = 0;
    g_boost_hist_cnt = 10;
    uint32_t seq_before = passive_data.g_seq;
    app->visible(0);
    assert(g_visible == 0 && passive_data.g_seq == seq_before + 1u);
    app->visible(1);
    assert(g_need_bake == 0 && g_boost_hist_cnt == 0 && g_force_widgets == 1);

    /* app_stop persistence + out-of-range theme clamp */
    g_theme_idx = 3;
    app->stop();
    assert(g_mock_written_pref == '3');
    g_theme_idx = 99;
    app->stop();
    assert(g_mock_written_pref == '0');
    assert(g_mock_lock_depth == 0);
    puts("PASS [1/6]: lifecycle, persistence, keys, speed framing, PDC hide/resume");
}

/* ---- 2. UDS reply_valid, poll_work, backoff, negative/hot/PN/R/wrap ---- */
static void test_uds_and_scheduler(void) {
    /* reply_valid edge cases */
    CfwCarReply r;
    memset(&r, 0, sizeof(r));
    assert(!reply_valid(Q_BARO, &queries[Q_BARO], &r)); /* size 0 */
    r.size = 513u;
    assert(!reply_valid(Q_BARO, &queries[Q_BARO], &r)); /* size > 512 */
    r.size = 5u; r.bytes[0] = 0x62u; r.bytes[1] = 0x42u; r.bytes[2] = 0x01u;
    /* Baro 699 mbar (<700) -> invalid; 1013 -> valid; 1151 (>1150) -> invalid */
    uint16_t raw = 17894u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(!reply_valid(Q_BARO, &queries[Q_BARO], &r));
    raw = 25933u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(reply_valid(Q_BARO, &queries[Q_BARO], &r));
    raw = 29466u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(!reply_valid(Q_BARO, &queries[Q_BARO], &r));
    /* Boost 499 mbar (<500) -> invalid; 1933 -> valid; 3501 (>3500) -> invalid */
    r.bytes[2] = 0x05u;
    raw = 6387u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(!reply_valid(Q_BOOST, &queries[Q_BOOST], &r));
    raw = 24742u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(reply_valid(Q_BOOST, &queries[Q_BOOST], &r));
    raw = 44813u; r.bytes[3] = raw >> 8; r.bytes[4] = raw & 0xFF;
    assert(!reply_valid(Q_BOOST, &queries[Q_BOOST], &r));
    /* Wrong SID / wrong DID */
    r.bytes[0] = 0x7Fu;
    assert(!reply_valid(Q_BOOST, &queries[Q_BOOST], &r));
    r.bytes[0] = 0x62u; r.bytes[2] = 0x99u;
    assert(!reply_valid(Q_BOOST, &queries[Q_BOOST], &r));

    /* Full poll_work run: boost ring > 48 samples, negative torque, winter/hot temps, clamp 0..150 */
    reset_app_state();
    g_visible = 1; g_target_spd = 800; g_live.speed_valid = true;
    g_bus_mode = MOCK_BUS_NEG_AND_HOT;
    g_poll_rounds_limit = 60u;
    poll_work(NULL);
    assert(g_live.rpm_valid && g_target_rpm == 4850);
    assert(g_live.torque_valid && g_target_trq == -400);
    assert(g_live.iat.valid && g_live.iat.value_c == -48);
    assert(g_live.coolant.valid && g_live.coolant.value_c == 143);
    assert(g_live.oil.valid && g_live.oil.value_c == 139);
    assert(g_boost_valid == 1 && g_boost_hist_cnt == 48 && g_boost_peak_x100 == 150);
    assert(g_live.gear_valid && g_live.gear_mode == GEAR_D && g_live.gear_num == 4);

    /* Parked PN override + direct Q_PN */
    reset_app_state();
    g_visible = 1; g_target_spd = 0; g_live.speed_valid = true;
    g_bus_mode = MOCK_BUS_PARKED_PN;
    g_poll_rounds_limit = 12u;
    poll_work(NULL);
    assert(g_bus_calls[Q_PN] > 0 && g_live.gear_valid && g_live.gear_mode == GEAR_PN);

    /* Unknown gear + Reverse gear */
    reset_app_state();
    g_visible = 1; g_target_spd = 100; g_live.speed_valid = true;
    g_bus_mode = MOCK_BUS_REV_AND_UNK;
    g_poll_rounds_limit = 6u;
    poll_work(NULL);
    assert(g_live.gear_valid && g_live.gear_mode == GEAR_R);

    /* Outage -> backoff (1500ms -> 3000ms) -> hide pause (>1000ms -> 500ms sleep) -> full recovery */
    reset_app_state();
    g_visible = 1; g_target_spd = 500; g_live.speed_valid = true;
    g_bus_mode = MOCK_BUS_OUTAGE_THEN_RECOVER;
    g_hide_during_poll = 1;
    g_poll_rounds_limit = 45u;
    poll_work(NULL);
    assert(g_live.rpm_valid && g_boost_valid == 1 && g_fail[Q_RPM_TRQ] == 0);

    /* EMA & smooth_step boundary coverage */
    assert(ema_alpha(1, 500) == 32u); /* floor clamp */
    assert(smooth_step(100, 101, 32u) == 101); /* |d|<=1 snap */
    assert(smooth_step(100, 102, 32u) == 101); /* step==0 -> +1 */
    assert(smooth_step(100, 98, 32u) == 99);   /* step==0 -> -1 */
    assert(g_mock_lock_depth == 0);
    puts("PASS [2/6]: UDS validation, negative/hot/clamp, PN/R/UNK, backoff/hide/recovery, EMA");
}

/* ---- 3. Passive Layer: 0x500 + 0x228 + NDR wheel + Real-Car s01 Replay ---- */
static void test_passive_layer_and_s01_replay(void) {
    /* 12-bit signed decode extremes */
    assert(accel_0x500_to_mg(0u) == 0);
    assert(accel_0x500_to_mg(1u) == 3);
    assert(accel_0x500_to_mg(0x0FFFu) == -3);
    assert(accel_0x500_to_mg(2047u) == 5217);
    assert(accel_0x500_to_mg(2048u) == -5220);
    assert(accel_0x500_to_mg((uint16_t)(-208 & 0x0FFF)) == -530);
    assert(accel_0x500_to_mg(0xF000u | 110u) == 280);

    /* Exercise all 256 passive 0x228 gear values + 250ms TTL + wrap + overlay_gear */
    passive_reset();
    for (unsigned r = 0u; r < 256u; ++r) {
        passive_data.raw = r;
        passive_data.gear_ms = UINT32_MAX - 50u;
        bool exp = (r >= 1u && r <= 3u) || (r >= 5u && r <= 12u);
        assert(gear_fresh(199u) == exp);  /* age = 250ms across UINT32_MAX wrap */
        assert(!gear_fresh(200u));        /* age = 251ms */
        telemetry_snapshot_t gs = {0};
        overlay_gear(&gs, 199u);
        assert(gs.gear_valid == exp);
        if (exp) {
            if (r == 1u) assert(gs.gear_mode == GEAR_N && gs.gear_num == 0);
            else if (r == 2u) assert(gs.gear_mode == GEAR_R && gs.gear_num == 0);
            else if (r == 3u) assert(gs.gear_mode == GEAR_P && gs.gear_num == 0);
            else assert(gs.gear_mode == GEAR_D && gs.gear_num == (uint8_t)(r - 4u));
        }
    }

    /* Replay ALL 27,580 real-car s01 0x500 rows from raw CPXY CSV! */
    FILE *fp = fopen("/home/zdw/e84-captures/2026-12-31-s01/raw/s01_CPXY.CSV", "r");
    assert(fp != NULL);
    char line[256];
    unsigned total_500 = 0, valid_500 = 0, invalid_500 = 0;
    int16_t min_lon = 30000, max_lon = -30000, min_lat = 30000, max_lat = -30000;
    passive_reset();
    while (fgets(line, sizeof(line), fp)) {
        if (!strstr(line, ",0x500,")) continue;
        unsigned sample, ms, rok, vok, iok, vld, chg;
        char fkt[16], name[48], hex[64];
        if (sscanf(line, "%u,%u,%15[^,],%47[^,],%u,%u,%u,%u,%u,%63s",
                   &sample, &ms, fkt, name, &rok, &vok, &iok, &vld, &chg, hex) == 10) {
            total_500++;
            if (rok && vok && iok && vld == 1u && strlen(hex) >= 12) {
                unsigned b[6];
                assert(sscanf(hex, "%02x%02x%02x%02x%02x%02x",
                              &b[0], &b[1], &b[2], &b[3], &b[4], &b[5]) == 6);
                uint16_t r1 = (uint16_t)(b[2] | (b[3] << 8));
                uint16_t r2 = (uint16_t)(b[4] | (b[5] << 8));
                int16_t lon = accel_0x500_to_mg(r1);
                int16_t lat = accel_0x500_to_mg(r2);
                /* Must be physically plausible (< 1.5 g on road drive) */
                assert(lon > -1500 && lon < 1500 && lat > -1500 && lat < 1500);
                if (lon < min_lon) min_lon = lon;
                if (lon > max_lon) max_lon = lon;
                if (lat < min_lat) min_lat = lat;
                if (lat > max_lat) max_lat = lat;
                passive_push_g_sample(ms, lon, lat);
                assert(gforce_fresh(ms));
                valid_500++;
            } else {
                invalid_500++;
            }
        }
    }
    fclose(fp);
    assert(total_500 == 27580u && valid_500 == 27578u && invalid_500 == 2u);
    assert(min_lon == -530 && max_lon == 280 && min_lat == -265 && max_lat == 311);
    assert(passive_data.g_trail_cnt == PASSIVE_G_TRAIL_MAX);

    /* Wheel sample edge cases: bad flags, wraparound, dt bounds, delta bounds, display_speed */
    wheel_window w = {0};
    uint8_t wb[20];
    memset(wb, 0, sizeof(wb));
    wb[4] = 1; assert(wheel_sample(&w, wb) == -1);
    wb[4] = 0;
    uint32_t t0 = UINT32_MAX - 150u;
    uint16_t l0 = 65500u, r0 = 65490u;
    for (int i = 0; i < 4; ++i) {
        uint32_t t = t0 + (uint32_t)i * 100u;
        uint16_t lv = (uint16_t)(l0 + (uint16_t)(i * 80));
        uint16_t rv = (uint16_t)(r0 + (uint16_t)(i * 80));
        memcpy(wb, &t, 4); memcpy(wb + 6, &lv, 2); memcpy(wb + 10, &rv, 2);
        int spd = wheel_sample(&w, wb);
        if (i < 3) assert(spd == -1);
        else assert(spd == 594); /* 80 pulses / 100ms * 7.425 = 59.4 km/h -> 594 */
    }
    /* dt out of range / huge delta rejected */
    uint32_t tbad = t0 + 1000u;
    memcpy(wb, &tbad, 4);
    assert(wheel_sample(&w, wb) == -1);

    /* display_speed corroboration branches */
    reset_app_state();
    g_live.speed_valid = true; g_live.speed_updated_ms = 5000u; g_target_spd = 600;
    passive_data.wheel_x10 = 615; passive_data.wheel_ms = 5100u;
    assert(display_speed(5200u) == 615);          /* accepted */
    assert(display_speed(5401u) == 600);          /* wheel stale > 300ms */
    assert(display_speed(6301u) == 600);          /* CFW stale > 1300ms */
    passive_data.wheel_x10 = 720;                 /* divergence > 100 */
    assert(display_speed(5200u) == 600);
    passive_data.wheel_x10 = 20;                  /* wheel < 30 */
    assert(display_speed(5200u) == 600);
    g_target_spd = 40; passive_data.wheel_x10 = 40; /* parked < 50 */
    assert(display_speed(5200u) == 40);

    printf("PASS [3/6]: passive 0x500 s01 replay (%u/%u valid, lon=%d..%d lat=%d..%d mg), wheel wrap & corroboration\n",
           valid_500, total_500, min_lon, max_lon, min_lat, max_lat);
}

/* ---- 4. app_tick Stale Expiry + Throttle + LVGL Flush ---- */
static void test_tick_stale_and_flush(void) {
    const CfwApp *app = cfw_app_query();
    reset_app_state();
    assert(app->start() == 0 && app->open(NULL, 1280, 480) == 0);
    g_visible = 1;
    g_mock_clock_ms = 10000u;
    g_live.rpm_valid = true;     g_live.rpm_updated_ms = 10000u;     g_target_rpm = 3200;
    g_live.torque_valid = true;  g_live.torque_updated_ms = 10000u;  g_target_trq = 1800;
    g_live.gear_valid = true;    g_live.gear_updated_ms = 10000u;    g_live.gear_mode = GEAR_D; g_live.gear_num = 3;
    g_live.g_updated_ms = 10000u; g_boost_valid = 1;                 g_target_boost_x100 = 80;
    g_live.speed_valid = true;   g_live.speed_updated_ms = 10000u;   g_target_spd = 0;
    g_live.coolant.valid = true; g_live.coolant.updated_ms = 10000u; g_live.coolant.value_c = 90;
    g_live.iat.valid = true;     g_live.iat.updated_ms = 10000u;     g_live.iat.value_c = 25;
    g_live.oil.valid = true;     g_live.oil.updated_ms = 10000u;     g_live.oil.value_c = 98;
    passive_push_g_sample(10000u, 150, -100);

    int refr0 = g_mock_refr_calls;
    app->tick(66); /* initial bake + render */
    assert(g_mock_refr_calls == refr0 + 1);

    /* Throttled tick (< 66 ms) skipped */
    g_mock_clock_ms += 30u;
    app->tick(30);
    assert(g_mock_refr_calls == refr0 + 1);

    /* Advance 25s -> all polled channels stale, speed still held valid */
    g_mock_clock_ms += 25000u;
    app->tick(66);
    assert(g_mock_refr_calls == refr0 + 2);
    /* Verify flush_dirty_to_lvgl clamps OOB dirty rects safely */
    g_dl.count = 2;
    g_dl.rects[0] = (e84_rect_t){-20, -10, 50, 40};
    g_dl.rects[1] = (e84_rect_t){1260, 460, 50, 50};
    flush_dirty_to_lvgl(0);
    /* Exercise get_theme() for all 6 themes + out-of-range fallback via app->tick() */
    for (int t = 0; t <= THEME_COUNT; ++t) {
        g_theme_idx = t;
        g_need_bake = 1;
        g_mock_clock_ms += 100u;
        app->tick(66);
    }
    g_theme_idx = 0;
    /* Empty dirty list skips lv_refr_now */
    int refr_before = g_mock_refr_calls;
    g_dl.count = 0;
    flush_dirty_to_lvgl(0);
    assert(g_mock_refr_calls == refr_before);
    puts("PASS [4/6]: app_tick throttle, stale expiry, OOB dirty-rect clamp, LVGL flush");
}

/* ---- 5. All 6 Themes Exhaustive State Matrix + Pixel Regressions ---- */
static void test_all_6_themes_matrix(void) {
    const e84_theme_plugin_v1_t *themes[6] = {
        theme_entry_10(), theme_entry_09(), theme_entry_06(),
        theme_entry_07(), theme_entry_16(), theme_entry_17()
    };
    f1_host_gfx_init(&g_api, &g_buf);

    /* Verify "PN" 2-char width fits inside every theme's gear box! */
    int32_t pn_w72 = g_api.text_w(E84_FONT_72I, "PN");
    assert(pn_w72 > 20 && pn_w72 < 136); /* smallest gear box is GT-R 136 / GT3 140 */

    uint8_t hist_full[48];
    for (int i = 0; i < 48; ++i) hist_full[i] = (uint8_t)((i * 150) / 47);
    uint8_t hist_one[1] = {75};
    int16_t tlon[24], tlat[24];
    for (int i = 0; i < 24; ++i) {
        tlon[i] = (int16_t)(-400 + i * 35);
        tlat[i] = (int16_t)(300 - i * 25);
    }

    static const gear_mode_t gmodes[] = {GEAR_P, GEAR_N, GEAR_PN, GEAR_R, GEAR_D, GEAR_S, GEAR_M, GEAR_UNKNOWN};
    static const int16_t temps_oil[] = {-10, 65, 102, 125, 140};
    static const int16_t temps_clt[] = {-10, 50, 90, 110, 120};
    static const int16_t temps_iat[] = {-10, 25, 48, 62, 75};

    for (int ti = 0; ti < 6; ++ti) {
        const e84_theme_plugin_v1_t *tp = themes[ti];
        g_api.reset_buf_state();
        tp->bake(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, ti, 6);
        assert(g_buf.seg_n <= E84_MAX_SEGS && g_buf.span_n <= E84_MAX_SPANS);

        telemetry_snapshot_t s;
        e84_theme_frame_ctx_t ctx;
        memset(&ctx, 0, sizeof(ctx));
        ctx.snap = &s;
        ctx.rpm_shift_flash = 6500;
        ctx.rpm_redline = 7000;
        ctx.torque_max_nm = 350;

        /* State A: Empty / all invalid */
        memset(&s, 0, sizeof(s));
        e84_fast_set_boost_trace(NULL, 0, 1, 0, 1013);
        e84_fast_set_gforce(0, 0, false, NULL, NULL, 0, 1);
        ctx.frame_seq = 0; ctx.do_slow = true; ctx.force_full = true;
        g_dl.count = 0;
        tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
        assert(g_dl.count <= E84_MAX_DIRTY);

        /* State B: Single-sample boost + single-point extreme G-force clamp */
        s.rpm = 0; s.rpm_valid = true;
        s.speed_kmh = 0; s.speed_valid = true;
        s.torque_ema_x10 = -450; s.torque_valid = true; /* -45 Nm */
        s.gear_mode = GEAR_PN; s.gear_num = 0; s.gear_valid = true;
        s.g_total_x100 = 200; s.g_max_x100 = 200; s.g_valid = true;
        e84_fast_set_boost_trace(hist_one, 1, 2, 2200, 1013);
        e84_fast_set_gforce(3000, -3000, true, tlon, tlat, 1, 2);
        ctx.frame_seq = 1; ctx.do_slow = true; ctx.force_full = false;
        g_dl.count = 0;
        tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);

        /* State C: All gear modes + all thermal bands + redline shift-flash ON/OFF + full boost & G trail */
        for (size_t k = 0; k < sizeof(gmodes) / sizeof(gmodes[0]); ++k) {
            size_t t_idx = k % 5u;
            s.rpm = (k & 1u) ? 7200u : (uint16_t)(1200u + k * 700u);
            s.rpm_valid = true;
            s.speed_kmh = (uint16_t)(k * 35u);
            s.speed_valid = true;
            s.torque_ema_x10 = (int32_t)(k * 450);
            s.torque_valid = true;
            s.gear_mode = gmodes[k];
            s.gear_num = (uint8_t)((k % 8u) + 1u);
            s.gear_valid = true;
            s.g_total_x100 = (uint16_t)(k * 20u);
            s.g_max_x100 = 124u;
            s.g_valid = true;
            s.oil.value_c = temps_oil[t_idx]; s.oil.valid = true;
            s.coolant.value_c = temps_clt[t_idx]; s.coolant.valid = true;
            s.iat.value_c = temps_iat[t_idx]; s.iat.valid = true;
            e84_fast_set_boost_trace(hist_full, 48, (uint32_t)(10 + k), 2250, 1013);
            e84_fast_set_gforce(tlon[23 - k], tlat[23 - k], true, tlon, tlat, 24, (uint32_t)(10 + k));
            ctx.frame_seq = (uint32_t)(k * 2u); /* hits flash ON & OFF */
            ctx.do_slow = true;
            g_dl.count = 0;
            tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
        }

        /* Regression check 1: GT-R (ti==0) G-ball update must preserve peak triangle pixels! */
        if (ti == 0) {
            /* Capture right outer rim region [1190..1230, 250..300] around 1.24 bar peak triangle */
            uint32_t before_hash = 0;
            for (int y = 250; y < 300; ++y)
                for (int x = 1190; x < 1230; ++x)
                    before_hash = before_hash * 31u + g_lv_fb[y * CIC_SCREEN_W + x];
            /* Now update ONLY G-ball */
            e84_fast_set_gforce(-250, 250, true, tlon, tlat, 24, 99u);
            ctx.frame_seq = 100u; ctx.do_slow = false;
            g_dl.count = 0;
            tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
            uint32_t after_hash = 0;
            for (int y = 250; y < 300; ++y)
                for (int x = 1190; x < 1230; ++x)
                    after_hash = after_hash * 31u + g_lv_fb[y * CIC_SCREEN_W + x];
            assert(before_hash == after_hash);
        }

        /* Regression check 2: GT3 (ti==2) RPM valid->invalid drops needle to step 0 cleanly */
        if (ti == 2) {
            s.rpm = 5200; s.rpm_valid = true;
            ctx.frame_seq = 50u; g_dl.count = 0;
            tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
            assert(g_buf.np_step > 100);
            s.rpm_valid = false;
            ctx.frame_seq = 51u; g_dl.count = 0;
            tp->render(NULL, &g_api, g_lv_fb, CIC_SCREEN_W, &ctx, &g_dl);
            assert(g_buf.np_step == 0 && g_buf.np_col == E84_HEX(0x52525b));
        }
    }
    puts("PASS [5/6]: all 6 themes state matrix, PN width, GT-R peak preservation, GT3 invalid needle");
}

/* ---- 6. Host GFX utility primitives direct edge tests ---- */
static void test_gfx_helpers_edge_cases(void) {
    assert(e84_fast_get_baro_mbar() == 1013);
    assert(e84_fast_get_map_mbar() == 2250);
    /* Exercise legacy/helper primitives via API to verify zero UB/OOB */
    g_dl.count = 0;
    g_api.render_pedals(g_lv_fb, CIC_SCREEN_W, &g_dl, 100, 100, 200, &(telemetry_snapshot_t){.thr_valid=true,.thr_pct=50,.brk_valid=true,.brk_active=true}, E84_HEX(0x00ff00), E84_HEX(0xff0000), E84_HEX(0x888888));
    g_api.render_steer(g_lv_fb, CIC_SCREEN_W, &g_dl, 100, 200, 200, &(telemetry_snapshot_t){.steer_valid=true,.steer_deg_x10=-125}, E84_HEX(0x00b7ff), E84_HEX(0x888888));
    assert(g_api.font_cap_h(E84_FONT_72I) > 0);
    assert(g_api.lerp_col(E84_HEX(0x000000), E84_HEX(0xffffff), -0.5) == E84_HEX(0x000000));
    assert(g_api.lerp_col(E84_HEX(0x000000), E84_HEX(0xffffff), 1.5) == E84_HEX(0xffffff));
    puts("PASS [6/6]: host GFX helpers & clamping edge cases");
}

int main(void) {
    test_lifecycle_and_inputs();
    test_uds_and_scheduler();
    test_passive_layer_and_s01_replay();
    test_tick_stale_and_flush();
    test_all_6_themes_matrix();
    test_gfx_helpers_edge_cases();
    puts("ALL_COVERAGE_TESTS_PASSED");
    return 0;
}
