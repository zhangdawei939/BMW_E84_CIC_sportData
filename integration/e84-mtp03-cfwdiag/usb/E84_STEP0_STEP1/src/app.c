/* E84 F1 MVP (Step 1): Minimal isolated CFW app (type=app) for BMW E84 X1 N20 (MEVD17.2.4).
 *
 * Goal: Prove end-to-end real-car execution on CIC HIGH (QNX 6.3.2 / SH-4) with zero risk to HmiMain:
 *   1. Loads inside CFW's isolated cicfw-app process under Multimedia -> E84 F1 MVP.
 *   2. Renders native Carmine UI cards + RPM gauge via cicfw_ui_* (auto 1280x480 + iDrive + PDC yield).
 *   3. Polls DME 0x12 in a background job using strictly read-only UDS ReadDataByIdentifier (0x22):
 *        - 22 40 00 (MEVD1724.profile job 0): RPM, IAT, Coolant, Torque
 *        - 22 58 22 (fallback 22 44 08): Engine Oil Temperature
 *   4. Logs exact reply lengths, NRC codes, and first bytes via cfw_log() for real-car diagnostics.
 */
#include <cicfw/app.h>
#include <stdio.h>
#include <string.h>

#define DME_ECU_ADDR    0x12u
#define POLL_INTERVAL   1000u
#define CAR_MAX_AGE_MS  200u
#define CAR_TIMEOUT_MS  1000u

typedef struct {
    int rc_main;
    uint32_t nrc_main;
    uint32_t size_main;
    uint8_t head_main[8];

    int main_valid;
    unsigned rpm;
    int coolant_c;
    int iat_c;
    int torque_nm;

    int rc_oil;
    uint32_t nrc_oil;
    uint16_t oil_did;
    int oil_valid;
    int oil_c;
} PollSnapshot;

static CicFwUi *g_ui;
static lv_obj_t *g_card_rpm;
static lv_obj_t *g_card_coolant;
static lv_obj_t *g_card_iat;
static lv_obj_t *g_card_torque;
static lv_obj_t *g_card_oil;
static lv_obj_t *g_gauge_rpm;

static PollSnapshot g_snap;
static int g_visible = 0;
static int g_auto_poll = 1;
static int g_show_hex = 0;
static int g_waiting = 0;
static uint32_t g_elapsed_acc = 0;
static uint32_t g_poll_count = 0;
static uint32_t g_ok_count = 0;
static int g_last_logged_rc = -999;

static void refresh_menu(void)
{
    const char *items[3];
    if (!g_ui) return;
    items[0] = g_auto_poll ? "Auto 1Hz: ON" : "Auto 1Hz: OFF";
    items[1] = "Read Once";
    items[2] = g_show_hex ? "Status: Raw Hex" : "Status: Summary";
    cicfw_ui_menu(g_ui, items, 3);
}

static void update_status_line(void)
{
    char line[128];
    if (!g_ui) return;

    if (g_poll_count == 0) {
        cicfw_ui_status(g_ui, "E84 F1 MVP ready (DME 0x12 / 22 40 00)");
        return;
    }

    if (g_show_hex) {
        snprintf(line, sizeof(line),
                 "rc=%d nrc=%02X sz=%u [%02X %02X %02X %02X %02X %02X] oil=%04X/%d",
                 g_snap.rc_main, (unsigned)(g_snap.nrc_main & 0xFFu),
                 (unsigned)g_snap.size_main,
                 g_snap.head_main[0], g_snap.head_main[1], g_snap.head_main[2],
                 g_snap.head_main[3], g_snap.head_main[4], g_snap.head_main[5],
                 (unsigned)g_snap.oil_did, g_snap.rc_oil);
    } else if (g_snap.main_valid) {
        snprintf(line, sizeof(line),
                 "OK %u/%u | DME 0x12 224000 (%uB) | Oil DID %04X %s",
                 (unsigned)g_ok_count, (unsigned)g_poll_count,
                 (unsigned)g_snap.size_main,
                 (unsigned)g_snap.oil_did,
                 g_snap.oil_valid ? "OK" : "N/A");
    } else {
        snprintf(line, sizeof(line),
                 "ERR rc=%d nrc=0x%02X sz=%u (polls=%u, check IGN ON)",
                 g_snap.rc_main, (unsigned)(g_snap.nrc_main & 0xFFu),
                 (unsigned)g_snap.size_main, (unsigned)g_poll_count);
    }
    cicfw_ui_status(g_ui, line);
}

