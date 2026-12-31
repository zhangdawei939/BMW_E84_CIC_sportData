/* Build from instrument/: cc -std=c99 -O1 -ffunction-sections -fdata-sections
 * -Iinclude tests/test_sport_poll_scheduler.c -Wl,--gc-sections -o /tmp/sport-poll
 */
#include <assert.h>

#include "../cfw_sport_v3/app_e84_sport_v3.c"

typedef enum {
    HEALTHY, BOOST_OUTAGE, BARO_OUTAGE, OIL_OUTAGE, WHOLE_OUTAGE, PARKED, HIDE, CANCEL, PASSIVE, LOST
} scenario_t;

typedef struct {
    query_id_t id;
    uint32_t started, ended;
} attempt_t;

static scenario_t scenario;
static attempt_t attempts[17000];
static unsigned count[Q_COUNT], attempt_count, rounds, stop_after, jobs;
static uint32_t clock_ms;
static unsigned idle_count, hidden_count, round_start;
static bool cancelled;
static uint8_t gear_reply;
static bool saw_park, saw_reverse;

uint32_t cfw_time_ms(void) { return clock_ms; }
int cfw_job_cancelled(void) { return cancelled; }
void cfw_lock(void) {}
void cfw_unlock(void) {}
void cfw_log(const char *fmt, ...) { (void)fmt; }

int cfw_job(CfwJobFn work, CfwJobFn done, void *arg) {
    assert(work == poll_work && done == NULL && arg == NULL);
    jobs++;
    return 0;
}

void cfw_sleep_ms(uint32_t ms) {
    if (!g_visible) {
        assert(scenario == HIDE && (ms == 250u || ms == 500u));
        assert(attempt_count == 3u);
        if (++hidden_count == 10u) {
            round_start = attempt_count;
            app_visible(1);
        }
    } else {
        assert(ms == POLL_GAP_MS || ms == POLL_IDLE_MS);
        unsigned first = round_start;
        if (rounds == 0u && first == 0u && attempts[0].id == Q_BARO) first++;
        assert(attempt_count - first <= 3u);
        if (scenario == HEALTHY || scenario == BARO_OUTAGE ||
            scenario == OIL_OUTAGE || scenario == PARKED) {
            unsigned slot = rounds & 3u;
            unsigned expect_aux = (poll_map[slot] != Q_COUNT) ? 1u : 0u;
            assert(attempt_count - first == 2u + expect_aux);
            assert(attempts[first].id == Q_RPM_TRQ && attempts[first + 1u].id == Q_BOOST);
            if (expect_aux) {
                query_id_t aux = attempts[first + 2u].id;
                assert(aux == poll_map[slot] ||
                       (slot == 0u && (aux == Q_OIL || aux == Q_PN)) ||
                       (slot == 2u && (aux == Q_BARO || (g_target_spd < 20 && aux == Q_OIL))));
            }
        }
        unsigned sent = attempt_count - round_start;
        assert((ms == POLL_IDLE_MS) == (sent == 0u));
        if (ms == POLL_IDLE_MS) idle_count++;
        round_start = attempt_count;
        if (++rounds == stop_after) cancelled = true;
        if (scenario == PARKED) {
            saw_park |= g_live.gear_valid && g_live.gear_mode == GEAR_PN;
            saw_reverse |= g_live.gear_valid && g_live.gear_mode == GEAR_R;
            if (rounds == 12u) gear_reply = 0x0au;
            if (rounds == 24u) {
                g_target_spd = 80;
                gear_reply = 3u;
            }
        }
    }
    clock_ms += ms;
}

static void put_u16(uint8_t *dest, uint16_t value) {
    dest[0] = (uint8_t)(value >> 8);
    dest[1] = (uint8_t)value;
}

