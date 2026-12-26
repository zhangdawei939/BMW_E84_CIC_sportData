#ifndef E84_F1_RENDERER_H
#define E84_F1_RENDERER_H

#include "f1_types.h"
#include "f1_config.h"
#include "f1_idrive.h"

typedef struct {
    bool                 static_drawn;
    bool                 last_grid;
    bool                 last_yielded;
    bool                 last_flash_off;
    int32_t              last_rpm_lit;
    uint16_t             last_torque_max_nm;
    uint16_t             last_ml, last_mr, last_mt, last_mb;
    telemetry_snapshot_t prev;
    uint32_t             frame_idx;
    uint32_t             static_draw_count; /* Must remain 1 during normal driving! */
} f1_renderer_t;

void f1_renderer_init(f1_renderer_t *r);
void f1_renderer_render(f1_renderer_t *r,
                        const f1_config_t *cfg,
                        const telemetry_snapshot_t *snap,
                        f1_idrive_t *ui,
                        bool force_full);

#endif /* E84_F1_RENDERER_H */
