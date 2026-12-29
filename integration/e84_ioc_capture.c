#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

#ifdef __QNXNTO__
#include <sys/neutrino.h>
#endif

#ifndef IOC_DEVICE_DIR
#define IOC_DEVICE_DIR "/dev/ipc/ioc"
#endif

#define RAW_BYTES_PER_CHANNEL (1024u * 1024u)
#define READ_BUFFER_BYTES 4096u
#define CAPTURE_MS 32000L
#define UNATTENDED_MS 180000L

struct channel {
    const char *path;
    pthread_t thread;
    int thread_started;
    int completed;
    unsigned int reads;
    unsigned int bytes;
    unsigned int timeouts;
    long max_gap_ms;
};

static const struct {
    long at_ms;
    const char *name;
    const char *instruction;
} cues[] = {
    {     0, "BASELINE",  "Keep the vehicle stationary, out of reverse, PDC off." },
    {  5000, "ENTER_R",   "With the brake held, select reverse and stay stationary." },
    { 12000, "LEAVE_R",   "Leave reverse and return to park or neutral." },
    { 19000, "PDC_ON",    "If equipped, switch PDC on with its button." },
    { 25000, "PDC_OFF",   "If you switched PDC on, switch it off." },
};

static volatile sig_atomic_t stop_signal;
static long long capture_start_ms;
static long capture_duration_ms;

static void on_stop(int signo)
{
    __atomic_store_n(&stop_signal, signo, __ATOMIC_RELAXED);
}

static int stopped(void)
{
    return __atomic_load_n(&stop_signal, __ATOMIC_RELAXED);
}

static long long monotonic_ms(void)
{
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return -1;
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000L;
}

static void bound_next_io(void)
{
#ifdef __QNXNTO__
    /* Some IOC channels can defer the reply even with O_NONBLOCK. */
    const uint64_t timeout_ns = 2000000000ULL;
    TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY, NULL, &timeout_ns, NULL);
#endif
}

static void print_read(const struct channel *channel, long elapsed_ms,
                       const unsigned char *data, size_t length)
{
    static const char digits[] = "0123456789abcdef";
    char hex[2 * READ_BUFFER_BYTES + 1];
    for (size_t i = 0; i < length; i++) {
        hex[2 * i] = digits[data[i] >> 4];
        hex[2 * i + 1] = digits[data[i] & 0x0f];
    }
    hex[2 * length] = '\0';
    printf("read ms=%ld path=%s n=%u hex=%s\n",
           elapsed_ms, channel->path, (unsigned int)length, hex);
}

static void *capture_channel(void *arg)
{
    struct channel *channel = arg;
    bound_next_io();
    int fd = open(channel->path, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        printf("open path=%s result=error errno=%d\n", channel->path, errno);
        return NULL;
    }
    if (fd >= FD_SETSIZE) {
        printf("open path=%s result=fd_out_of_range\n", channel->path);
        close(fd);
        return NULL;
    }
    printf("open path=%s result=ok\n", channel->path);

    long long last_read_ms = -1;
    while (!stopped()) {
        const long long now_ms = monotonic_ms();
        if (now_ms < 0) {
            printf("stop path=%s reason=clock_error\n", channel->path);
            break;
        }
        if (now_ms - capture_start_ms >= capture_duration_ms) {
            channel->completed = 1;
            break;
        }

        fd_set readable;
        FD_ZERO(&readable);
        FD_SET(fd, &readable);
        struct timeval timeout = { 0, 100000 };
        int ready = select(fd + 1, &readable, NULL, NULL, &timeout);
        if (ready < 0) {
            if (errno == EINTR) continue;
            printf("stop path=%s reason=select_error errno=%d\n", channel->path, errno);
            break;
        }
        if (ready == 0 || stopped()) continue;

        unsigned char data[READ_BUFFER_BYTES];
        bound_next_io();
        ssize_t size = read(fd, data, sizeof(data));
        if (size < 0 && errno == EINTR) continue;
        if (size < 0 && errno == ETIMEDOUT) {
            channel->timeouts++;
            continue;
        }
        if (size == 0 || (size < 0 && (errno == EAGAIN || errno == EWOULDBLOCK))) {
            const struct timespec backoff = { 0, 10000000L };
            nanosleep(&backoff, NULL);
            continue;
        }
        if (size < 0) {
            printf("stop path=%s reason=read_error errno=%d\n", channel->path, errno);
            break;
        }

        long long read_ms = monotonic_ms();
        if (read_ms < 0) {
            printf("stop path=%s reason=clock_error\n", channel->path);
            break;
        }
        if (last_read_ms >= 0 && read_ms - last_read_ms > channel->max_gap_ms)
            channel->max_gap_ms = (long)(read_ms - last_read_ms);
        last_read_ms = read_ms;
        print_read(channel, (long)(read_ms - capture_start_ms), data, (size_t)size);
        channel->reads++;
        channel->bytes += (unsigned int)size;
        if (ferror(stdout)) break;
        if (channel->bytes >= RAW_BYTES_PER_CHANNEL) {
            printf("stop path=%s reason=byte_limit\n", channel->path);
            break;
        }
    }
    close(fd);
    return NULL;
}

