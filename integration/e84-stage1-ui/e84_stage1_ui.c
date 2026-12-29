/*
 * Stage 1 minimal display smoke test for BMW E84 CIC HIGH (QNX 6.3.2 / SH-4A).
 *
 * Scope:
 *   - Draws ONE live metric (FRAMES counter) on Carmine via layermanager.
 *   - Read-only: zero NOR writes, zero HDD writes, zero IOC/NDR reads, zero HMI restarts.
 *   - Bounded duration (default 10s, clamped 1..30s) with clean return to OEM HMI.
 *   - Optional -t <tag> exits immediately if the USB tag file disappears.
 */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>

#include "e84_qnx_owner.h"
#include "f1_host_gfx.h"
#include "qnx_backend.h"

static volatile sig_atomic_t g_stop = 0;

static void on_sig(int sig)
{
    (void)sig;
    g_stop = 1;
}

static uint64_t now_ms(void)
{
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0;
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static bool same_media(const char *tag, const struct stat *orig)
{
    if (!tag) return true;
    struct stat cur;
    return lstat(tag, &cur) == 0 && S_ISREG(cur.st_mode) &&
           cur.st_dev == orig->st_dev && cur.st_ino == orig->st_ino;
}

static int draw_stage1(CfLmgr *view, const e84_host_api_t *gfx,
                       unsigned long frames, uint64_t elapsed_ms, uint64_t duration_ms)
{
    unsigned stride_bytes = 0;
    uint32_t *canvas = (uint32_t *)cf_lmgr_canvas(view, &stride_bytes);
    if (!canvas || stride_bytes == 0) return -1;
    int stride = (int)(stride_bytes / sizeof(*canvas));

    /* Background and single-metric card within aftermarket-safe area. */
    gfx->fill_rect(canvas, stride, 0, 0, E84_GFX_W, E84_GFX_H, E84_HEX(0x09111B));
    gfx->fill_rect(canvas, stride, 72, 48, 1136, 384, E84_HEX(0x101C2C));
    gfx->fill_rect(canvas, stride, 72, 48, 1136, 4, E84_HEX(0x1E88E5));

    /* Header */
    gfx->text_left(canvas, stride, 112, 86, E84_FONT_24B,
                   "BMW E84 / STAGE 1 DISPLAY SMOKE TEST", E84_HEX(0xFFFFFF));

    char timer[48];
    unsigned long sec_e = (unsigned long)(elapsed_ms / 1000u);
    unsigned long sec_d = (unsigned long)(duration_ms / 1000u);
    snprintf(timer, sizeof(timer), "%lus / %lus", sec_e, sec_d);
    gfx->text_right(canvas, stride, 1168, 86, E84_FONT_24B, timer, E84_HEX(0xAFC7E1));

    /* Single live metric: FRAMES */
    gfx->text_left(canvas, stride, 112, 160, E84_FONT_16B, "LIVE METRIC: FRAMES", E84_HEX(0x7FA8D4));
    char num[32];
    snprintf(num, sizeof(num), "%lu", frames);
    gfx->text_left(canvas, stride, 112, 200, E84_FONT_96I, num, E84_HEX(0xFFFFFF));

    /* Progress bar */
    const int bar_x = 112, bar_y = 328, bar_w = 1056, bar_h = 18;
    gfx->fill_rect(canvas, stride, bar_x, bar_y, bar_w, bar_h, E84_HEX(0x1A2C42));
    int fill_w = 0;
    if (duration_ms > 0) {
        uint64_t clamped = elapsed_ms < duration_ms ? elapsed_ms : duration_ms;
        fill_w = (int)((clamped * (uint64_t)bar_w) / duration_ms);
    }
    if (fill_w > 0) {
        gfx->fill_rect(canvas, stride, bar_x, bar_y, fill_w, bar_h, E84_HEX(0x2BB673));
    }

    /* Footer */
    gfx->text_left(canvas, stride, 112, 372, E84_FONT_16B,
                   "READ-ONLY  |  NO NOR WRITE  |  AUTO-RETURN TO OEM HMI", E84_HEX(0xAFC7E1));

    return cf_lmgr_commit(view, 0, 0, E84_GFX_W, E84_GFX_H);
}

int main(int argc, char **argv)
{
    int duration_sec = 10;
    const char *tag = NULL;
    int opt;
    while ((opt = getopt(argc, argv, "d:t:")) != -1) {
        switch (opt) {
        case 'd': {
            char *end = NULL;
            long v = strtol(optarg, &end, 10);
            if (!end || *end != '\0' || v < 1 || v > 30) {
                fprintf(stderr, "STAGE1_ERROR invalid duration (1..30): %s\n", optarg);
                return 2;
            }
            duration_sec = (int)v;
            break;
        }
        case 't':
            tag = optarg;
            break;
        default:
            fprintf(stderr, "Usage: %s [-d seconds(1..30)] [-t tag_path]\n", argv[0]);
            return 2;
        }
    }
    if (optind != argc) {
        fprintf(stderr, "STAGE1_ERROR unexpected argument: %s\n", argv[optind]);
        return 2;
    }

    struct stat orig_tag;
    memset(&orig_tag, 0, sizeof(orig_tag));
    if (tag && (lstat(tag, &orig_tag) != 0 || !S_ISREG(orig_tag.st_mode))) {
        fprintf(stderr, "STAGE1_ERROR tag missing or not regular file: %s\n", tag);
        return 3;
    }

    signal(SIGHUP, on_sig);
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    struct utsname uts;
    if (uname(&uts) == 0) {
        fprintf(stdout, "STAGE1_START sys=%s rel=%s mach=%s dur=%ds\n",
                uts.sysname, uts.release, uts.machine, duration_sec);
    } else {
        fprintf(stdout, "STAGE1_START dur=%ds\n", duration_sec);
    }
    fflush(stdout);

    struct _name_attach *owner = name_attach(NULL, E84_UI_OWNER_NAME, 0);
    if (!owner) {
        fprintf(stderr, "STAGE1_ERROR name_attach busy (%s) errno=%d\n", E84_UI_OWNER_NAME, errno);
        return 5;
    }

    CfQnxGfx qnx;
    memset(&qnx, 0, sizeof(qnx));
    int w = 0, h = 0, rc = 0;
    int init_rc = cf_qnx_gfx_init(&qnx, &w, &h);
    fprintf(stdout, "STAGE1_GFX_INIT rc=%d w=%d h=%d window16=%d\n", init_rc, w, h, qnx.window16);
    fflush(stdout);
    if (init_rc != 0) {
        name_detach(owner, 0);
        return 10;
    }
    if (w != E84_GFX_W || h != E84_GFX_H) {
        fprintf(stderr, "STAGE1_ERROR unexpected resolution %dx%d (expected %dx%d)\n",
                w, h, E84_GFX_W, E84_GFX_H);
        cf_qnx_gfx_finish(&qnx);
        name_detach(owner, 0);
        return 11;
    }

    CfLmgr view;
    memset(&view, 0, sizeof(view));
    int open_rc = cf_lmgr_open(&view, &cf_qnx_lmgr_ops, &qnx, w, h);
    fprintf(stdout, "STAGE1_LMGR_OPEN rc=%d\n", open_rc);
    fflush(stdout);
    if (open_rc != 0) {
        cf_qnx_gfx_finish(&qnx);
        name_detach(owner, 0);
        return 12;
    }

    e84_host_api_t gfx;
    f1_host_gfx_init(&gfx, NULL);

    uint64_t t0 = now_ms();
    uint64_t duration_ms = (uint64_t)duration_sec * 1000u;
    unsigned long frames = 0;
    bool visible = false;
    const struct timespec pause = {0, 100000000L}; /* 10 Hz update */

    while (!g_stop && same_media(tag, &orig_tag)) {
        uint64_t elapsed = now_ms() - t0;
        if (elapsed >= duration_ms) break;
        ++frames;
        if (draw_stage1(&view, &gfx, frames, elapsed, duration_ms) != 0) {
            fprintf(stderr, "STAGE1_ERROR commit failed at frame=%lu\n", frames);
            rc = 13;
            break;
        }
        if (!visible) {
            fprintf(stdout, "STAGE1_VISIBLE frame=%lu elapsed_ms=%lu\n",
                    frames, (unsigned long)elapsed);
            fflush(stdout);
            visible = true;
        } else if ((frames % 20u) == 0u) {
            fprintf(stdout, "STAGE1_PROGRESS frame=%lu elapsed_ms=%lu\n",
                    frames, (unsigned long)elapsed);
            fflush(stdout);
        }
        nanosleep(&pause, NULL);
    }

    int close_rc = cf_lmgr_close(&view);
    cf_qnx_gfx_finish(&qnx);
    name_detach(owner, 0);

    uint64_t total_ms = now_ms() - t0;
    if (close_rc != 0 && rc == 0) rc = 14;
    if (rc == 0 && !g_stop && same_media(tag, &orig_tag)) {
        fprintf(stdout, "STAGE1_DONE frames=%lu elapsed_ms=%lu close_rc=%d rc=%d\n",
                frames, (unsigned long)total_ms, close_rc, rc);
    } else if (g_stop) {
        fprintf(stdout, "STAGE1_INTERRUPTED frames=%lu elapsed_ms=%lu close_rc=%d rc=%d\n",
                frames, (unsigned long)total_ms, close_rc, rc);
        if (rc == 0) rc = 130;
    } else if (!same_media(tag, &orig_tag)) {
        fprintf(stdout, "STAGE1_MEDIA_REMOVED frames=%lu elapsed_ms=%lu close_rc=%d rc=%d\n",
                frames, (unsigned long)total_ms, close_rc, rc);
        if (rc == 0) rc = 15;
    } else {
        fprintf(stdout, "STAGE1_EXIT frames=%lu elapsed_ms=%lu close_rc=%d rc=%d\n",
                frames, (unsigned long)total_ms, close_rc, rc);
    }
    fflush(stdout);
    return rc;
}