/* Background job thread: blocking cfw_car_query() only; never touch LVGL here. */
static void job_poll_dme(void *unused)
{
    static const uint8_t req_4000[] = {0x22, 0x40, 0x00};
    static const uint8_t req_5822[] = {0x22, 0x58, 0x22};
    static const uint8_t req_4408[] = {0x22, 0x44, 0x08};
    static const CfwCarStep step_4000 = {req_4000, sizeof(req_4000)};
    static const CfwCarStep step_5822 = {req_5822, sizeof(req_5822)};
    static const CfwCarStep step_4408 = {req_4408, sizeof(req_4408)};

    CfwCarReply r;
    PollSnapshot s;
    unsigned i;

    (void)unused;
    memset(&s, 0, sizeof(s));
    s.rc_main = -1;
    s.rc_oil = -1;

    if (cfw_job_cancelled()) {
        g_snap = s;
        return;
    }

    /* 1) Primary MEVD17.2.4 snapshot: 22 40 00 -> 62 40 00 ... (min 31 bytes) */
    memset(&r, 0, sizeof(r));
    s.rc_main = cfw_car_query(DME_ECU_ADDR, &step_4000, 1, CAR_MAX_AGE_MS, CAR_TIMEOUT_MS, &r);
    s.nrc_main = r.nrc;
    s.size_main = r.size;
    for (i = 0; i < 8 && i < r.size; i++) {
        s.head_main[i] = r.bytes[i];
    }

    if (s.rc_main == 0 && r.size >= 31 &&
        r.bytes[0] == 0x62 && r.bytes[1] == 0x40 && r.bytes[2] == 0x00) {
        uint16_t raw_rpm = (uint16_t)(((uint16_t)r.bytes[13] << 8) | r.bytes[14]);
        int16_t raw_trq  = (int16_t)(((uint16_t)r.bytes[29] << 8) | r.bytes[30]);
        s.rpm       = (unsigned)(raw_rpm >> 2);
        s.iat_c     = ((int)((unsigned)r.bytes[21] * 3u) >> 2) - 48;
        s.coolant_c = ((int)((unsigned)r.bytes[22] * 3u) >> 2) - 48;
        s.torque_nm = (int)(raw_trq >> 1);
        s.main_valid = 1;
    }

    if (cfw_job_cancelled()) {
        g_snap = s;
        return;
    }

    /* 2) Oil temperature: try 22 58 22 (u8 - 60), fallback to 22 44 08 (s16be / 10) */
    memset(&r, 0, sizeof(r));
    s.oil_did = 0x5822u;
    s.rc_oil = cfw_car_query(DME_ECU_ADDR, &step_5822, 1, CAR_MAX_AGE_MS, CAR_TIMEOUT_MS, &r);
    s.nrc_oil = r.nrc;
    if (s.rc_oil == 0 && r.size >= 4 &&
        r.bytes[0] == 0x62 && r.bytes[1] == 0x58 && r.bytes[2] == 0x22) {
        s.oil_c = (int)r.bytes[3] - 60;
        s.oil_valid = 1;
    } else if (!cfw_job_cancelled()) {
        memset(&r, 0, sizeof(r));
        s.oil_did = 0x4408u;
        s.rc_oil = cfw_car_query(DME_ECU_ADDR, &step_4408, 1, CAR_MAX_AGE_MS, CAR_TIMEOUT_MS, &r);
        s.nrc_oil = r.nrc;
        if (s.rc_oil == 0 && r.size >= 5 &&
            r.bytes[0] == 0x62 && r.bytes[1] == 0x44 && r.bytes[2] == 0x08) {
            int16_t raw_oil = (int16_t)(((uint16_t)r.bytes[3] << 8) | r.bytes[4]);
            s.oil_c = (int)(raw_oil / 10);
            s.oil_valid = 1;
        }
    }

    g_snap = s;
}

