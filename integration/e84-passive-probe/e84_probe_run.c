#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <spawn.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "e84_qnx_owner.h"

#ifndef E84_PROBE_RAM
#define E84_PROBE_RAM "/dev/shmem"
#endif

extern char **environ;
static volatile sig_atomic_t stopped;

static void stop(int sig) { (void)sig; stopped = 1; }

static bool same_media(const char *tag, const struct stat *original)
{
    struct stat current;
    return !tag || (lstat(tag, &current) == 0 && S_ISREG(current.st_mode) &&
                    current.st_dev == original->st_dev && current.st_ino == original->st_ino);
}

static int new_log(const char *name)
{
    return open(name, O_CREAT | O_EXCL | O_WRONLY, 0644);
}

static bool sync_close(int fd)
{
    if (fd < 0) return false;
    int result;
    do { result = fsync(fd); } while (result < 0 && errno == EINTR);
    return close(fd) == 0 && result == 0;
}

static bool stage(const char *pkg, const char *name, const char *dest)
{
    char source[PATH_MAX], bytes[4096];
    int length = snprintf(source, sizeof(source), "%s/%s", pkg, name);
    if (length < 0 || (size_t)length >= sizeof(source)) return false;
    int input = open(source, O_RDONLY);
    if (input < 0) return false;
    int output = open(dest, O_WRONLY | O_CREAT | O_EXCL, 0700);
    if (output < 0) { close(input); return false; }
    bool ok = true;
    ssize_t n;
    while ((n = read(input, bytes, sizeof(bytes))) > 0) {
        ssize_t offset = 0;
        while (offset < n) {
            ssize_t written = write(output, bytes + offset, (size_t)(n - offset));
            if (written <= 0) { ok = false; break; }
            offset += written;
        }
        if (!ok || stopped) break;
    }
    close(input);
    ok = close(output) == 0 && n == 0 && ok && !stopped;
    if (!ok) unlink(dest);
    return ok;
}

static pid_t launch(const char *path, char *const argv[], int log)
{
#ifdef __QNXNTO__
    int fds[] = {STDIN_FILENO, log < 0 ? STDOUT_FILENO : log, log < 0 ? STDERR_FILENO : log};
    pid_t pid = spawn(path, 3, fds, NULL, argv, environ);
    if (pid < 0) perror(path);
    return pid;
#else
    posix_spawn_file_actions_t actions;
    pid_t pid;
    int rc = posix_spawn_file_actions_init(&actions);
    if (rc != 0) return -1;
    if (log >= 0) rc = posix_spawn_file_actions_adddup2(&actions, log, STDOUT_FILENO);
    if (log >= 0 && rc == 0) rc = posix_spawn_file_actions_adddup2(&actions, log, STDERR_FILENO);
    if (rc == 0) rc = posix_spawn(&pid, path, &actions, NULL, argv, environ);
    posix_spawn_file_actions_destroy(&actions);
    if (rc == 0) return pid;
    fprintf(stderr, "Cannot launch %s: %s\n", path, strerror(rc));
    return -1;
#endif
}

static int reap(pid_t pid, int *status, int flags)
{
    pid_t waited;
    do { waited = waitpid(pid, status, flags); } while (waited < 0 && errno == EINTR);
    return waited < 0 ? -1 : waited == 0 ? 0 : 1;
}

static void cancel(pid_t pid)
{
    int status;
    const struct timespec pause = {0, 100000000L};
    if (pid <= 0 || reap(pid, &status, WNOHANG) != 0) return;
    kill(pid, SIGTERM);
    for (int i = 0; i < 10; ++i) {
        if (reap(pid, &status, WNOHANG) != 0) return;
        nanosleep(&pause, NULL);
    }
    kill(pid, SIGKILL);
    reap(pid, &status, 0);
}

static unsigned long monotonic_sec(void)
{
    struct timespec now;
    return clock_gettime(CLOCK_MONOTONIC, &now) == 0 ? (unsigned long)now.tv_sec : 0;
}

