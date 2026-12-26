#include "hal_cic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *g_fb = NULL;
static int32_t   g_w = 0, g_h = 0;
static uint32_t  g_dirty_cnt = 0;
static uint64_t  g_dirty_px  = 0;
static bool      g_layer_released = false;
static uint32_t  g_release_cnt = 0;
static uint32_t  g_resume_cnt  = 0;

bool cic_gfx_init(int32_t w, int32_t h) {
    if (w <= 0 || h <= 0) return false;
    free(g_fb);
    g_fb = (uint32_t *)calloc((size_t)w * (size_t)h, sizeof(uint32_t));
    if (!g_fb) return false;
    g_w = w; g_h = h;
    g_dirty_cnt = 0;
    g_dirty_px  = 0;
    g_layer_released = false;
    g_release_cnt = 0;
    g_resume_cnt  = 0;
    return true;
}

void cic_gfx_shutdown(void) {
    free(g_fb);
    g_fb = NULL;
    g_w = g_h = 0;
    g_dirty_cnt = 0;
    g_dirty_px  = 0;
    g_layer_released = false;
}

void cic_gfx_release_layer(void) {
    if (!g_layer_released) {
        g_layer_released = true;
        g_release_cnt++;
    }
}

void cic_gfx_resume_layer(void) {
    if (g_layer_released) {
        g_layer_released = false;
        g_resume_cnt++;
    }
}

bool cic_gfx_is_layer_released(void) { return g_layer_released; }
uint32_t cic_gfx_layer_release_count(void) { return g_release_cnt; }
uint32_t cic_gfx_layer_resume_count(void)  { return g_resume_cnt; }

void cic_gfx_begin_frame(void) { g_dirty_cnt = 0; g_dirty_px = 0; }
void cic_gfx_end_frame(void) {}

void cic_gfx_mark_dirty(cic_rect_t r) {
    if (g_layer_released || r.w <= 0 || r.h <= 0) return;
    g_dirty_cnt++;
    g_dirty_px += (uint64_t)r.w * (uint64_t)r.h;
}

void cic_gfx_put_pixel(int32_t x, int32_t y, uint32_t argb) {
    if (g_layer_released || !g_fb || x < 0 || y < 0 || x >= g_w || y >= g_h) return;
    g_fb[(size_t)y * (size_t)g_w + (size_t)x] = argb;
}

uint32_t cic_gfx_get_pixel(int32_t x, int32_t y) {
    if (!g_fb || x < 0 || y < 0 || x >= g_w || y >= g_h) return 0u;
    return g_fb[(size_t)y * (size_t)g_w + (size_t)x];
}

void cic_gfx_fill_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t argb) {
    int32_t x0, y0, x1, y1, iy, ix;
    if (g_layer_released || !g_fb || w <= 0 || h <= 0) return;
    x0 = x < 0 ? 0 : x; y0 = y < 0 ? 0 : y;
    x1 = (x + w > g_w) ? g_w : (x + w);
    y1 = (y + h > g_h) ? g_h : (y + h);
    for (iy = y0; iy < y1; iy++) {
        uint32_t *row = g_fb + (size_t)iy * (size_t)g_w;
        for (ix = x0; ix < x1; ix++) row[ix] = argb;
    }
}

void cic_gfx_fill_round_rect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rad, uint32_t argb) {
    int32_t iy, ix;
    if (g_layer_released || !g_fb || w <= 0 || h <= 0) return;
    if (rad <= 0) { cic_gfx_fill_rect(x, y, w, h, argb); return; }
    if (rad * 2 > w) rad = w / 2;
    if (rad * 2 > h) rad = h / 2;
    for (iy = 0; iy < h; iy++) {
        for (ix = 0; ix < w; ix++) {
            bool in = true;
            int32_t dx = 0, dy = 0;
            if (ix < rad && iy < rad) { dx = rad - ix; dy = rad - iy; in = (dx*dx + dy*dy <= rad*rad); }
            else if (ix >= w - rad && iy < rad) { dx = ix - (w - rad - 1); dy = rad - iy; in = (dx*dx + dy*dy <= rad*rad); }
            else if (ix < rad && iy >= h - rad) { dx = rad - ix; dy = iy - (h - rad - 1); in = (dx*dx + dy*dy <= rad*rad); }
            else if (ix >= w - rad && iy >= h - rad) { dx = ix - (w - rad - 1); dy = iy - (h - rad - 1); in = (dx*dx + dy*dy <= rad*rad); }
            if (in) cic_gfx_put_pixel(x + ix, y + iy, argb);
        }
    }
}

void cic_gfx_draw_rect_border(int32_t x, int32_t y, int32_t w, int32_t h, int32_t t, uint32_t argb) {
    if (t <= 0) t = 1;
    cic_gfx_fill_rect(x, y, w, t, argb);
    cic_gfx_fill_rect(x, y + h - t, w, t, argb);
    cic_gfx_fill_rect(x, y, t, h, argb);
    cic_gfx_fill_rect(x + w - t, y, t, h, argb);
}

void cic_gfx_draw_rect_dashed(int32_t x, int32_t y, int32_t w, int32_t h, int32_t dash, uint32_t argb) {
    int32_t i;
    if (dash <= 0) dash = 4;
    for (i = 0; i < w; i++) if ((i / dash) % 2 == 0) {
        cic_gfx_put_pixel(x + i, y, argb);
        cic_gfx_put_pixel(x + i, y + h - 1, argb);
    }
    for (i = 0; i < h; i++) if ((i / dash) % 2 == 0) {
        cic_gfx_put_pixel(x, y + i, argb);
        cic_gfx_put_pixel(x + w - 1, y + i, argb);
    }
}

void cic_gfx_draw_circle_outline(int32_t cx, int32_t cy, int32_t r, uint32_t argb) {
    int32_t dy, dx;
    int32_t r2_out = r * r;
    int32_t r2_in  = (r - 1) * (r - 1);
    for (dy = -r; dy <= r; dy++) {
        for (dx = -r; dx <= r; dx++) {
            int32_t d2 = dx * dx + dy * dy;
            if (d2 <= r2_out && d2 >= r2_in) cic_gfx_put_pixel(cx + dx, cy + dy, argb);
        }
    }
}

void cic_gfx_fill_circle(int32_t cx, int32_t cy, int32_t r, uint32_t argb) {
    int32_t dy, dx;
    int32_t r2 = r * r;
    for (dy = -r; dy <= r; dy++) {
        for (dx = -r; dx <= r; dx++) {
            if (dx * dx + dy * dy <= r2) cic_gfx_put_pixel(cx + dx, cy + dy, argb);
        }
    }
}

uint32_t cic_gfx_dirty_count(void)  { return g_dirty_cnt; }
uint64_t cic_gfx_dirty_pixels(void) { return g_dirty_px; }

bool cic_gfx_save_ppm(const char *path) {
    FILE *fp;
    int32_t y, x;
    if (!g_fb || !path) return false;
    fp = fopen(path, "wb");
    if (!fp) return false;
    fprintf(fp, "P6\n%d %d\n255\n", g_w, g_h);
    for (y = 0; y < g_h; y++) {
        const uint32_t *row = g_fb + (size_t)y * (size_t)g_w;
        for (x = 0; x < g_w; x++) {
            uint8_t rgb[3] = {
                (uint8_t)((row[x] >> 16) & 0xFFu),
                (uint8_t)((row[x] >>  8) & 0xFFu),
                (uint8_t)((row[x]      ) & 0xFFu)
            };
            fwrite(rgb, 1, 3, fp);
        }
    }
    fclose(fp);
    return true;
}
