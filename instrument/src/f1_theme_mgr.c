#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "f1_theme_mgr.h"
#include <dirent.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* Built-in minimal fallback theme so the dash ALWAYS stays alive even if themes/ is empty or broken. */
static void fb_bake(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                    int32_t slot_idx, int32_t slot_total) {
    (void)st; (void)slot_idx; (void)slot_total;
    api->reset_buf_state();
    api->bg_backdrop(E84_HEX(0x0c0e14), E84_HEX(0x040508), false);
    api->text_center(api->buf->bg, E84_GFX_W, 640, 56, E84_FONT_16B, "FALLBACK TELEMETRY VIEW (NO EXTERNAL PLUGINS LOADED)", E84_HEX(0xf59e0b));
    api->text_center(api->buf->bg, E84_GFX_W, 640, 290, E84_FONT_13B, "KM/H  `  OPTION MENU -> THEMES -> RESCAN", E84_HEX(0x94a3b8));
    api->reset_and_blit_bg(canvas, stride);
}

static void fb_render(void *st, const e84_host_api_t *api, uint32_t *canvas, int32_t stride,
                      const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    char b[64];
    const telemetry_snapshot_t *s = ctx->snap;
    (void)st;
    if (!api->buf->primed || ctx->force_full || api->buf->speed != (s->speed_valid ? (int32_t)s->speed_kmh : -1)) {
        api->restore_box(canvas, stride, dl, 500, 170, 280, 96);
        if (s->speed_valid) snprintf(b, sizeof(b), "%u", (unsigned)s->speed_kmh);
        else snprintf(b, sizeof(b), "--");
        api->text_center(canvas, stride, 640, 218, E84_FONT_96I, b, E84_HEX(0xffffff));
    }
    if (!api->buf->primed || ctx->force_full || api->buf->rpm != (s->rpm_valid ? (int32_t)s->rpm : -1)) {
        api->restore_box(canvas, stride, dl, 480, 326, 320, 34);
        if (s->rpm_valid) snprintf(b, sizeof(b), "RPM %u", (unsigned)s->rpm);
        else snprintf(b, sizeof(b), "RPM --");
        api->text_center(canvas, stride, 640, 342, E84_FONT_24B, b, E84_HEX(0x38bdf8));
    }
    api->commit_cache(s, ctx->frame_seq, ctx->do_slow, false);
}

static const e84_theme_plugin_v1_t g_builtin_fallback = {
    E84_THEME_ABI_VERSION,
    (uint32_t)sizeof(e84_theme_plugin_v1_t),
    "00",
    "builtin_fallback",
    "FALLBACK",
    "Built-in Safe Fallback",
    E84_THEME_CAT_CLUSTER,
    0xf59e0bu,
    NULL,
    fb_bake,
    fb_render,
    NULL
};

static bool ends_with_so(const char *name) {
    size_t n = strlen(name);
    return (n > 3u && strcmp(name + n - 3u, ".so") == 0);
}