int cfw_car_query(unsigned ecu, const CfwCarStep *steps, unsigned steps_count,
                  uint32_t max_age, uint32_t timeout, CfwCarReply *rep) {
    assert(g_visible && !cancelled && steps_count == 1 && timeout == 600u);
    query_id_t id;
    for (id = 0; id < Q_COUNT; id++) {
        const query_spec_t *spec = &queries[id];
        if (ecu == spec->ecu && steps->size == spec->size &&
            memcmp(steps->bytes, spec->bytes, spec->size) == 0) break;
    }
    assert(id < Q_COUNT && max_age == queries[id].max_age_ms);
    assert(attempt_count < sizeof(attempts) / sizeof(attempts[0]));
    attempt_t *entry = &attempts[attempt_count++];
    *entry = (attempt_t){id, clock_ms, clock_ms};
    unsigned nth = ++count[id];
    uint32_t delay = 29u + (attempt_count % 19u);
    int rc = 0;
    memset(rep, 0, sizeof(*rep));
    rep->size = queries[id].min_reply;
    memcpy(rep->bytes, steps->bytes, steps->size);
    rep->bytes[0] += 0x40u;

    switch (id) {
    case Q_RPM_TRQ: put_u16(rep->bytes + 13, 4000u); break;
    case Q_BOOST: put_u16(rep->bytes + 3, 23040u); break; /* 1800 mbar */
    case Q_BARO: put_u16(rep->bytes + 3, 23040u); break; /* 900 mbar */
    case Q_OIL: put_u16(rep->bytes + 3, 200u); break;
    case Q_GEAR: rep->bytes[3] = gear_reply; break;
    default: break;
    }

    if (scenario == BOOST_OUTAGE && id == Q_BOOST && nth <= 8u) {
        if (nth == 1u || nth == 8u) { delay = timeout; rc = 2; }
        if (nth == 2u) { rc = 1; rep->nrc = 0x12; }
        if (nth == 3u) rep->size = 4;
        if (nth == 4u) rep->bytes[2] ^= 1;
        if (nth == 5u) put_u16(rep->bytes + 3, 0u);
        if (nth == 6u) rc = -1;
        if (nth == 7u) { delay = 599u; rc = 2; }
    } else if (scenario == BARO_OUTAGE && id == Q_BARO) {
        if (nth == 1u) put_u16(rep->bytes + 3, 0u);
        else if (nth == 2u || nth == 4u) { delay = timeout; rc = 2; }
        if (nth <= 3u) assert(!g_boost_valid && g_boost_hist_cnt == 0 && g_boost_peak_x100 == 0);
        if (nth == 4u) assert(g_boost_valid && g_baro_mbar == 900);
    } else if (scenario == OIL_OUTAGE && id == Q_OIL && nth == 2u) {
        assert(g_live.oil.valid);
        delay = timeout;
        rc = 2;
    } else if (scenario == WHOLE_OUTAGE && rounds < 30u) {
        delay = rounds < 4u ? timeout : 40u;
        rc = 2;
    } else if (scenario == CANCEL && id == Q_BOOST) {
        cancelled = true;
        delay = 2519u; /* The underlying query can return past its nominal budget. */
        rc = 2;
    } else if (scenario == HIDE && attempt_count == 3u) {
        /* CFW hides the app while the first Boost request is in flight. */
        app_visible(0);
        delay = timeout;
        rc = 2;
    }

    clock_ms += delay;
    if (scenario == PASSIVE || (scenario == LOST && rounds < 10)) {
        passive_data.raw = 3;
        passive_data.gear_ms = clock_ms;
    }
    entry->ended = clock_ms;
    return rc;
}

static void simulate(scenario_t next, unsigned limit, uint32_t start_clock) {
    passive_reset();
    scenario = next;
    clock_ms = start_clock;
    stop_after = limit;
    attempt_count = rounds = round_start = jobs = idle_count = hidden_count = 0;
    cancelled = false;
    saw_park = saw_reverse = false;
    g_target_spd = (next == PARKED || next == PASSIVE || next == LOST) ? 0 : 400;
    gear_reply = next == PARKED ? 0 : 4;
    g_visible = g_poll_running = 0;
    g_boost_valid = g_boost_peak_x100 = g_boost_hist_cnt = 0;
    g_baro_mbar = 1013;
    memset(&g_live, 0, sizeof(g_live));
    memset(count, 0, sizeof(count));
    memset(g_fail, 0, sizeof(g_fail));
    memset(g_next_ms, 0, sizeof(g_next_ms));
    app_visible(1);
    poll_work(NULL);
    assert(jobs == 1 && !g_poll_running);
}

