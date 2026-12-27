#include "e84_ioc_input.h"
#include "e84_qnx_owner.h"
#include "e84_shm_telemetry.h"
#include "f1_host_gfx.h"
#include "qnx_backend.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <sys/neutrino.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifndef E84_INSTALL_TAG
#define E84_INSTALL_TAG "/fs/usb0/E84-INSTALL.TAG"
#endif
#ifndef E84_MENU_IOC
#define E84_MENU_IOC "/dev/ipc/ioc/ch4"
#endif
#ifndef E84_MENU_SHM
#define E84_MENU_SHM E84_DEFAULT_SHM_PATH
#endif

enum { CLOSED, INSTALL = 10, ROLLBACK = 11 };
enum { PARK_FRESH_MS = 1500, PDC_FRESH_MS = 3500, MENU_MS = 45000 };

static volatile sig_atomic_t stopped;

static void stop(int sig) {
    (void)sig;
    stopped = 1;
}

static uint64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (unsigned)ts.tv_nsec / 1000000u;
}

static bool recent(uint64_t sample, uint64_t now) {
    return sample != 0 && sample <= now && now - sample <= PARK_FRESH_MS;
}

static bool parked(e84_shm_chan_t *channel) {
    e84_telemetry_read_t read;
    if (!e84_shm_read(channel, &read)) return false;
    uint64_t now = now_ms();
    return read.source_tag == E84_SRC_REAL_KCAN && read.bus_mode == BUS_MODE_PASSIVE_KCAN &&
        read.backend_pid > 1 && kill((pid_t)read.backend_pid, 0) == 0 &&
        e84_shm_is_fresh(&read, (uint32_t)now, PARK_FRESH_MS) &&
        read.snap.gear_valid && read.snap.gear_mode == GEAR_P && !read.snap.reverse_latched &&
        read.snap.speed_valid && read.snap.speed_kmh == 0 &&
        (read.safety_flags & E84_SAFETY_EXACT_ZERO_SPEED) != 0 &&
        recent(read.snap.gear_updated_ms, now) && recent(read.snap.speed_updated_ms, now);
}

static bool same_stick(const struct stat *original) {
    struct stat current;
    return !stopped && lstat(E84_INSTALL_TAG, &current) == 0 && S_ISREG(current.st_mode) &&
        current.st_dev == original->st_dev && current.st_ino == original->st_ino;
}

typedef struct {
    unsigned turns, pushes;
    int direction;
    bool back;
} keys_t;

static void collect(void *context, idrive_ev_t event) {
    keys_t *keys = context;
    if (event == IDRIVE_BACK) keys->back = true;
    if (event == IDRIVE_PUSH) ++keys->pushes;
    if (event == IDRIVE_CW || event == IDRIVE_CCW) {
        ++keys->turns;
        keys->direction = event == IDRIVE_CW ? 1 : -1;
    }
}

static void bound_ioc(void) {
    const uint64_t timeout = 10000000ULL;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY, NULL, &timeout, NULL);
}