/* App thread callback: update cards, gauge, status, and concise diagnostic log. */
static void done_poll_dme(void *unused)
{
    char buf[24];
    (void)unused;
    g_waiting = 0;
    g_poll_count++;
    if (g_snap.main_valid) {
        g_ok_count++;
    }

    if (g_poll_count <= 5 || g_snap.rc_main != g_last_logged_rc) {
        g_last_logged_rc = g_snap.rc_main;
        cfw_log("e84f1 poll#%u: 224000 rc=%d nrc=0x%02X sz=%u valid=%d rpm=%u clt=%d iat=%d trq=%d | oil(%04X) rc=%d valid=%d val=%d",
                (unsigned)g_poll_count, g_snap.rc_main, (unsigned)g_snap.nrc_main,
                (unsigned)g_snap.size_main, g_snap.main_valid,
                g_snap.rpm, g_snap.coolant_c, g_snap.iat_c, g_snap.torque_nm,
                (unsigned)g_snap.oil_did, g_snap.rc_oil, g_snap.oil_valid, g_snap.oil_c);
    }

    if (!g_ui) return;

    if (g_snap.main_valid) {
        snprintf(buf, sizeof(buf), "%u", g_snap.rpm);
        cicfw_ui_card_set(g_card_rpm, buf, "rpm", 1);
        cicfw_ui_gauge_set(g_gauge_rpm, (int)g_snap.rpm, 1);

        snprintf(buf, sizeof(buf), "%d", g_snap.coolant_c);
        cicfw_ui_card_set(g_card_coolant, buf, "C", 1);

        snprintf(buf, sizeof(buf), "%d", g_snap.iat_c);
        cicfw_ui_card_set(g_card_iat, buf, "C", 1);

        snprintf(buf, sizeof(buf), "%d", g_snap.torque_nm);
        cicfw_ui_card_set(g_card_torque, buf, "Nm", 1);
    } else {
        cicfw_ui_card_set(g_card_rpm, "--", "rpm", 0);
        cicfw_ui_gauge_set(g_gauge_rpm, 0, 0);
        cicfw_ui_card_set(g_card_coolant, "--", "C", 0);
        cicfw_ui_card_set(g_card_iat, "--", "C", 0);
        cicfw_ui_card_set(g_card_torque, "--", "Nm", 0);
    }

    if (g_snap.oil_valid) {
        snprintf(buf, sizeof(buf), "%d", g_snap.oil_c);
        cicfw_ui_card_set(g_card_oil, buf, "C", 1);
    } else {
        cicfw_ui_card_set(g_card_oil, "--", "C", 0);
    }

    update_status_line();
}

static void trigger_poll(void)
{
    if (g_waiting) return;
    if (cfw_job(job_poll_dme, done_poll_dme, 0) == 0) {
        g_waiting = 1;
    }
}

static int open_screen(CicFwUi *ui, int width, int height)
{
    g_ui = ui;
    cfw_log("e84f1 open_screen %dx%d", width, height);

    refresh_menu();
    g_gauge_rpm    = cicfw_ui_gauge(ui, "Engine RPM", 0, 7000);
    g_card_rpm     = cicfw_ui_card(ui, "RPM", "--", "rpm", 0);
    g_card_coolant = cicfw_ui_card(ui, "Coolant", "--", "C", 0);
    g_card_iat     = cicfw_ui_card(ui, "Intake", "--", "C", 0);
    g_card_torque  = cicfw_ui_card(ui, "Torque", "--", "Nm", 0);
    g_card_oil     = cicfw_ui_card(ui, "Oil Temp", "--", "C", 0);

    if (!g_gauge_rpm || !g_card_rpm || !g_card_coolant ||
        !g_card_iat || !g_card_torque || !g_card_oil) {
        return -1;
    }

    update_status_line();
    return 0;
}

static void on_visible(int on)
{
    g_visible = on ? 1 : 0;
    g_elapsed_acc = 0;
    cfw_log("e84f1 visible=%d", g_visible);
    if (g_visible && g_auto_poll) {
        trigger_poll();
    }
}

static void on_action(int what)
{
    unsigned sel;
    if (what != CICFW_UI_ACTIVATE || !g_ui) return;
    sel = cicfw_ui_selected(g_ui);
    if (sel == 0) {
        g_auto_poll = !g_auto_poll;
        g_elapsed_acc = 0;
        refresh_menu();
        if (g_auto_poll) trigger_poll();
    } else if (sel == 1) {
        trigger_poll();
    } else if (sel == 2) {
        g_show_hex = !g_show_hex;
        refresh_menu();
        update_status_line();
    }
}

static void on_tick(uint32_t elapsed_ms)
{
    if (!g_visible || !g_auto_poll) return;
    g_elapsed_acc += elapsed_ms;
    if (g_elapsed_acc >= POLL_INTERVAL) {
        g_elapsed_acc = 0;
        trigger_poll();
    }
}

static void on_stop(void)
{
    cfw_log("e84f1 stop (ok=%u/%u)", (unsigned)g_ok_count, (unsigned)g_poll_count);
    g_visible = 0;
    g_ui = NULL;
}

static const CfwApp g_app = {
    .abi         = CFW_APP_ABI,
    .struct_size = sizeof(CfwApp),
    .contract    = CICFW_UI_CONTRACT,
    .stop        = on_stop,
    .open        = open_screen,
    .visible     = on_visible,
    .action      = on_action,
    .tick        = on_tick,
};

const CfwApp *cfw_app_query(void)
{
    return &g_app;
}
