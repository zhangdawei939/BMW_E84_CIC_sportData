/* Build 72 read-only access, matching the V4 probe signatures. */
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <dlfcn.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/neutrino.h>
#include "e84_telemetry_probe_spec.h"
typedef DIR *(*fn_opendir_t)(const char *);
typedef struct dirent *(*fn_readdir_t)(DIR *);
typedef int (*fn_closedir_t)(DIR *);
typedef int64_t (*fn_lseek64_t)(int, int64_t, int);
typedef int (*fn_timer_timeout_t)(clockid_t, int, const void *, const uint64_t *, uint64_t *);
typedef int (*fn_pthread_join_t)(pthread_t, void **);

static fn_opendir_t        g_fn_opendir = NULL;
static fn_readdir_t        g_fn_readdir = NULL;
static fn_closedir_t       g_fn_closedir = NULL;
static fn_lseek64_t        g_fn_lseek64 = NULL;
static fn_timer_timeout_t  g_fn_timer_timeout = NULL;
static fn_pthread_join_t   g_fn_pthread_join = NULL;
static int                 g_syms_inited = 0;

static void resolve_qnx_helpers(void) {
    if (g_syms_inited) return;
    g_syms_inited = 1;
    g_fn_opendir        = (fn_opendir_t)dlsym(RTLD_DEFAULT, "opendir");
    g_fn_readdir        = (fn_readdir_t)dlsym(RTLD_DEFAULT, "readdir");
    g_fn_closedir       = (fn_closedir_t)dlsym(RTLD_DEFAULT, "closedir");
    g_fn_lseek64        = (fn_lseek64_t)dlsym(RTLD_DEFAULT, "lseek64");
    g_fn_timer_timeout  = (fn_timer_timeout_t)dlsym(RTLD_DEFAULT, "TimerTimeout");
    g_fn_pthread_join   = (fn_pthread_join_t)dlsym(RTLD_DEFAULT, "pthread_join");
}

/* ---- /proc/<pid>/as read-only HmiMain reader (Build 72 verified) ---- */
static void bound_proc_io(void) {
#ifdef __QNXNTO__
    if (g_fn_timer_timeout) {
        const uint64_t timeout_ns = 5000000ULL;
        (void)g_fn_timer_timeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY,
                                 NULL, &timeout_ns, NULL);
    }
#endif
}

static int hmi_as_open(long pid) {
    char path[48];
    snprintf(path, sizeof(path), "/proc/%ld/as", pid);
    bound_proc_io();
    return open(path, O_RDONLY);
}

static bool hmi_as_read(int fd, uint32_t addr, void *out, size_t size) {
    if (fd < 0) return false;
    bound_proc_io();
    if (g_fn_lseek64) {
        if (g_fn_lseek64(fd, (int64_t)addr, SEEK_SET) != (int64_t)addr) return false;
    } else {
        if (addr >= 0x80000000u) return false;
        if (lseek(fd, (off_t)addr, SEEK_SET) != (off_t)addr) return false;
    }
    bound_proc_io();
    return read(fd, out, size) == (ssize_t)size;
}

static bool hmi_is_build72(int fd) {
    static const char build[] = "B1203-490-1143A Build 72 - Rev:66393(+LC)  2011/10/21 15:40:11";
    static const uint8_t rpm_getter[] = {0x86, 0x2f, 0xc6, 0x2f, 0xe6, 0x2f, 0xcb, 0xff};
    char name[sizeof(build)];
    uint8_t code[sizeof(rpm_getter)];
    uint8_t elf[28];
    uint32_t entry = 0u;
    if (!hmi_as_read(fd, E84_HMIMAIN_RX_BASE, elf, sizeof(elf))) return false;
    memcpy(&entry, elf + 24, sizeof(entry));
    return memcmp(elf, "\177ELF\1\1\1", 7) == 0 && elf[16] == 2 && elf[18] == 42 &&
           elf[17] == 0 && elf[19] == 0 && entry == E84_HMIMAIN_ENTRY &&
           hmi_as_read(fd, 0x0913923cu, name, sizeof(name)) &&
           memcmp(name, build, sizeof(name)) == 0 &&
           hmi_as_read(fd, 0x08ce0cccu, code, sizeof(code)) &&
           memcmp(code, rpm_getter, sizeof(code)) == 0;
}

static bool addr_ok(uint32_t a) {
    return a >= E84_HMIMAIN_RX_BASE && a <= (UINT32_MAX - E84_CPXY_VEHICLE_SIZE) && (a & 3u) == 0u;
}

static bool is_vehicle_obj(int fd, uint32_t addr, uint32_t *out_conn) {
    uint32_t vt = 0u, st = 0u;
    uint8_t ids[2];
    if (!addr_ok(addr)) return false;
    if (!hmi_as_read(fd, addr, &vt, sizeof(vt)) || vt != E84_VA_VTV_CPXY_VEHICLE + 8u) return false;
    if (!hmi_as_read(fd, addr + E84_CPXY_BASE_OFF_FBLOCK_ID, ids, sizeof(ids))) return false;
    if (ids[0] != E84_CPXY_VEHICLE_FBLOCK_ID || ids[1] != E84_CPXY_VEHICLE_INST_ID_DEFAULT) return false;
    if (!hmi_as_read(fd, addr + E84_CPXY_BASE_OFF_CONN_STATE, &st, sizeof(st))) return false;
    if (out_conn) *out_conn = st;
    return true;
}

static uint32_t find_vehicle_in_proxies(int fd, bool require_connected, uint32_t *out_conn) {
    uint32_t node = 0u;
    if (!hmi_as_read(fd, E84_VA_SVC_CREATED_PROXIES, &node, sizeof(node))) return 0u;
    for (unsigned i = 0u; i < 96u && node != 0u && (node & 3u) == 0u; ++i) {
        uint32_t words[3];
        uint32_t st = 0u;
        if (!hmi_as_read(fd, node, words, sizeof(words))) break;
        if (is_vehicle_obj(fd, words[2], &st)) {
            if (!require_connected || st == 2u) {
                if (out_conn) *out_conn = st;
                return words[2];
            }
        }
        if (words[0] == node) break;
        node = words[0];
    }
    return 0u;
}

static long discover_hmi_pid(void) {
    resolve_qnx_helpers();
    if (g_fn_opendir && g_fn_readdir && g_fn_closedir) {
        DIR *dir = g_fn_opendir("/proc");
        struct dirent *ent;
        long found = 0;
        if (dir) {
            while (found == 0 && (ent = g_fn_readdir(dir)) != NULL) {
                char *end = NULL;
                unsigned long pid = strtoul(ent->d_name, &end, 10);
                if (ent->d_name[0] == '\0' || !end || *end != '\0' || pid == 0ul) continue;
                int fd = hmi_as_open((long)pid);
                if (fd < 0) continue;
                bool b72 = hmi_is_build72(fd);
                close(fd);
                if (b72) found = (long)pid;
            }
            g_fn_closedir(dir);
            return found;
        }
    }
    return 0;
}

