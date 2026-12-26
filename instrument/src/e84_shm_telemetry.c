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
#include <unistd.h>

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

    if (!reject_symlink_and_open(path, O_RDWR | O_CREAT, 0644, &fd)) return false;
    if (ftruncate(fd, (off_t)sizeof(e84_shm_telemetry_t)) != 0) {
        close(fd);
        return false;
    }
    map = mmap(NULL, sizeof(e84_shm_telemetry_t), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        close(fd);
        return false;
    }
    p = (e84_shm_telemetry_t *)map;
    memset(p, 0, sizeof(*p));
    p->magic       = E84_SHM_MAGIC;
    p->abi_version = E84_SHM_ABI_VERSION;
    p->struct_size = (uint32_t)sizeof(e84_shm_telemetry_t);
    p->backend_pid = (uint32_t)getpid();
    p->source_tag  = source_tag;
    __atomic_store_n(&p->seq, 0u, __ATOMIC_RELEASE);

    ch->fd = fd;
    ch->ptr = p;
    ch->is_writer = true;
    ch->last_seq = 0u;
    return true;
}

void e84_shm_publish(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                     uint32_t now_ms_lo, uint32_t bus_mode,
                     uint32_t kcan_rx, uint32_t uds_ok,
                     uint32_t uds_err, uint32_t uds_blocked) {
    e84_shm_telemetry_t *p;
    uint32_t s;
    if (!ch || !ch->is_writer || !ch->ptr || !snap) return;
    p = ch->ptr;
    s = __atomic_load_n(&p->seq, __ATOMIC_RELAXED);
    /* Mark odd = write in progress */
    __atomic_store_n(&p->seq, (s + 1u) | 1u, __ATOMIC_RELEASE);
    __atomic_thread_fence(__ATOMIC_RELEASE);

    p->heartbeat_ms_lo = now_ms_lo;
    p->bus_mode        = bus_mode;
    p->kcan_rx_lo      = kcan_rx;
    p->uds_ok_lo       = uds_ok;
    p->uds_err_lo      = uds_err;
    p->uds_blocked_lo  = uds_blocked;
    p->snap            = *snap;

    /* Mark even = coherent snapshot ready */
    __atomic_thread_fence(__ATOMIC_RELEASE);
    __atomic_store_n(&p->seq, (s + 2u) & ~1u, __ATOMIC_RELEASE);
    ch->last_seq = (s + 2u) & ~1u;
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
        uint32_t s1 = __atomic_load_n(&p->seq, __ATOMIC_ACQUIRE);
        if (s1 & 1u) continue;
        __atomic_thread_fence(__ATOMIC_ACQUIRE);

        out->seq             = s1;
        out->backend_pid     = p->backend_pid;
        out->heartbeat_ms_lo = p->heartbeat_ms_lo;
        out->source_tag      = p->source_tag;
        out->bus_mode        = p->bus_mode;
        out->kcan_rx_lo      = p->kcan_rx_lo;
        out->uds_ok_lo       = p->uds_ok_lo;
        out->uds_err_lo      = p->uds_err_lo;
        out->uds_blocked_lo  = p->uds_blocked_lo;
        out->snap            = p->snap;

        __atomic_thread_fence(__ATOMIC_ACQUIRE);
        if (__atomic_load_n(&p->seq, __ATOMIC_ACQUIRE) == s1) {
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
