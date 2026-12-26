#include "f1_config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void f1_config_defaults(f1_config_t *cfg) {
    if (!cfg) return;
    /* Fail-closed default: PASSIVE_KCAN (0% active UDS unless explicitly enabled) */
    cfg->bus_mode             = BUS_MODE_PASSIVE_KCAN;
    cfg->iat_uds_interval_ms  = 1000u;  /* Strict <= 1.0 Hz floor */
    cfg->torque_max_nm        = 350u;   /* N20B20 18i default 0-350 Nm */
    cfg->torque_ema_permille  = 250u;   /* alpha = 0.25 */
    cfg->rpm_shift_flash      = 6500u;
    cfg->rpm_redline          = 7000u;
    cfg->sensor_timeout_ms    = 2500u;
    cfg->show_design_grid     = false;
    cfg->watchdog_arm_ms      = 65000u; /* Minimum 65s boot guard floor */
    cfg->watchdog_max_ticks   = 130u;   /* Minimum 130-tick floor */
    cfg->safe_margin_left     = 56u;
    cfg->safe_margin_right    = 56u;
    cfg->safe_margin_top      = 32u;
    cfg->safe_margin_bottom   = 32u;
    snprintf(cfg->themes_dir, sizeof(cfg->themes_dir), "/mnt/hbdebug/e84_dash/themes");
    cfg->target_fps           = 60u;
    cfg->slow_period_ms       = 1000u;
    cfg->show_perf_hud        = false;
}

static char *trim_ws(char *s) {
    char *e;
    while (*s && isspace((unsigned char)*s)) s++;
    e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) e--;
    *e = '\0';
    return s;
}

static bool parse_u32_exact(const char *val, uint32_t *out) {
    char *endp = NULL;
    unsigned long v;
    if (!val || !val[0] || !isdigit((unsigned char)val[0])) return false;
    v = strtoul(val, &endp, 10);
    if (!endp || *endp != '\0') return false;
    *out = (uint32_t)v;
    return true;
}

bool f1_config_load(f1_config_t *cfg, const char *path) {
    FILE *fp;
    char line[256];
    if (!cfg) return false;
    f1_config_defaults(cfg);
    if (!path) return false;

    fp = fopen(path, "r");
    if (!fp) return false;

    while (fgets(line, sizeof(line), fp)) {
        char *eq, *k, *v;
        uint32_t uv = 0;

        /* R2-09: Reject overlong/truncated lines fail-closed */
        if (strchr(line, '\n') == NULL && !feof(fp)) {
            fclose(fp);
            f1_config_defaults(cfg);
            return false;
        }

        k = trim_ws(line);
        if (*k == '\0' || *k == '#') continue;
        eq = strchr(k, '=');
        if (!eq) continue;
        *eq = '\0';
        k = trim_ws(k);
        v = trim_ws(eq + 1);

        if (strcmp(k, "bus_mode") == 0) {
            if (strcmp(v, "hybrid_uds") == 0)        cfg->bus_mode = BUS_MODE_HYBRID_UDS;
            else if (strcmp(v, "passive_kcan") == 0) cfg->bus_mode = BUS_MODE_PASSIVE_KCAN;
            else                                     cfg->bus_mode = BUS_MODE_PASSIVE_KCAN;
        } else if (strcmp(k, "iat_uds_interval_ms") == 0) {
            if (parse_u32_exact(v, &uv)) {
                cfg->iat_uds_interval_ms = (uv < 1000u) ? 1000u : (uv > 10000u ? 10000u : uv);
            }
        } else if (strcmp(k, "torque_max_nm") == 0) {
            if (parse_u32_exact(v, &uv)) {
                cfg->torque_max_nm = (uv == 500u) ? 500u : 350u;
            }
        } else if (strcmp(k, "torque_ema_permille") == 0) {
            if (parse_u32_exact(v, &uv) && uv >= 50u && uv <= 1000u) {
                cfg->torque_ema_permille = (uint16_t)uv;
            }
        } else if (strcmp(k, "rpm_shift_flash") == 0) {
            if (parse_u32_exact(v, &uv) && uv >= 4500u && uv <= 7500u) {
                cfg->rpm_shift_flash = (uint16_t)uv;
            }
        } else if (strcmp(k, "rpm_redline") == 0) {
            if (parse_u32_exact(v, &uv) && uv >= 5500u && uv <= 8500u) {
                cfg->rpm_redline = (uint16_t)uv;
            }
        } else if (strcmp(k, "sensor_timeout_ms") == 0) {
            if (parse_u32_exact(v, &uv) && uv >= 500u && uv <= 10000u) {
                cfg->sensor_timeout_ms = uv;
            }
        } else if (strcmp(k, "show_design_grid") == 0) {
            cfg->show_design_grid = (strcmp(v, "1") == 0 || strcmp(v, "true") == 0);
        } else if (strcmp(k, "watchdog_arm_ms") == 0) {
            if (parse_u32_exact(v, &uv)) {
                cfg->watchdog_arm_ms = (uv < 65000u) ? 65000u : (uv > 300000u ? 300000u : uv);
            }
        } else if (strcmp(k, "watchdog_max_ticks") == 0) {
            if (parse_u32_exact(v, &uv)) {
                cfg->watchdog_max_ticks = (uv < 130u) ? 130u : (uv > 1000u ? 1000u : uv);
            }
        } else if (strcmp(k, "safe_margin_left") == 0) {
            if (parse_u32_exact(v, &uv)) cfg->safe_margin_left = (uint16_t)(uv > 140u ? 140u : uv);
        } else if (strcmp(k, "safe_margin_right") == 0) {
            if (parse_u32_exact(v, &uv)) cfg->safe_margin_right = (uint16_t)(uv > 140u ? 140u : uv);
        } else if (strcmp(k, "safe_margin_top") == 0) {
            if (parse_u32_exact(v, &uv)) cfg->safe_margin_top = (uint16_t)(uv > 72u ? 72u : uv);
        } else if (strcmp(k, "safe_margin_bottom") == 0) {
            if (parse_u32_exact(v, &uv)) cfg->safe_margin_bottom = (uint16_t)(uv > 72u ? 72u : uv);
        } else if (strcmp(k, "themes_dir") == 0) {
            if (v[0] != '\0') snprintf(cfg->themes_dir, sizeof(cfg->themes_dir), "%s", v);
        } else if (strcmp(k, "target_fps") == 0) {
            if (parse_u32_exact(v, &uv)) cfg->target_fps = (uv == 30u) ? 30u : 60u;
        } else if (strcmp(k, "slow_period_ms") == 0) {
            if (parse_u32_exact(v, &uv) && uv >= 500u && uv <= 5000u) cfg->slow_period_ms = uv;
        } else if (strcmp(k, "show_perf_hud") == 0) {
            cfg->show_perf_hud = (strcmp(v, "1") == 0 || strcmp(v, "true") == 0);
        }
    }
    fclose(fp);
    return true;
}
