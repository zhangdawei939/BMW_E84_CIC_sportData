#ifndef E84_F1_CONFIG_H
#define E84_F1_CONFIG_H

#include "f1_types.h"

typedef struct {
    bus_mode_t bus_mode;
    uint32_t   iat_uds_interval_ms;
    uint16_t   torque_max_nm;       /* 350 default, 500 optional */
    uint16_t   torque_ema_permille;
    uint16_t   rpm_shift_flash;
    uint16_t   rpm_redline;
    uint32_t   sensor_timeout_ms;
    bool       show_design_grid;
    uint32_t   watchdog_arm_ms;
    uint32_t   watchdog_max_ticks;
    /* Overscan / Aftermarket Large-Screen Safe-Area Insets (px inside 1280x480) */
    uint16_t   safe_margin_left;    /* Default 56 px (~4.4%) */
    uint16_t   safe_margin_right;   /* Default 56 px (~4.4%) */
    uint16_t   safe_margin_top;     /* Default 32 px (~6.7%) */
    uint16_t   safe_margin_bottom;  /* Default 32 px (~6.7%) */
    /* Decoupled plugin frontend settings */
    char       themes_dir[128];
    uint16_t   target_fps;          /* 30 or 60 Hz */
    uint32_t   slow_period_ms;      /* 500..5000 ms thermal refresh cadence */
    bool       show_perf_hud;
} f1_config_t;

void f1_config_defaults(f1_config_t *cfg);
bool f1_config_load(f1_config_t *cfg, const char *path);

#endif /* E84_F1_CONFIG_H */