static bool drain(int fd, e84_ioc_input_t *input, keys_t *keys) {
    for (int i = 0; i < 8; ++i) {
        fd_set readable;
        FD_ZERO(&readable);
        FD_SET(fd, &readable);
        struct timeval timeout = {0, 0};
        int ready = select(fd + 1, &readable, NULL, NULL, &timeout);
        if (ready == 0) return true;
        if (ready < 0) return false;

        uint8_t data[4096];
        bound_ioc();
        ssize_t size = read(fd, data, sizeof(data));
        if (size < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return true;
        bool parking = false;
        if (size <= 0 || !e84_ioc_input_read(input, data, (size_t)size, (uint32_t)now_ms(),
                &parking, collect, keys) || parking || keys->back) return false;
    }
    /* A backlog may hide a more recent parking or BACK event. */
    return false;
}

static bool pdc_clear(const e84_ioc_input_t *input) {
    return (input->pdc == E84_PDC_OFF || input->pdc == E84_PDC_LAMP_ONLY) &&
        (uint32_t)((uint32_t)now_ms() - input->pdc_ms) <= PDC_FRESH_MS;
}

static bool draw(CfLmgr *view, const e84_host_api_t *gfx, unsigned selected, unsigned pending) {
    static const char *const choices[] = {"Close", "Install dashboard", "Roll back dashboard"};
    unsigned stride_bytes;
    uint32_t *canvas = (uint32_t *)cf_lmgr_canvas(view, &stride_bytes);
    if (!canvas) return false;
    int stride = (int)(stride_bytes / sizeof(*canvas));
    gfx->fill_rect(canvas, stride, 0, 0, E84_GFX_W, E84_GFX_H, E84_HEX(0x09111B));
    gfx->text_left(canvas, stride, 168, 84, E84_FONT_42I, "BMW E84 / Dashboard USB", E84_HEX(0xFFFFFF));
    gfx->text_left(canvas, stride, 168, 134, E84_FONT_24B,
                   pending ? choices[pending] : "Parked vehicle only", E84_HEX(0xAFC7E1));
    unsigned rows = pending ? 2 : 3;
    for (unsigned row = 0; row < rows; ++row) {
        int y = 180 + (int)row * 64;
        const char *label = pending ? (row == 0 ? "Cancel" : "Confirm") : choices[row];
        gfx->fill_rect(canvas, stride, 168, y, 944, 52,
                       selected == row ? E84_HEX(0x245E93) : E84_HEX(0x142333));
        gfx->text_left(canvas, stride, 194, y + 26, E84_FONT_30B, label, E84_HEX(0xFFFFFF));
    }
    gfx->text_left(canvas, stride, 168, 403, E84_FONT_24B,
                   "Turn to select  /  Press to choose  /  BACK exits", E84_HEX(0xAFC7E1));
    return cf_lmgr_commit(view, 0, 0, E84_GFX_W, E84_GFX_H) == 0;
}

static int menu(int fd, e84_shm_chan_t *channel, const struct stat *stick, CfLmgr *view,
                e84_ioc_input_t *input) {
    e84_host_api_t gfx;
    f1_host_gfx_init(&gfx, NULL);
    const uint64_t start = now_ms();
    unsigned selected = 0, pending = 0;
    bool displayed = false, redraw = true;
    while (same_stick(stick) && parked(channel)) {
        uint64_t elapsed = now_ms() - start;
        if (elapsed >= MENU_MS) break;
        keys_t keys = {0};
        if (!drain(fd, input, &keys)) break;
        if (!pdc_clear(input)) {
            if (displayed || elapsed >= PDC_FRESH_MS) break;
        } else if (!same_stick(stick) || !parked(channel)) {
            break;
        } else if (redraw) {
            /* Discard input queued before this selection screen was drawn. */
            if (!draw(view, &gfx, selected, pending)) break;
            displayed = true;
            redraw = false;
        } else if (keys.turns == 1 && keys.pushes == 0) {
            int next = (int)selected + keys.direction;
            if (next >= 0 && next < (pending ? 2 : 3)) {
                selected = (unsigned)next;
                redraw = true;
            }
        } else if (keys.pushes == 1 && keys.turns == 0) {
            if (selected == 0) break;
            if (pending) return pending == 1 ? INSTALL : ROLLBACK;
            pending = selected;
            selected = 0;
            redraw = true;
        }
        const struct timespec pause = {0, 20000000L};
        nanosleep(&pause, NULL);
    }
    return CLOSED;
}

int main(void) {
    struct stat stick;
    e84_shm_chan_t channel;
    if (lstat(E84_INSTALL_TAG, &stick) != 0 || !S_ISREG(stick.st_mode) ||
        !e84_shm_open_reader(&channel, E84_MENU_SHM)) return CLOSED;

    signal(SIGHUP, stop);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    struct _name_attach *owner = NULL;
    if (parked(&channel)) owner = name_attach(NULL, E84_UI_OWNER_NAME, 0);
    if (!owner) {
        fprintf(stderr, "[E84 USB menu] Park status unavailable or display already owned.\n");
        e84_shm_close(&channel);
        return CLOSED;
    }

    int result = CLOSED;
    e84_ioc_input_t input = {0};
    bound_ioc();
    int fd = open(E84_MENU_IOC, O_RDONLY | O_NONBLOCK);
    if (fd < 0) perror("[E84 USB menu] Cannot open iDrive input");
    if (fd >= 0 && fd < FD_SETSIZE && same_stick(&stick) && parked(&channel)) {
        CfQnxGfx qnx;
        CfLmgr view;
        int w = 0, h = 0;
        if (cf_qnx_gfx_init(&qnx, &w, &h) == 0) {
            if (w == E84_GFX_W && h == E84_GFX_H &&
                cf_lmgr_open(&view, &cf_qnx_lmgr_ops, &qnx, w, h) == 0) {
                result = menu(fd, &channel, &stick, &view, &input);
                if (cf_lmgr_close(&view) != 0) result = CLOSED;
            } else {
                fprintf(stderr, "[E84 USB menu] Cannot open display view (%dx%d).\n", w, h);
            }
            cf_qnx_gfx_finish(&qnx);
        } else {
            fprintf(stderr, "[E84 USB menu] Graphics initialization failed.\n");
        }
        if (result != CLOSED) {
            keys_t keys = {0};
            if (!drain(fd, &input, &keys) || !pdc_clear(&input) ||
                !same_stick(&stick) || !parked(&channel)) result = CLOSED;
        }
    }
    if (fd >= 0) close(fd);
    name_detach(owner, 0);
    e84_shm_close(&channel);
    printf("[E84 USB menu] Result=%d\n", result);
    return result;
}
