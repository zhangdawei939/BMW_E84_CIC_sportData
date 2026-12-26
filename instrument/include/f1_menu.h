#ifndef E84_F1_MENU_H
#define E84_F1_MENU_H

#include "f1_types.h"
#include "f1_config.h"
#include "f1_idrive.h"
#include "f1_theme_mgr.h"
#include "e84_shm_telemetry.h"

/*
 * BMW iDrive Right-Side OPTION Drawer Menu (L1-2 Option B: anti-accidental-touch).
 *
 * - In MENU_CLOSED (driving), CW/CCW rotation is STRICTLY ignored (no accidental switch!).
 * - Press OPTION or PUSH to open the 364x416 right-side drawer; left 804px keeps live preview.
 * - 10s inactivity auto-close. Zero CPU / zero dirty-rect overhead when closed.
 */
#define E84_MENU_X 860
#define E84_MENU_Y 32
#define E84_MENU_W 364
#define E84_MENU_H 416
#define E84_MENU_AUTO_CLOSE_MS 10000u

typedef enum {
    MENU_CLOSED = 0,
    MENU_ROOT,
    MENU_THEMES,
    MENU_DISPLAY,
    MENU_BUS_DIAG,
    MENU_MAINT,
    MENU_PLUGIN_HEALTH
} e84_menu_page_t;

typedef struct {
    bool     rescan_themes;
    bool     theme_changed;
    int32_t  new_theme_idx;
    bool     request_gmax_reset;
    bool     request_bus_toggle;
    bool     request_export_diag;
    bool     request_restore_defaults;
    bool     request_yield_oem;
    bool     save_user_conf;
    bool     full_redraw_needed; /* true when menu closes or theme changes */
} e84_menu_actions_t;

typedef struct {
    e84_menu_page_t page;
    int32_t         cursor;
    int32_t         scroll;
    uint32_t        last_activity_ms;
    bool            dirty;
    bool            was_open;
    uint32_t        saved_theme_before_preview;
    char            toast[48];
    uint32_t        toast_until_ms;
} e84_menu_t;

void f1_menu_init(e84_menu_t *m);
bool f1_menu_is_open(const e84_menu_t *m);
void f1_menu_toast(e84_menu_t *m, const char *msg, uint32_t now_ms, uint32_t duration_ms);
void f1_menu_handle_key(e84_menu_t *m, idrive_ev_t ev, f1_config_t *cfg,
                        const e84_theme_mgr_t *mgr, uint32_t now_ms, e84_menu_actions_t *act);
void f1_menu_tick(e84_menu_t *m, uint32_t now_ms, e84_menu_actions_t *act);
void f1_menu_render(e84_menu_t *m, const e84_host_api_t *api, uint32_t *canvas, int32_t stride_px,
                    const e84_theme_mgr_t *mgr, const f1_config_t *cfg,
                    const e84_telemetry_read_t *tread, double fps, double draw_ms,
                    double blit_pct, uint32_t now_ms, e84_dirty_list_t *dl);
bool f1_menu_save_user_conf(const f1_config_t *cfg, const char *active_theme_file, const char *path);
bool f1_menu_load_user_conf(f1_config_t *cfg, char out_theme_file[64], const char *path);

#endif /* E84_F1_MENU_H */
