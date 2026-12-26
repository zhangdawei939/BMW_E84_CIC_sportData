#include "e84_theme_abi.h"

static void bad_bake(void *st, const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                     int32_t slot_idx, int32_t slot_total) {
    (void)st; (void)api; (void)fb; (void)stride; (void)slot_idx; (void)slot_total;
}
static void bad_render(void *st, const e84_host_api_t *api, uint32_t *fb, int32_t stride,
                       const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    (void)st; (void)api; (void)fb; (void)stride; (void)ctx; (void)dl;
}

static const e84_theme_plugin_v1_t g_bad = {
    99u, /* Wrong ABI version on purpose */
    (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "99", "bad_abi", "BAD", "Bad ABI Test Plugin",
    E84_THEME_CAT_CLUSTER, 0xff0000u,
    NULL, bad_bake, bad_render, NULL
};

const e84_theme_plugin_v1_t *e84_theme_entry_v1(void) { return &g_bad; }
