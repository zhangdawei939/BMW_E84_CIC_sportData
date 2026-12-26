#ifndef E84_F1_THEME_MGR_H
#define E84_F1_THEME_MGR_H

#include "e84_theme_abi.h"

#define E84_MAX_THEMES   32
#define E84_MAX_REJECTED 16

typedef struct {
    char                        filename[64];
    char                        full_path[320];
    void                       *dl_handle;
    const e84_theme_plugin_v1_t *plugin;
    void                       *state;
    uint32_t                    file_bytes;
    bool                        is_builtin;
} e84_loaded_theme_t;

typedef struct {
    char filename[64];
    char reason[96];
} e84_rejected_theme_t;

typedef struct {
    e84_host_api_t        host_api;
    e84_theme_buf_t      *buf;
    char                  themes_dir[256];
    e84_loaded_theme_t    themes[E84_MAX_THEMES];
    int32_t               count;
    int32_t               active_idx;
    e84_rejected_theme_t  rejected[E84_MAX_REJECTED];
    int32_t               rejected_count;
    uint32_t              rescan_count;
} e84_theme_mgr_t;

void f1_theme_mgr_init(e84_theme_mgr_t *mgr, e84_theme_buf_t *buf, const char *themes_dir);
/* Scan themes_dir for *.so plugins (sorted ascending, rejecting symlinks & bad ABI).
 * Preserves active theme by filename if still valid; falls back to built-in minimal theme if 0 loaded. */
int32_t f1_theme_mgr_rescan(e84_theme_mgr_t *mgr, const char *preferred_filename);
bool f1_theme_mgr_select(e84_theme_mgr_t *mgr, int32_t idx, uint32_t *canvas, int32_t stride_px);
bool f1_theme_mgr_select_by_name(e84_theme_mgr_t *mgr, const char *filename, uint32_t *canvas, int32_t stride_px);
void f1_theme_mgr_render(e84_theme_mgr_t *mgr, uint32_t *canvas, int32_t stride_px,
                         const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl);
const e84_loaded_theme_t *f1_theme_mgr_active(const e84_theme_mgr_t *mgr);
void f1_theme_mgr_shutdown(e84_theme_mgr_t *mgr);

#endif /* E84_F1_THEME_MGR_H */
