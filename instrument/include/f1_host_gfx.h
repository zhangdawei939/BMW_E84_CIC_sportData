#ifndef E84_F1_HOST_GFX_H
#define E84_F1_HOST_GFX_H

#include <stdint.h>
#include <stdbool.h>
#include "f1_types.h"

/*
 * Host Graphics & AA Typography Service Table (Option A for L1-3).
 *
 * The frontend host (`e84_dash_ui`) owns ONE copy of the 9-face AA font atlas
 * (~199 KB) and all common vector/span/needle/widget primitives. Every theme
 * plugin `.so` stays tiny (~15-25 KB) and draws exclusively through this API.
 *
 * Native pixel format: BGRA8888 word on SH-4 LE / host LE = 0xRRGGBBFF.
 */
#define E84_GFX_W        CIC_SCREEN_W
#define E84_GFX_H        CIC_SCREEN_H
#define E84_SAFE_X       56
#define E84_SAFE_Y       32
#define E84_SAFE_W       1168
#define E84_SAFE_H       416
#define E84_MAX_DIRTY    64
#define E84_MAX_SPANS    4096
#define E84_MAX_SEGS     160
#define E84_NEEDLE_STEPS 240
#define E84_MAX_NPX      2048

/* Native LVGL 32-bit LE pixel format: 0xFFRRGGBB (zero conversion/copy to lv_canvas). */
#define E84_NAT(r, g, b) \
    (0xFF000000u | (((uint32_t)(r) & 0xFFu) << 16) | \
     (((uint32_t)(g) & 0xFFu) << 8) | ((uint32_t)(b) & 0xFFu))
#define E84_HEX(rgb) E84_NAT(((rgb) >> 16) & 0xFFu, ((rgb) >> 8) & 0xFFu, (rgb) & 0xFFu)

typedef enum {
    E84_FONT_96I = 0,
    E84_FONT_72I,
    E84_FONT_52I,
    E84_FONT_42I,
    E84_FONT_30B,
    E84_FONT_24B,
    E84_FONT_16B,
    E84_FONT_13B,
    E84_FONT_11B,
    E84_FONT_COUNT
} e84_font_id_t;

typedef struct {
    int32_t x, y, w, h;
} e84_rect_t;

typedef struct {
    e84_rect_t rects[E84_MAX_DIRTY];
    int32_t    count;
    uint64_t   drawn_px;
} e84_dirty_list_t;

typedef struct {
    int16_t y, x0, x1;
} e84_span_t;

typedef struct {
    int32_t s0, s1;
    int16_t bx, by, bw, bh;
} e84_seg_t;

/* Per-theme host-managed mutable scratch/cache state so multiple plugins stay cleanly isolated. */
typedef struct {
    uint32_t    bg[E84_GFX_W * E84_GFX_H];
    e84_span_t  spans[E84_MAX_SPANS];
    int32_t     span_n;
    e84_seg_t   segs[E84_MAX_SEGS];
    int32_t     seg_n;
    uint32_t    seg_col[E84_MAX_SEGS];
    int16_t     ncos[E84_NEEDLE_STEPS + 1];
    int16_t     nsin[E84_NEEDLE_STEPS + 1];
    uint32_t    np_off[E84_MAX_NPX];
    int32_t     np_n;
    e84_rect_t  np_box;
    int32_t     np_step;
    uint32_t    np_col;
    bool        primed;
    int32_t     rpm, speed, gear_key, torque, torque_peak, thr, brk, steer_x10;
    int32_t     g_lat_x100, g_lon_x100, g_tot_x100, g_max_x100;
    int32_t     clt, oil, iat;
    int32_t     shift_flash, red_state;
} e84_theme_buf_t;

