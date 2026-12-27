/* Parked-only temporary display for the passive capture. No vehicle device reads. */
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "e84_probe_display.h"
#include "e84_qnx_owner.h"
#include "f1_host_gfx.h"
#include "qnx_backend.h"

static volatile sig_atomic_t stopped;
static void stop(int sig) { (void)sig; stopped = 1; }

static uint64_t now_ms(void)
{
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t) != 0) return 0;
    return (uint64_t)t.tv_sec * 1000 + (uint64_t)t.tv_nsec / 1000000;
}

static bool same_media(const char *path, const struct stat *original)
{
    struct stat st;
    return !path || (lstat(path, &st) == 0 && S_ISREG(st.st_mode) &&
                     st.st_dev == original->st_dev && st.st_ino == original->st_ino);
}

static bool parked(e84_shm_chan_t *channel)
{
    e84_telemetry_read_t tr;
    if (!e84_shm_read(channel, &tr)) return false;
    return e84_probe_parked(&tr, now_ms()) && kill((pid_t)tr.backend_pid, 0) == 0;
}

static const char *result_title(const char *path)
{
    char line[32];
    FILE *file = fopen(path, "r");
    if (!file) return NULL;
    bool read = fgets(line, sizeof(line), file) != NULL;
    fclose(file);
    if (!read) return NULL;
    if (strcmp(line, "NDR_CAPTURED\n") == 0) return "NDR CAPTURE SAVED";
    if (strcmp(line, "NDR_PARTIAL\n") == 0) return "PARTIAL NDR CAPTURE SAVED";
    if (strcmp(line, "NDR_EMPTY\n") == 0) return "NO NDR SAMPLES - DIAGNOSTIC LOG SAVED";
    return NULL;
}

static int draw(CfLmgr *view, const e84_host_api_t *gfx, const char *progress,
                const char *title, const char *tag)
{
    unsigned bytes = 0;
    uint32_t *canvas = (uint32_t *)cf_lmgr_canvas(view, &bytes);
    if (!canvas || bytes == 0) return -1;
    int stride = (int)(bytes / sizeof(*canvas));
    unsigned long elapsed = 0, duration = 0;
    FILE *file = fopen(progress, "r");
    if (file) {
        char line[160];
        while (fgets(line, sizeof(line), file)) {
            if (sscanf(line, "elapsed_ms=%lu", &elapsed) == 1) continue;
            (void)sscanf(line, "duration_ms=%lu", &duration);
        }
        fclose(file);
    }
    char timer[80];
    snprintf(timer, sizeof(timer), "%lus / %lus", elapsed / 1000, duration / 1000);
    gfx->fill_rect(canvas, stride, 0, 0, E84_GFX_W, E84_GFX_H, E84_HEX(0x09111B));
    gfx->fill_rect(canvas, stride, 72, 118, 1136, 150, E84_HEX(0x101C2C));
    gfx->text_left(canvas, stride, 72, 50, E84_FONT_24B, "BMW E84 / PASSIVE NDR CAPTURE", E84_HEX(0xFFFFFF));
    gfx->text_right(canvas, stride, 1208, 50, E84_FONT_24B, timer, E84_HEX(0xAFC7E1));
    gfx->text_left(canvas, stride, 102, 163, E84_FONT_24B,
                   title ? title : "STAY IN P WITH PARKING BRAKE ON", E84_HEX(0xFFFFFF));
    gfx->text_left(canvas, stride, 102, 208, E84_FONT_16B,
                   title ? (tag ? "Safe to unplug this USB." : "Check STATUS.TXT and NDR.LOG.") :
                           "Keep the USB connected until the logs have been saved.", E84_HEX(0xAFC7E1));
    return cf_lmgr_commit(view, 0, 0, E84_GFX_W, E84_GFX_H);
}

int main(int argc, char **argv)
{
    const char *progress = NULL, *result = NULL, *tag = NULL;
    int opt;
    while ((opt = getopt(argc, argv, "s:f:t:")) != -1) {
        switch (opt) {
        case 's': progress = optarg; break;
        case 'f': result = optarg; break;
        case 't': tag = optarg; break;
        default: return 2;
        }
    }
    if (!progress || !result || optind != argc) return 2;
    struct stat media;
    if (tag && (lstat(tag, &media) != 0 || !S_ISREG(media.st_mode))) return 0;
    signal(SIGHUP, stop);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);

    e84_shm_chan_t channel;
    if (!e84_shm_open_reader(&channel, E84_DEFAULT_SHM_PATH)) return 0;
    struct _name_attach *owner = parked(&channel) ? name_attach(NULL, E84_UI_OWNER_NAME, 0) : NULL;
    if (!owner) { e84_shm_close(&channel); return 0; }

    CfQnxGfx qnx;
    int w = 0, h = 0, rc = 0;
    if (cf_qnx_gfx_init(&qnx, &w, &h) == 0) {
        CfLmgr view;
        if (w == E84_GFX_W && h == E84_GFX_H && !stopped && same_media(tag, &media) &&
            parked(&channel) && cf_lmgr_open(&view, &cf_qnx_lmgr_ops, &qnx, w, h) == 0) {
            e84_host_api_t gfx;
            f1_host_gfx_init(&gfx, NULL);
            const struct timespec pause = {0, 100000000L};
            uint64_t completed_ms = 0;
            bool visible = false;
            /* A yield ends this guide. It never resumes automatically. */
            while (!stopped && same_media(tag, &media) && parked(&channel)) {
                const char *title = result_title(result);
                if (draw(&view, &gfx, progress, title, tag) != 0) { rc = 1; break; }
                if (!visible) {
                    fprintf(stderr, "E84 probe guide visible\n");
                    visible = true;
                }
                if (title && completed_ms == 0) {
                    completed_ms = now_ms();
                    fprintf(stderr, "E84 probe guide result: %s\n", title);
                }
                if (completed_ms && now_ms() - completed_ms >= 5000) break;
                nanosleep(&pause, NULL);
            }
            if (cf_lmgr_close(&view) != 0) rc = 1;
            fprintf(stderr, "E84 probe guide closed rc=%d\n", rc);
        }
        cf_qnx_gfx_finish(&qnx);
    }
    name_detach(owner, 0);
    e84_shm_close(&channel);
    return rc;
}