static uint32_t next_attempt_gap(query_id_t id, unsigned after) {
    const attempt_t *previous = NULL;
    unsigned nth = 0;
    for (unsigned i = 0; i < attempt_count; i++) {
        if (attempts[i].id != id) continue;
        if (++nth == after + 1u) return attempts[i].started - previous->ended;
        previous = &attempts[i];
    }
    assert(!"missing retry");
    return 0;
}

int main(void) {
    simulate(HEALTHY, 100u, UINT32_MAX - 500u);
    assert(count[Q_RPM_TRQ] == 100u && count[Q_BOOST] == 100u);
    assert(count[Q_GEAR] + count[Q_OIL] == 50u);
    assert(count[Q_BARO] == 1u && count[Q_PN] == 0);
    assert(g_target_boost_x100 == 90 && g_boost_peak_x100 == 90 && g_boost_hist_cnt == 48);

    simulate(BOOST_OUTAGE, 200u, UINT32_MAX - 2300u);
    assert(count[Q_RPM_TRQ] == 200u && count[Q_BOOST] < 200u);
    assert(next_attempt_gap(Q_BOOST, 4) < 1500u);
    assert(next_attempt_gap(Q_BOOST, 5) >= 1500u);
    assert(next_attempt_gap(Q_BOOST, 7) >= 1500u);
    assert(next_attempt_gap(Q_BOOST, 8) >= 3000u);
    assert(next_attempt_gap(Q_BOOST, 9) < 1500u);
    assert(!g_fail[Q_BOOST] && g_live.rpm_valid && g_boost_valid);

    simulate(BARO_OUTAGE, 6000u, UINT32_MAX - 3000u);
    assert(next_attempt_gap(Q_BARO, 1) >= 3000u);
    assert(next_attempt_gap(Q_BARO, 2) >= 3000u);
    assert(next_attempt_gap(Q_BARO, 3) >= 600000u);
    assert(next_attempt_gap(Q_BARO, 4) >= 3000u && next_attempt_gap(Q_BARO, 4) < 4000u);
    assert(g_baro_mbar == 900 && g_target_boost_x100 == 90);
    assert(count[Q_RPM_TRQ] == 6000u && count[Q_BOOST] == 6000u);

    simulate(OIL_OUTAGE, 250u, 100u);
    assert(next_attempt_gap(Q_OIL, 1) >= 10000u);
    assert(next_attempt_gap(Q_OIL, 2) >= 3000u && next_attempt_gap(Q_OIL, 2) < 4000u);
    assert(count[Q_RPM_TRQ] == 250u && count[Q_BOOST] == 250u && g_live.oil.valid);

    simulate(WHOLE_OUTAGE, 250u, 100u);
    assert(idle_count > 0 && g_live.rpm_valid && g_boost_valid);
    assert(!g_fail[Q_RPM_TRQ] && !g_fail[Q_BOOST] && !g_fail[Q_BARO]);

    simulate(PARKED, 60u, 100u);
    assert(saw_park && saw_reverse && count[Q_PN] > 0 && g_live.gear_mode == GEAR_D);
    assert(next_attempt_gap(Q_PN, 1) >= 250u);

    simulate(HIDE, 40u, 100u);
    assert(hidden_count == 10u && !g_fail[Q_BOOST] && g_boost_valid);
    simulate(CANCEL, 40u, 100u);
    assert(attempt_count == 3u && g_live.rpm_valid && !g_boost_valid && !g_fail[Q_BOOST]);
    assert(ema_alpha(66, EMA_RPM_MS) == 185u && ema_alpha(66, EMA_BOOST_MS) == 185u);
    assert(ema_alpha(66, EMA_TORQUE_MS) == 159u && ema_alpha(66, EMA_SPEED_MS) == 90u);
    simulate(PASSIVE, 100, 0);
    assert(!count[Q_GEAR] && !count[Q_PN] && count[Q_OIL]);
    assert(count[Q_RPM_TRQ] == 100 && count[Q_BOOST] == 100);
    printf("PASS: passive 100 rounds %u requests, gear=0 PN=0 pedal=0 dsc=0\n", attempt_count);
    simulate(LOST, 100, 0);
    assert(count[Q_PN] && count[Q_GEAR]);
    puts("PASS: static schedule, timeout/backoff, BARO/oil retry, outage recovery, P/N, hide/resume, cancellation, clock wrap, EMA");
    return 0;
}
