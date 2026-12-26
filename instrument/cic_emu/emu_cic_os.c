#define _POSIX_C_SOURCE 200809L
#include "hal_cic.h"
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static bool     g_use_virtual_clock = false;
static uint64_t g_vclock_ms = 1000u;

void emu_sys_set_virtual_clock(bool enable, uint64_t start_ms) {
    g_use_virtual_clock = enable;
    g_vclock_ms = start_ms;
}
void emu_sys_advance_ms(uint64_t delta) { g_vclock_ms += delta; }

uint64_t cic_sys_now_ms(void) {
    struct timespec ts;
    if (g_use_virtual_clock) return g_vclock_ms;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)(ts.tv_nsec / 1000000L);
}

/* D23: Recursive NOR quota scan with lstat symlink rejection */
static bool check_nor_quota_rec(const char *dir_path, int depth, size_t *total) {
    DIR *d;
    struct dirent *ent;
    if (!dir_path || depth > 16) return false;
    d = opendir(dir_path);
    if (!d) return false;

    while ((ent = readdir(d)) != NULL) {
        char path[1024];
        struct stat st;
        int n;
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;
        n = snprintf(path, sizeof(path), "%s/%s", dir_path, ent->d_name);
        if (n < 0 || (size_t)n >= sizeof(path)) { closedir(d); return false; }
        if (lstat(path, &st) != 0) { closedir(d); return false; }
        if (S_ISLNK(st.st_mode)) {
            /* Reject symlinks inside NOR plugin directory (fail-closed) */
            closedir(d);
            return false;
        }
        if (S_ISDIR(st.st_mode)) {
            if (!check_nor_quota_rec(path, depth + 1, total)) {
                closedir(d);
                return false;
            }
        } else if (S_ISREG(st.st_mode)) {
            *total += (size_t)st.st_size;
        } else {
            closedir(d);
            return false;
        }
    }
    closedir(d);
    return true;
}

bool cic_sys_check_nor_quota(const char *nor_dir, size_t max_bytes, size_t *out_bytes) {
    size_t total = 0;
    struct stat st;
    if (!nor_dir) return false;
    if (lstat(nor_dir, &st) != 0 || S_ISLNK(st.st_mode) || !S_ISDIR(st.st_mode)) return false;
    if (!check_nor_quota_rec(nor_dir, 0, &total)) return false;
    if (out_bytes) *out_bytes = total;
    return (total <= max_bytes);
}

bool cic_sys_file_exists(const char *path) {
    struct stat st;
    return (path && stat(path, &st) == 0);
}

/* D03: Strict write error checking (catches /dev/full, ENOSPC, EIO) */
bool cic_sys_write_text(const char *path, const char *txt) {
    FILE *fp = (path && txt) ? fopen(path, "wb") : NULL;
    if (!fp) return false;
    if (fputs(txt, fp) == EOF) {
        fclose(fp);
        return false;
    }
    if (fflush(fp) != 0) {
        fclose(fp);
        return false;
    }
    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}

bool cic_sys_read_text(const char *path, char *buf, size_t sz) {
    FILE *fp = (path && buf && sz > 0) ? fopen(path, "rb") : NULL;
    size_t n;
    if (!fp) return false;
    n = fread(buf, 1, sz - 1, fp);
    buf[n] = '\0';
    if (ferror(fp)) {
        fclose(fp);
        return false;
    }
    fclose(fp);
    return true;
}

bool cic_sys_remove(const char *path) {
    return (path && remove(path) == 0);
}
