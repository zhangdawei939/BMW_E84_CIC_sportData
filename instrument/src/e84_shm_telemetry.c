#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "e84_shm_telemetry.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#ifdef __QNXNTO__
#include "e84_qnx_owner.h"
#else
#include <sys/file.h>
#endif

uint64_t e84_mono_ms(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0;
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)(ts.tv_nsec / 1000000L);
}

uint32_t e84_mono_ms_lo(void) {
    return (uint32_t)e84_mono_ms();
}

bool e84_shm_is_fresh(const e84_telemetry_read_t *tr, uint32_t now_ms, uint32_t timeout_ms) {
    return tr->seq != 0u && (uint32_t)(now_ms - tr->heartbeat_ms_lo) <= timeout_ms;
}

bool e84_deployment_stopped(const char *disabled_flag, const char *config_path) {
    return disabled_flag && (access(disabled_flag, F_OK) == 0 || access(config_path, R_OK) != 0);
}

static bool reject_symlink_and_open(const char *path, int flags, mode_t mode, int *out_fd) {
    struct stat st;
    int fd;
    if (!path || !path[0] || !out_fd) return false;
    if (lstat(path, &st) == 0 && S_ISLNK(st.st_mode)) return false;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    fd = open(path, flags, mode);
    if (fd < 0) return false;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd);
        return false;
    }
    *out_fd = fd;
    return true;
}