typedef struct e84_host_api {
    uint32_t abi_version;
    uint32_t struct_size;

    /* Shared theme scratch buffer owned by host (zero 2.4MB malloc inside each .so!) */
    e84_theme_buf_t *buf;

    /* Typography (vertical-middle baseline matching Canvas 1:1) */
    int32_t (*text_w)(e84_font_id_t fid, const char *s);
    int32_t (*font_cap_h)(e84_font_id_t fid);
    void (*text_left)(uint32_t *fb, int32_t stride, int32_t x, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg_nat);
    void (*text_center)(uint32_t *fb, int32_t stride, int32_t cx, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg_nat);
    void (*text_right)(uint32_t *fb, int32_t stride, int32_t rx, int32_t cy, e84_font_id_t fid, const char *s, uint32_t fg_nat);

    /* Color & dirty rect helpers */
    uint32_t (*blend)(uint32_t dst, uint32_t fg, uint32_t alpha);
    uint32_t (*lerp_col)(uint32_t c0, uint32_t c1, double t);
    void (*dirty_push)(e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w, int32_t h);
    void (*fill_rect)(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t col);
    void (*fill_rect_a)(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t col, uint32_t a);
    void (*fill_rr)(uint32_t *buf, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h, int32_t r,
                    uint32_t fill_col, uint32_t fill_a, uint32_t stroke_col, uint32_t stroke_a, int32_t lw);
    void (*restore_box)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t x, int32_t y, int32_t w, int32_t h);
    void (*repaint_segs_in_box)(uint32_t *fb, int32_t stride, int32_t x, int32_t y, int32_t w, int32_t h);
    void (*reset_and_blit_bg)(uint32_t *canvas, int32_t stride);
    void (*reset_buf_state)(void);

    /* Static bake primitives (call inside theme->bake only) */
    void (*bg_backdrop)(uint32_t c_top, uint32_t c_bot, bool carbon);
    void (*bg_glow)(double cx, double cy, double r, uint32_t col, double max_alpha);
    void (*bg_radial_disc)(double cx, double cy, double r, uint32_t c_in, uint32_t c_mid, uint32_t c_out);
    void (*bg_metallic_bezel)(double cx, double cy, double r, double thick,
                              const double *pos, const uint32_t *cols, int32_t nstops);
    void (*bg_aa_line)(double x0, double y0, double x1, double y1, double half_w, uint32_t col, uint32_t alpha);
    void (*bg_aa_arc)(double cx, double cy, double r, double a0, double a1, double lw, uint32_t col, uint32_t alpha);
    void (*bg_glow_arc)(double cx, double cy, double r, double a0, double a1, double lw, uint32_t col);
    void (*bg_ticks)(double cx, double cy, double r_out, double a0, double a1,
                     int32_t major, int32_t sub, double red_frac, bool show_nums,
                     uint32_t text_col, uint32_t red_col, double label_inset);
    void (*bg_poly_fill)(const double *px, const double *py, int32_t n, uint32_t col);
    void (*bg_m_stripes)(double x, double y, double w, double h, double skew);
    void (*bg_oem_badge)(int32_t slot_idx, int32_t slot_total, const char *id_str,
                         const char *short_name, uint32_t accent, bool top_right);
    void (*bg_gplot)(int32_t cx, int32_t cy, int32_t r, uint32_t ring_col, uint32_t ring_a);

    /* Fast delta segment & needle helpers */
    int32_t (*bake_quad_seg)(const double px[4], const double py[4], uint32_t off_col, uint32_t off_a);
    void (*bake_arc_segs)(double cx, double cy, double r_in, double r_out,
                          double a0, double a1, int32_t n, double gap_rad, uint32_t off_col, uint32_t off_a);
    void (*update_seg)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl, int32_t idx, uint32_t col);
    void (*bake_needle_lut)(double a0, double a1);
    bool (*update_needle)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t cx, int32_t cy, int32_t r_in, int32_t r_out,
                          int32_t step, uint32_t col, uint32_t tip_col);

    /* Shared dynamic widgets */
    void (*fmt_gear)(const telemetry_snapshot_t *s, char out[4]);
    int32_t (*gear_key)(const telemetry_snapshot_t *s);
    uint32_t (*temp_col)(int32_t v, int32_t hot, int32_t warm, uint32_t norm);
    void (*render_gplot)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                         int32_t cx, int32_t cy, int32_t r,
                         const telemetry_snapshot_t *s, uint32_t accent);
    void (*render_pedals)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                          int32_t x, int32_t y, int32_t w,
                          const telemetry_snapshot_t *s, uint32_t thr_col, uint32_t brk_col, uint32_t lbl_col);
    void (*render_steer)(uint32_t *fb, int32_t stride, e84_dirty_list_t *dl,
                         int32_t x, int32_t y, int32_t w,
                         const telemetry_snapshot_t *s, uint32_t accent, uint32_t lbl_col);
    void (*commit_cache)(const telemetry_snapshot_t *s, uint32_t frame_seq, bool do_slow, bool is_gt3);
} e84_host_api_t;

void f1_host_gfx_init(e84_host_api_t *api, e84_theme_buf_t *buf);

#endif /* E84_F1_HOST_GFX_H */