static int capture(char *pkg, char *base, char *tag, char *root, char *duration, bool ui)
{
    struct stat media;
    char dir[PATH_MAX], ndr[128], display[128], progress[128], result[128];
    int ndr_log = -1, rc = 1;
    pid_t ndr_pid = -1, ui_pid = -1;
    bool ndr_staged = false, ui_staged = false;
    const struct timespec pause = {0, 100000000L};
    if (tag && (lstat(tag, &media) != 0 || !S_ISREG(media.st_mode))) return 1;
    if (strlen(base) >= sizeof(dir) - 4) return 2;

    for (unsigned i = 0; ; ++i) {
        if (i == 0) snprintf(dir, sizeof(dir), "%s", base);
        else snprintf(dir, sizeof(dir), "%s_%u", base, i);
        if (stopped || !same_media(tag, &media)) return 130;
        if (mkdir(dir, 0755) == 0) break;
        if (errno != EEXIST || i == 9) { perror(dir); return 1; }
    }

    snprintf(ndr, sizeof(ndr), E84_PROBE_RAM "/e84-ndr-%ld", (long)getpid());
    snprintf(display, sizeof(display), E84_PROBE_RAM "/e84-ui-%ld", (long)getpid());
    snprintf(progress, sizeof(progress), E84_PROBE_RAM "/e84-progress-%ld", (long)getpid());
    snprintf(result, sizeof(result), E84_PROBE_RAM "/e84-result-%ld", (long)getpid());
    if (ui) unlink(result);
    if (ui) unlink(progress);
    ndr_staged = stage(pkg, "e84_ndr_probe", ndr);
    if (ui && ndr_staged) ui_staged = stage(pkg, "e84_probe_ui", display);
    if (!same_media(tag, &media) || chdir(dir) != 0) goto cleanup;
    struct stat output;
    if (tag && (stat(".", &output) != 0 || output.st_dev != media.st_dev)) goto cleanup;

    int status = new_log("STATUS.TXT");
    if (status < 0 || write(status, "STARTED\n", 8) != 8) {
        if (status >= 0) close(status);
        goto cleanup;
    }
    if (!sync_close(status)) goto cleanup;

    int system = new_log("SYSTEM.LOG");
    if (system < 0) goto finish;
    struct utsname machine;
    char snapshot[1024];
    int len = uname(&machine) == 0 ? snprintf(snapshot, sizeof(snapshot),
        "system=%s release=%s machine=%s\nmode=passive_ndr cpxy=disabled uds=disabled\n"
        "input_root=%s duration_s=%s output=%s\n", machine.sysname, machine.release,
        machine.machine, root, duration, dir) : -1;
    bool snapshot_written = len > 0 && (size_t)len < sizeof(snapshot) &&
                            write(system, snapshot, (size_t)len) == len;
    if (!sync_close(system) || !snapshot_written || !ndr_staged) goto finish;

    if (stopped || !same_media(tag, &media)) { rc = 130; goto finish; }
    ndr_log = new_log("NDR.LOG");
    if (ndr_log < 0) goto finish;
    char *ndr_args[] = {ndr, "-q", "-W", "-d", duration, "-r", root, "-s", progress, NULL};
    ndr_pid = launch(ndr, ndr_args, ndr_log);
    if (ndr_pid < 0) goto finish;
    if (ui_staged && !stopped && same_media(tag, &media)) {
        char *args[] = {display, "-s", progress, "-f", result, tag ? "-t" : NULL, tag, NULL};
        ui_pid = launch(display, args, -1);
    }

    unsigned long start = monotonic_sec();
    int ndr_status, waited;
    while ((waited = reap(ndr_pid, &ndr_status, WNOHANG)) == 0) {
        if (stopped || !same_media(tag, &media)) { rc = 130; break; }
        if (monotonic_sec() - start >= (unsigned long)atoi(duration) + 5) break;
        nanosleep(&pause, NULL);
    }
    if (waited != 0) ndr_pid = -1;
    if (waited == 1 && WIFEXITED(ndr_status)) {
        int child_rc = WEXITSTATUS(ndr_status);
        if (child_rc == 0 || child_rc == 3 || child_rc == 4 || child_rc == 130) rc = child_rc;
    }

finish:
    cancel(ndr_pid);
    if (ndr_log >= 0 && !sync_close(ndr_log) && rc != 130) rc = 1;
    if (stopped || !same_media(tag, &media)) rc = 130;
    const char *state = rc == 0 ? "NDR_CAPTURED\n" : rc == 4 ? "NDR_PARTIAL\n" :
                        rc == 3 ? "NDR_EMPTY\n" : rc == 130 ? "INTERRUPTED\n" : "ERROR\n";
    bool saved = false;
    if (same_media(tag, &media)) {
        status = new_log("STATUS.NEW");
        if (status >= 0) {
            bool written = write(status, "STARTED\n", 8) == 8 &&
                           write(status, state, strlen(state)) == (ssize_t)strlen(state);
            saved = sync_close(status) && written && same_media(tag, &media) &&
                    rename("STATUS.NEW", "STATUS.TXT") == 0;
            if (!saved) unlink("STATUS.NEW");
        }
    }
    if (!saved && rc != 130) rc = 1;
    if (saved) sync();
    if (ui_pid > 0 && saved && (rc == 0 || rc == 3 || rc == 4) &&
        !stopped && same_media(tag, &media)) {
        int fd = new_log(result);
        if (fd >= 0) {
            bool written = write(fd, state, strlen(state)) == (ssize_t)strlen(state);
            close(fd);
            if (written) {
                for (int i = 0; i < 60 && !stopped && same_media(tag, &media); ++i) {
                    int ui_status;
                    if (reap(ui_pid, &ui_status, WNOHANG) != 0) { ui_pid = -1; break; }
                    nanosleep(&pause, NULL);
                }
            }
        }
    }
    fprintf(stderr, "E84 capture exit=%d status_saved=%d output=%s\n", rc, saved, dir);

cleanup:
    cancel(ui_pid);
    if (ndr_staged) unlink(ndr);
    if (ui_staged) unlink(display);
    unlink(progress);
    unlink(result);
    return rc;
}

