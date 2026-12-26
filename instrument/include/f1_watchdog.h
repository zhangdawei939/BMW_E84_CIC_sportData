#ifndef E84_F1_WATCHDOG_H
#define E84_F1_WATCHDOG_H

#include <stdint.h>
#include <stdbool.h>

#define F1_FINGERPRINT_LEN 32u

typedef enum {
    WD_DISABLED = 0,
    WD_ARMING,
    WD_SAFE,
    WD_TRIPPED
} wd_state_t;

typedef struct {
    wd_state_t state;
    char       lock_path[256];
    char       disable_path[256];
    uint64_t   start_ms;
    uint32_t   arm_ms;
    uint32_t   max_ticks;
    uint32_t   ticks;
    uint32_t   crashes;
} f1_watchdog_t;

wd_state_t f1_wd_begin(f1_watchdog_t *wd, const char *lock_path, const char *disable_path,
                       uint32_t arm_ms, uint32_t max_ticks, uint64_t now_ms);
wd_state_t f1_wd_tick(f1_watchdog_t *wd, uint64_t now_ms);
bool       f1_wd_verify_fingerprint(const uint8_t *actual_32b, const uint8_t *expected_32b);

#endif /* E84_F1_WATCHDOG_H */
