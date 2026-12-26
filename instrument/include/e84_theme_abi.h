#ifndef E84_THEME_ABI_H
#define E84_THEME_ABI_H

#include <stdint.h>
#include <stdbool.h>
#include "f1_types.h"
#include "f1_host_gfx.h"

/*
 * BMW E84 CIC Hot-Pluggable Frontend Theme Plugin ABI (v1).
 *
 * Each theme compiles to an independent shared object (`themes/<name>.so`) exporting
 * ONE symbol:
 *
 *   const e84_theme_plugin_v1_t *e84_theme_entry_v1(void);
 *
 * Themes NEVER read CAN/UDS/SHM/filesystem directly. They receive:
 *   1. `const e84_host_api_t *api` (shared 9-face AA font + drawing primitives)
 *   2. `const e84_theme_frame_ctx_t *ctx` (read-only telemetry + frame flags)
 *   3. Live native BGRA8888 canvas (0xRRGGBBFF) + dirty rect emitter.
 *
 * SH-4A QNX 6.3.2 rule: compile all plugins with `-std=c99 -O2 -ml -m4a
 * -matomic-model=hard-llcs -shared -fPIC -Wl,--hash-style=sysv` and pure `double`
 * (or integer) math so `fpchg == 0`.
 */
#define E84_THEME_ABI_VERSION 1u
#define E84_THEME_ENTRY_SYM   "e84_theme_entry_v1"

typedef enum {
    E84_THEME_CAT_CLUSTER = 0, /* Driver instrument cluster */
    E84_THEME_CAT_AUX     = 1  /* Auxiliary center-console data monitor */
} e84_theme_cat_t;

typedef struct {
    const telemetry_snapshot_t *snap;
    uint32_t bus_mode;         /* bus_mode_t */
    uint32_t source_tag;       /* e84_source_tag_t */
    uint16_t rpm_shift_flash;  /* default 6500 */
    uint16_t rpm_redline;      /* default 7000 */
    uint16_t torque_max_nm;    /* default 350 or 500 */
    uint32_t frame_seq;
    uint32_t now_ms_lo;
    bool     do_slow;          /* true only on 1 Hz / 0.5 Hz / 2 Hz thermal ticks or prime */
    bool     force_full;       /* true after theme switch or menu close */
    int32_t  theme_slot_idx;   /* 0-based index among loaded themes */
    int32_t  theme_slot_total; /* total loaded themes */
} e84_theme_frame_ctx_t;

typedef struct {
    uint32_t        abi_version;   /* MUST equal E84_THEME_ABI_VERSION */
    uint32_t        struct_size;   /* MUST equal sizeof(e84_theme_plugin_v1_t) */
    const char     *id_str;        /* e.g. "01" */
    const char     *slug;          /* e.g. "bmw_id7_hex" */
    const char     *short_name;    /* e.g. "BMW iD7" */
    const char     *display_name;  /* e.g. "BMW iDrive 7 Live Cockpit Sport" */
    e84_theme_cat_t category;
    uint32_t        accent_rgb;    /* 0xRRGGBB for menu highlight dot */

    /* Called once on theme activation (and after rescan). Returns opaque plugin state or NULL. */
    void *(*create)(const e84_host_api_t *api);
    /* Bake static background & span/needle LUTs, copy g_bg -> canvas, reset caches. */
    void  (*bake)(void *state, const e84_host_api_t *api, uint32_t *canvas, int32_t stride_px,
                  int32_t slot_idx, int32_t slot_total);
    /* Incremental delta render directly into native 0xRRGGBBFF canvas; appends dirty rects. */
    void  (*render)(void *state, const e84_host_api_t *api, uint32_t *canvas, int32_t stride_px,
                    const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl);
    /* Clean up opaque plugin state on unload / theme switch. */
    void  (*destroy)(void *state);
} e84_theme_plugin_v1_t;

typedef const e84_theme_plugin_v1_t *(*e84_theme_entry_fn_t)(void);

#endif /* E84_THEME_ABI_H */
