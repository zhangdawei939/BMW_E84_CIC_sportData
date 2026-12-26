#include "f1_watchdog.h"
#include "hal_cic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void cp_str(char *dst, size_t sz, const char *src) {
    if (!dst || sz == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    strncpy(dst, src, sz - 1);
    dst[sz - 1] = '\0';
}

wd_state_t f1_wd_begin(f1_watchdog_t *wd, const char *lock_path, const char *disable_path,
                       uint32_t arm_ms, uint32_t max_ticks, uint64_t now_ms) {
    char buf[64], out[64];
    uint32_t prev = 0;
    if (!wd) return WD_TRIPPED;
    memset(wd, 0, sizeof(*wd));
    wd->state = WD_TRIPPED;
    if (!lock_path || !disable_path || !lock_path[0] || !disable_path[0]) return WD_TRIPPED;

    cp_str(wd->lock_path, sizeof(wd->lock_path), lock_path);
    cp_str(wd->disable_path, sizeof(wd->disable_path), disable_path);
    wd->start_ms  = now_ms;
    wd->arm_ms    = (arm_ms < 65000u) ? 65000u : arm_ms;
    wd->max_ticks = (max_ticks < 130u) ? 130u : max_ticks;

    if (cic_sys_file_exists(wd->disable_path)) {
        wd->state = WD_TRIPPED;
        return wd->state;
    }
    if (cic_sys_file_exists(wd->lock_path)) {
        bool parsed_ok = false;
        if (cic_sys_read_text(wd->lock_path, buf, sizeof(buf))) {
            char *endp = NULL;
            long c = strtol(buf, &endp, 10);
            if (endp != buf && c > 0 && c < 100) {
                prev = (uint32_t)c;
                parsed_ok = true;
            }
        }
        /* Fail-closed on empty/corrupt lock file (D03): treat as >=1 prior crash -> trips fuse */
        if (!parsed_ok) prev = 1u;
        prev++;
        wd->crashes = prev;
        if (prev >= 2u) {
            /* R2-04: ONLY remove lock_path if disabled.flag persisted cleanly!
             * If disabled.flag write fails, preserve boot_try.lock so subsequent boots stay TRIPPED! */
            if (cic_sys_write_text(wd->disable_path, "TRIPPED_BY_BOOT_GUARD\n")) {
                (void)cic_sys_remove(wd->lock_path);
            } else {
                snprintf(out, sizeof(out), "%u\n", (unsigned)prev);
                (void)cic_sys_write_text(wd->lock_path, out);
            }
            wd->state = WD_TRIPPED;
            return wd->state;
        }
    }

    snprintf(out, sizeof(out), "%u\n", (unsigned)(prev + 1u));
    if (!cic_sys_write_text(wd->lock_path, out)) {
        /* Fail-closed if lock cannot be persisted (e.g. /dev/full, read-only FS) */
        wd->state = WD_TRIPPED;
        return wd->state;
    }
    wd->state = WD_ARMING;
    return wd->state;
}

wd_state_t f1_wd_tick(f1_watchdog_t *wd, uint64_t now_ms) {
    if (!wd) return WD_TRIPPED;
    if (wd->state != WD_ARMING) return wd->state;

    wd->ticks++;
    if (wd->ticks >= wd->max_ticks && (now_ms - wd->start_ms) >= (uint64_t)wd->arm_ms) {
        if (!cic_sys_remove(wd->lock_path)) {
            wd->state = WD_TRIPPED;
            return wd->state;
        }
        wd->crashes = 0u;
        wd->state = WD_SAFE;
    }
    return wd->state;
}

bool f1_wd_verify_fingerprint(const uint8_t *actual_32b, const uint8_t *expected_32b) {
    uint8_t d = 0u, nz = 0u;
    size_t i;
    if (!actual_32b || !expected_32b) return false;
    for (i = 0; i < F1_FINGERPRINT_LEN; i++) {
        d  |= (uint8_t)(actual_32b[i] ^ expected_32b[i]);
        nz |= actual_32b[i];
    }
    return (d == 0u && nz != 0u);
}