int main(int argc, char **argv)
{
    int unattended = argc == 2 && strcmp(argv[1], "--unattended") == 0;
    if (argc != 1 && !unattended) {
        fputs("Usage: e84_ioc_capture [--unattended]\n", stderr);
        return 2;
    }
    capture_duration_ms = unattended ? UNATTENDED_MS : CAPTURE_MS;
    enum { input_channel_index = 2 };
    struct channel channels[] = {
        { .path = IOC_DEVICE_DIR "/ch2" },
        { .path = IOC_DEVICE_DIR "/ch3" },
        [input_channel_index] = { .path = IOC_DEVICE_DIR "/ch4" },
        { .path = IOC_DEVICE_DIR "/ch5" },
        { .path = IOC_DEVICE_DIR "/ch6" },
        { .path = IOC_DEVICE_DIR "/ch7" },
        { .path = IOC_DEVICE_DIR "/ch8" },
    };
    const size_t channel_count = sizeof(channels) / sizeof(channels[0]);
    const size_t cue_count = unattended ? 0 : sizeof(cues) / sizeof(cues[0]);
    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = on_stop;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, NULL) != 0 ||
        sigaction(SIGTERM, &action, NULL) != 0) {
        perror("sigaction");
        return 1;
    }
    static char output_buffer[64u * 1024u];
    setvbuf(stdout, output_buffer, _IOFBF, sizeof(output_buffer));
    capture_start_ms = monotonic_ms();
    if (capture_start_ms < 0) {
        perror("clock_gettime");
        return 1;
    }
    printf("E84 IOC capture v2 mode=%s duration_ms=%ld readers=independent (read-only)\n",
           unattended ? "unattended" : "guided", capture_duration_ms);
    if (fflush(stdout) != 0) return 1;
    for (size_t i = 0; i < channel_count; i++) {
        struct channel *channel = &channels[i];
        int err = pthread_create(&channel->thread, NULL, capture_channel, channel);
        if (err == 0) channel->thread_started = 1;
        else printf("open path=%s result=thread_error errno=%d\n", channel->path, err);
    }
    for (size_t next_cue = 0; next_cue < cue_count && !stopped();) {
        long long now_ms = monotonic_ms();
        if (now_ms < 0 || now_ms - capture_start_ms >= capture_duration_ms) break;
        long elapsed_ms = (long)(now_ms - capture_start_ms);
        if (elapsed_ms >= cues[next_cue].at_ms) {
            printf("cue ms=%ld name=%s\n", elapsed_ms, cues[next_cue].name);
            fprintf(stderr, "%s\n", cues[next_cue].instruction);
            next_cue++;
        }
        const struct timespec delay = { 0, 100000000L };
        nanosleep(&delay, NULL);
    }
    unsigned int total_reads = 0;
    for (size_t i = 0; i < channel_count; i++) {
        const struct channel *channel = &channels[i];
        if (channel->thread_started) pthread_join(channel->thread, NULL);
        total_reads += channel->reads;
    }
    for (size_t i = 0; i < channel_count; i++) {
        const struct channel *channel = &channels[i];
        printf("summary path=%s reads=%u bytes=%u timeouts=%u max_gap_ms=%ld complete=%d\n",
               channel->path, channel->reads, channel->bytes, channel->timeouts,
               channel->max_gap_ms, channel->completed);
    }
    const long long end_ms = monotonic_ms();
    const int signal = stopped();
    printf("finish ms=%ld reads=%u signal=%d\n",
           end_ms >= 0 ? (long)(end_ms - capture_start_ms) : -1L, total_reads, signal);
    if (fflush(stdout) != 0 || ferror(stdout)) {
        fputs("Could not write capture log.\n", stderr);
        return 1;
    }
    if (signal) return 128 + signal;
    const struct channel *primary = &channels[input_channel_index];
    if (!primary->completed || primary->reads == 0) {
        fputs("ch4 capture missing or incomplete. Check the log.\n", stderr);
        return 1;
    }
    return end_ms < 0 ? 1 : 0;
}