int main(int argc, char **argv)
{
    char *pkg = NULL, *base = NULL, *tag = NULL, *root = "/dev/ndr/name", *duration = "165";
    bool ui = true;
    int opt;
    while ((opt = getopt(argc, argv, "p:o:t:r:d:n")) != -1) {
        switch (opt) {
        case 'p': pkg = optarg; break;
        case 'o': base = optarg; break;
        case 't': tag = optarg; break;
        case 'r': root = optarg; break;
        case 'd': duration = optarg; break;
        case 'n': ui = false; break;
        default: return 2;
        }
    }
    if (!pkg || !base || !*base || root[0] != '/' || (tag && tag[0] != '/') || optind != argc ||
        !*duration || strlen(duration) > 3 || strspn(duration, "0123456789") != strlen(duration) ||
        atoi(duration) < 1 || atoi(duration) > 600) {
        fprintf(stderr, "Usage: %s -p package -o new_output_base [-t absolute_tag] "
                        "[-r absolute_ndr_root] [-d seconds] [-n]\n", argv[0]);
        return 2;
    }
    signal(SIGHUP, stop);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    struct _name_attach *owner = name_attach(NULL, "e84-passive-probe", 0);
    if (!owner) {
        fprintf(stderr, "Cannot reserve E84 passive probe (already running or QNX name service unavailable)\n");
        return 5;
    }
    int rc = capture(pkg, base, tag, root, duration, ui);
    name_detach(owner, 0);
    return rc;
}