bool e84_shm_create_writer(e84_shm_chan_t *ch, const char *path, uint32_t source_tag) {
    int fd = -1;
    void *map;
    e84_shm_telemetry_t *p;
    if (!ch || !path) return false;
    memset(ch, 0, sizeof(*ch));
    ch->fd = -1;

#ifdef __QNXNTO__
    /* procnto's /dev/shmem does not support the filesystem operations used by regular files. */
    char name[128];
    const char *base = strrchr(path, '/');
    int len = snprintf(name, sizeof(name), "e84-writer-%s", base ? base + 1 : path);
    if (len < 0 || (size_t)len >= sizeof(name)) goto fail;
    ch->writer_lock = name_attach(NULL, name, 0);
    if (!ch->writer_lock) goto fail;
#endif
    if (!reject_symlink_and_open(path, O_RDWR | O_CREAT, 0644, &fd)) goto fail;
    ch->fd = fd;
#ifndef __QNXNTO__
    if (flock(fd, LOCK_EX | LOCK_NB) == -1) goto fail;
#endif
    if (ftruncate(fd, (off_t)sizeof(e84_shm_telemetry_t)) != 0) goto fail;
    map = mmap(NULL, sizeof(e84_shm_telemetry_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) goto fail;
    p = (e84_shm_telemetry_t *)map;
    /* Keep existing readers out until the new writer publishes its first complete snapshot. */
    ch->last_seq = __atomic_load_n(&p->seq, __ATOMIC_RELAXED) & ~1u;
    __atomic_store_n(&p->seq, ch->last_seq + 1u, __ATOMIC_RELEASE);
    __atomic_thread_fence(__ATOMIC_RELEASE);
    p->abi_version = E84_SHM_ABI_VERSION;
    p->struct_size = (uint32_t)sizeof(e84_shm_telemetry_t);
    p->backend_pid = (uint32_t)getpid();
    p->source_tag  = source_tag;
    p->magic       = E84_SHM_MAGIC;

    ch->ptr = p;
    ch->is_writer = true;
    return true;
fail:
    e84_shm_close(ch);
    return false;
}

static void publish(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                    uint32_t now_ms_lo, uint32_t bus_mode, const uint32_t *source_tag,
                    uint32_t kcan_rx, uint32_t uds_ok, uint32_t uds_err, uint32_t uds_blocked,
                    uint32_t safety_flags) {
    e84_shm_telemetry_t *p;
    uint32_t s;
    if (!ch || !ch->is_writer || !ch->ptr || !snap) return;
    p = ch->ptr;
    s = ch->last_seq;
    /* Mark odd = write in progress */
    __atomic_store_n(&p->seq, (s + 1u) | 1u, __ATOMIC_RELEASE);
    __atomic_thread_fence(__ATOMIC_RELEASE);

    p->heartbeat_ms_lo = now_ms_lo;
    if (source_tag) p->source_tag = *source_tag;
    p->bus_mode        = bus_mode;
    p->kcan_rx_lo      = kcan_rx;
    p->uds_ok_lo       = uds_ok;
    p->uds_err_lo      = uds_err;
    p->uds_blocked_lo  = uds_blocked;
    p->safety_flags    = p->source_tag == E84_SRC_REAL_KCAN ? safety_flags : 0u;
    p->snap            = *snap;

    /* Mark even = coherent snapshot ready */
    __atomic_thread_fence(__ATOMIC_RELEASE);
    ch->last_seq = (s == UINT32_MAX - 1u) ? 2u : s + 2u;
    __atomic_store_n(&p->seq, ch->last_seq, __ATOMIC_RELEASE);
}

void e84_shm_publish(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                     uint32_t now_ms_lo, uint32_t bus_mode,
                     uint32_t kcan_rx, uint32_t uds_ok, uint32_t uds_err, uint32_t uds_blocked,
                     uint32_t safety_flags) {
    publish(ch, snap, now_ms_lo, bus_mode, NULL, kcan_rx, uds_ok, uds_err, uds_blocked, safety_flags);
}

void e84_shm_publish_source(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                            uint32_t now_ms_lo, uint32_t bus_mode, uint32_t source_tag) {
    publish(ch, snap, now_ms_lo, bus_mode, &source_tag, 0, 0, 0, 0, 0);
}

bool e84_shm_open_reader(e84_shm_chan_t *ch, const char *path) {
    int fd = -1;
    struct stat st;
    void *map;
    const e84_shm_telemetry_t *p;
    if (!ch || !path) return false;
    memset(ch, 0, sizeof(*ch));
    ch->fd = -1;

    if (!reject_symlink_and_open(path, O_RDONLY, 0, &fd)) return false;
    if (fstat(fd, &st) != 0 || (size_t)st.st_size < sizeof(e84_shm_telemetry_t)) {
        close(fd);
        return false;
    }
    map = mmap(NULL, sizeof(e84_shm_telemetry_t), PROT_READ, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        close(fd);
        return false;
    }
    p = (const e84_shm_telemetry_t *)map;
    if (p->magic != E84_SHM_MAGIC ||
        p->abi_version != E84_SHM_ABI_VERSION ||
        p->struct_size != (uint32_t)sizeof(e84_shm_telemetry_t)) {
        munmap(map, sizeof(e84_shm_telemetry_t));
        close(fd);
        return false;
    }
    ch->fd = fd;
    ch->ptr = (e84_shm_telemetry_t *)map;
    ch->is_writer = false;
    ch->last_seq = 0u;
    return true;
}

bool e84_shm_read(const e84_shm_chan_t *ch, e84_telemetry_read_t *out) {
    const e84_shm_telemetry_t *p;
    int tries;
    if (!ch || !ch->ptr || !out) return false;
    p = ch->ptr;
    if (p->magic != E84_SHM_MAGIC ||
        p->abi_version != E84_SHM_ABI_VERSION ||
        p->struct_size != (uint32_t)sizeof(e84_shm_telemetry_t)) {
        return false;
    }
    for (tries = 0; tries < 8; ++tries) {
        e84_telemetry_read_t sample;
        uint32_t s1 = __atomic_load_n(&p->seq, __ATOMIC_ACQUIRE);
        if (s1 == 0u || (s1 & 1u)) continue;
        __atomic_thread_fence(__ATOMIC_ACQUIRE);

        sample.seq             = s1;
        sample.backend_pid     = p->backend_pid;
        sample.heartbeat_ms_lo = p->heartbeat_ms_lo;
        sample.source_tag      = p->source_tag;
        sample.bus_mode        = p->bus_mode;
        sample.kcan_rx_lo      = p->kcan_rx_lo;
        sample.uds_ok_lo       = p->uds_ok_lo;
        sample.uds_err_lo      = p->uds_err_lo;
        sample.uds_blocked_lo  = p->uds_blocked_lo;
        sample.safety_flags    = p->safety_flags;
        sample.snap            = p->snap;

        __atomic_thread_fence(__ATOMIC_ACQUIRE);
        if (__atomic_load_n(&p->seq, __ATOMIC_ACQUIRE) == s1) {
            *out = sample;
            return true;
        }
    }
    return false;
}

void e84_shm_close(e84_shm_chan_t *ch) {
    if (!ch) return;
    if (ch->ptr) {
        munmap(ch->ptr, sizeof(e84_shm_telemetry_t));
        ch->ptr = NULL;
    }
    if (ch->fd >= 0) {
        close(ch->fd);
        ch->fd = -1;
    }
#ifdef __QNXNTO__
    if (ch->writer_lock) {
        name_detach(ch->writer_lock, 0);
        ch->writer_lock = NULL;
    }
#endif
    ch->is_writer = false;
}

bool e84_ctrl_create_owner(e84_ctrl_chan_t *ch, const char *path) {
    int fd = -1;
    void *map;
    e84_shm_ctrl_t *p;
    if (!ch || !path) return false;
    memset(ch, 0, sizeof(*ch));
    ch->fd = -1;

    if (!reject_symlink_and_open(path, O_RDWR | O_CREAT, 0644, &fd)) return false;
    if (ftruncate(fd, (off_t)sizeof(e84_shm_ctrl_t)) != 0) {
        close(fd);
        return false;
    }
    map = mmap(NULL, sizeof(e84_shm_ctrl_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        close(fd);
        return false;
    }
    p = (e84_shm_ctrl_t *)map;
    memset(p, 0, sizeof(*p));
    p->magic       = E84_SHM_CTRL_MAGIC;
    p->abi_version = E84_SHM_ABI_VERSION;
    p->struct_size = (uint32_t)sizeof(e84_shm_ctrl_t);

    ch->fd = fd;
    ch->ptr = p;
    ch->is_owner = true;
    return true;
}

bool e84_ctrl_open_client(e84_ctrl_chan_t *ch, const char *path) {
    int fd = -1;
    struct stat st;
    void *map;
    const e84_shm_ctrl_t *p;
    if (!ch || !path) return false;
    memset(ch, 0, sizeof(*ch));
    ch->fd = -1;

    if (!reject_symlink_and_open(path, O_RDWR, 0, &fd)) return false;
    if (fstat(fd, &st) != 0 || (size_t)st.st_size < sizeof(e84_shm_ctrl_t)) {
        close(fd);
        return false;
    }
    map = mmap(NULL, sizeof(e84_shm_ctrl_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        close(fd);
        return false;
    }
    p = (const e84_shm_ctrl_t *)map;
    if (p->magic != E84_SHM_CTRL_MAGIC ||
        p->abi_version != E84_SHM_ABI_VERSION ||
        p->struct_size != (uint32_t)sizeof(e84_shm_ctrl_t)) {
        munmap(map, sizeof(e84_shm_ctrl_t));
        close(fd);
        return false;
    }
    ch->fd = fd;
    ch->ptr = (e84_shm_ctrl_t *)map;
    ch->is_owner = false;
    return true;
}

bool e84_ctrl_poll(e84_ctrl_chan_t *ch, bool *out_gmax_reset,
                   bool *out_bus_mode_req, bus_mode_t *out_bus_mode) {
    bool any = false;
    uint32_t gs, bs;
    if (out_gmax_reset) *out_gmax_reset = false;
    if (out_bus_mode_req) *out_bus_mode_req = false;
    if (!ch || !ch->is_owner || !ch->ptr) return false;

    gs = __atomic_load_n(&ch->ptr->gmax_reset_seq, __ATOMIC_ACQUIRE);
    if (gs != ch->seen_gmax_seq) {
        ch->seen_gmax_seq = gs;
        if (out_gmax_reset) *out_gmax_reset = true;
        any = true;
    }
    bs = __atomic_load_n(&ch->ptr->bus_mode_req_seq, __ATOMIC_ACQUIRE);
    if (bs != ch->seen_bus_seq) {
        uint32_t raw_mode = __atomic_load_n(&ch->ptr->bus_mode_req_val, __ATOMIC_ACQUIRE);
        ch->seen_bus_seq = bs;
        if (out_bus_mode_req) *out_bus_mode_req = true;
        if (out_bus_mode) {
            *out_bus_mode = (raw_mode == (uint32_t)BUS_MODE_HYBRID_UDS)
                            ? BUS_MODE_HYBRID_UDS : BUS_MODE_PASSIVE_KCAN;
        }
        any = true;
    }
    return any;
}

void e84_ctrl_request_gmax_reset(e84_ctrl_chan_t *ch) {
    if (!ch || !ch->ptr) return;
    (void)__atomic_add_fetch(&ch->ptr->gmax_reset_seq, 1u, __ATOMIC_ACQ_REL);
}

void e84_ctrl_request_bus_mode(e84_ctrl_chan_t *ch, bus_mode_t mode) {
    uint32_t safe = (mode == BUS_MODE_HYBRID_UDS)
                    ? (uint32_t)BUS_MODE_HYBRID_UDS
                    : (uint32_t)BUS_MODE_PASSIVE_KCAN;
    if (!ch || !ch->ptr) return;
    __atomic_store_n(&ch->ptr->bus_mode_req_val, safe, __ATOMIC_RELEASE);
    (void)__atomic_add_fetch(&ch->ptr->bus_mode_req_seq, 1u, __ATOMIC_ACQ_REL);
}

void e84_ctrl_close(e84_ctrl_chan_t *ch) {
    if (!ch) return;
    if (ch->ptr) {
        munmap(ch->ptr, sizeof(e84_shm_ctrl_t));
        ch->ptr = NULL;
    }
    if (ch->fd >= 0) {
        close(ch->fd);
        ch->fd = -1;
    }
    ch->is_owner = false;
}
