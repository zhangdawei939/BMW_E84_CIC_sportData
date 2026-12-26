#ifndef E84_F1_IDRIVE_H
#define E84_F1_IDRIVE_H

#include "f1_types.h"
#include "f1_config.h"

typedef enum {
    IDRIVE_NONE = 0,
    IDRIVE_UP,
    IDRIVE_DOWN,
    IDRIVE_LEFT,
    IDRIVE_RIGHT,
    IDRIVE_CW,
    IDRIVE_CCW,
    IDRIVE_PUSH,
    IDRIVE_LONG_PUSH, /* Reset G-Force MAX in DRIVING mode */
    IDRIVE_BACK,
    IDRIVE_OPTION     /* Toggle static/dynamic debug grid + overscan corner markers */
} idrive_ev_t;

typedef enum {
    UI_MODE_DRIVING = 0,
    UI_MODE_SELECT_ZONE,
    UI_MODE_ADJUST_ZONE
} ui_mode_t;

typedef struct {
    int16_t dx;
    int16_t dy;
} f1_offset_t;

typedef struct {
    ui_mode_t    mode;
    f1_zone_id_t focused;
    int16_t      step_px;
    f1_offset_t  offsets[DZONE_COUNT];
    bool         layout_dirty;
    bool         gmax_reset_triggered;
    bool         bus_mode_toggle_triggered;
    uint8_t      safe_preset_idx; /* 0: Aftermarket Std (56/32), 1: Aggressive (72/48/36), 2: OEM 8.8 (24/16) */
} f1_idrive_t;

void       f1_idrive_init(f1_idrive_t *ui);
cic_rect_t f1_idrive_safe_bounds(const f1_config_t *cfg);
cic_rect_t f1_idrive_base_card_rect(const f1_config_t *cfg, f1_zone_id_t zone);
cic_rect_t f1_idrive_effective_rect(const f1_idrive_t *ui, const f1_config_t *cfg, f1_zone_id_t zone);
bool       f1_idrive_handle(f1_idrive_t *ui, f1_config_t *cfg, idrive_ev_t ev);
bool       f1_idrive_save_layout(const f1_idrive_t *ui, const f1_config_t *cfg, const char *path);
bool       f1_idrive_load_layout(f1_idrive_t *ui, f1_config_t *cfg, const char *path);

#endif /* E84_F1_IDRIVE_H */