static int cmp_names(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

static void record_reject(e84_theme_mgr_t *mgr, const char *fname, const char *reason) {
    if (mgr->rejected_count >= E84_MAX_REJECTED) return;
    snprintf(mgr->rejected[mgr->rejected_count].filename, 64, "%s", fname);
    snprintf(mgr->rejected[mgr->rejected_count].reason, 96, "%s", reason);
    mgr->rejected_count++;
}

static void unload_all(e84_theme_mgr_t *mgr) {
    for (int32_t i = 0; i < mgr->count; ++i) {
        if (mgr->themes[i].plugin && mgr->themes[i].plugin->destroy && mgr->themes[i].state) {
            mgr->themes[i].plugin->destroy(mgr->themes[i].state);
        }
        if (mgr->themes[i].dl_handle) {
            dlclose(mgr->themes[i].dl_handle);
        }
    }
    memset(mgr->themes, 0, sizeof(mgr->themes));
    mgr->count = 0;
    mgr->active_idx = 0;
}

void f1_theme_mgr_init(e84_theme_mgr_t *mgr, e84_theme_buf_t *buf, const char *themes_dir) {
    if (!mgr) return;
    memset(mgr, 0, sizeof(*mgr));
    mgr->buf = buf;
    f1_host_gfx_init(&mgr->host_api, buf);
    snprintf(mgr->themes_dir, sizeof(mgr->themes_dir), "%s",
             (themes_dir && themes_dir[0]) ? themes_dir : "/mnt/hbdebug/e84_dash/themes");
}

int32_t f1_theme_mgr_rescan(e84_theme_mgr_t *mgr, const char *preferred_filename) {
    char prev_name[64];
    DIR *dp;
    struct dirent *de;
    char *names[64];
    int n_names = 0;

    if (!mgr) return 0;
    prev_name[0] = '\0';
    if (preferred_filename && preferred_filename[0]) {
        snprintf(prev_name, sizeof(prev_name), "%s", preferred_filename);
    } else if (mgr->count > 0 && mgr->active_idx >= 0 && mgr->active_idx < mgr->count) {
        snprintf(prev_name, sizeof(prev_name), "%s", mgr->themes[mgr->active_idx].filename);
    }

    unload_all(mgr);
    mgr->rejected_count = 0;
    mgr->rescan_count++;

    dp = opendir(mgr->themes_dir);
    if (dp) {
        while ((de = readdir(dp)) != NULL && n_names < 64) {
            if (de->d_name[0] == '.') continue;
            if (!ends_with_so(de->d_name)) continue;
            names[n_names] = (char *)malloc(strlen(de->d_name) + 1u);
            if (names[n_names]) {
                strcpy(names[n_names], de->d_name);
                n_names++;
            }
        }
        closedir(dp);
    }

    if (n_names > 1) qsort(names, (size_t)n_names, sizeof(char *), cmp_names);

    for (int i = 0; i < n_names; ++i) {
        char path[320];
        struct stat st;
        void *handle;
        e84_theme_entry_fn_t entry_fn;
        const e84_theme_plugin_v1_t *plug;

        snprintf(path, sizeof(path), "%s/%s", mgr->themes_dir, names[i]);
        if (lstat(path, &st) != 0) {
            record_reject(mgr, names[i], "stat failed");
            free(names[i]);
            continue;
        }
        if (S_ISLNK(st.st_mode) || !S_ISREG(st.st_mode)) {
            record_reject(mgr, names[i], "symlink/non-regular rejected");
            free(names[i]);
            continue;
        }
        if (mgr->count >= E84_MAX_THEMES) {
            record_reject(mgr, names[i], "max themes limit reached");
            free(names[i]);
            continue;
        }
        (void)dlerror();
        handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
        if (!handle) {
            const char *err = dlerror();
            record_reject(mgr, names[i], err ? err : "dlopen failed");
            free(names[i]);
            continue;
        }
        (void)dlerror();
        entry_fn = (e84_theme_entry_fn_t)(uintptr_t)dlsym(handle, E84_THEME_ENTRY_SYM);
        if (!entry_fn) {
            record_reject(mgr, names[i], "missing e84_theme_entry_v1");
            dlclose(handle);
            free(names[i]);
            continue;
        }
        plug = entry_fn();
        if (!plug ||
            plug->abi_version != E84_THEME_ABI_VERSION ||
            plug->struct_size != (uint32_t)sizeof(e84_theme_plugin_v1_t) ||
            !plug->bake || !plug->render || !plug->id_str || !plug->short_name) {
            record_reject(mgr, names[i], "ABI version or struct_size mismatch");
            dlclose(handle);
            free(names[i]);
            continue;
        }

        e84_loaded_theme_t *lt = &mgr->themes[mgr->count++];
        snprintf(lt->filename, sizeof(lt->filename), "%s", names[i]);
        snprintf(lt->full_path, sizeof(lt->full_path), "%s", path);
        lt->dl_handle  = handle;
        lt->plugin     = plug;
        lt->state      = plug->create ? plug->create(&mgr->host_api) : NULL;
        lt->file_bytes = (uint32_t)st.st_size;
        lt->is_builtin = false;
        free(names[i]);
    }

    if (mgr->count == 0) {
        e84_loaded_theme_t *lt = &mgr->themes[mgr->count++];
        snprintf(lt->filename, sizeof(lt->filename), "00_builtin_fallback");
        lt->plugin = &g_builtin_fallback;
        lt->is_builtin = true;
    }

    mgr->active_idx = 0;
    if (prev_name[0]) {
        for (int32_t i = 0; i < mgr->count; ++i) {
            if (strcmp(mgr->themes[i].filename, prev_name) == 0) {
                mgr->active_idx = i;
                break;
            }
        }
    }
    return mgr->count;
}

bool f1_theme_mgr_select(e84_theme_mgr_t *mgr, int32_t idx, uint32_t *canvas, int32_t stride_px) {
    e84_loaded_theme_t *lt;
    if (!mgr || mgr->count <= 0) return false;
    if (idx < 0 || idx >= mgr->count) return false;
    mgr->active_idx = idx;
    lt = &mgr->themes[idx];
    if (canvas && lt->plugin && lt->plugin->bake) {
        lt->plugin->bake(lt->state, &mgr->host_api, canvas, stride_px, idx, mgr->count);
    }
    return true;
}

bool f1_theme_mgr_select_by_name(e84_theme_mgr_t *mgr, const char *filename, uint32_t *canvas, int32_t stride_px) {
    if (!mgr || !filename) return false;
    for (int32_t i = 0; i < mgr->count; ++i) {
        if (strcmp(mgr->themes[i].filename, filename) == 0) {
            return f1_theme_mgr_select(mgr, i, canvas, stride_px);
        }
    }
    return false;
}

void f1_theme_mgr_render(e84_theme_mgr_t *mgr, uint32_t *canvas, int32_t stride_px,
                         const e84_theme_frame_ctx_t *ctx, e84_dirty_list_t *dl) {
    e84_loaded_theme_t *lt;
    if (!mgr || mgr->count <= 0 || !canvas || !ctx || !dl) return;
    lt = &mgr->themes[mgr->active_idx];
    if (lt->plugin && lt->plugin->render) {
        lt->plugin->render(lt->state, &mgr->host_api, canvas, stride_px, ctx, dl);
    }
}

const e84_loaded_theme_t *f1_theme_mgr_active(const e84_theme_mgr_t *mgr) {
    if (!mgr || mgr->count <= 0) return NULL;
    return &mgr->themes[mgr->active_idx];
}

void f1_theme_mgr_shutdown(e84_theme_mgr_t *mgr) {
    if (!mgr) return;
    unload_all(mgr);
}
