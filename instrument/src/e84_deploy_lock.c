#include "e84_qnx_owner.h"
#include <errno.h>
#include <process.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void hold_lock(int sig) {
    /* A foreground script may still be changing files. Keep the lock until it exits. */
    (void)sig;
}

static int verify(const char *left, const char *right) {
    FILE *a = fopen(left, "rb");
    FILE *b = fopen(right, "rb");
    int result = 1;
    if (a && b) {
        unsigned char x[4096], y[4096];
        for (;;) {
            size_t nx = fread(x, 1, sizeof(x), a);
            size_t ny = fread(y, 1, sizeof(y), b);
            if (nx != ny || memcmp(x, y, nx) != 0 || ferror(a) || ferror(b)) break;
            if (nx < sizeof(x)) {
                result = 0;
                break;
            }
        }
    }
    if (a) fclose(a);
    if (b) fclose(b);
    return result;
}

int main(int argc, char **argv) {
    if (argc == 4 && strcmp(argv[1], "--verify") == 0) return verify(argv[2], argv[3]);
    if (argc < 2 || argc > 3) return 2;
    signal(SIGHUP, hold_lock);
    signal(SIGINT, hold_lock);
    signal(SIGTERM, hold_lock);
    struct _name_attach *owner = name_attach(NULL, "e84-prd-deploy", 0);
    if (!owner) {
        perror("[PRD] Cannot reserve deployment lock");
        return 1;
    }
    char *const command[] = {"ksh", argv[1], argv[2], NULL};
    pid_t child = spawnv(P_NOWAIT, "/bin/ksh", command);
    if (child < 0) {
        perror("[PRD] Cannot start deployment script");
    }
    int status;
    pid_t waited = -1;
    if (child > 0) {
        do {
            waited = waitpid(child, &status, 0);
        } while (waited < 0 && errno == EINTR);
    }
    name_detach(owner, 0);
    return waited > 0 && WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
