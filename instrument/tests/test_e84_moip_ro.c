#define _POSIX_C_SOURCE 200809L
#include "e84_moip_ro.h"

#include <arpa/inet.h>
#include <assert.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define MAX_FRAMES 4
#define MAX_REPLIES 4

typedef struct {
    unsigned delay_ms;
    const uint8_t *bytes;
    size_t len;
} frame_t;

typedef struct {
    frame_t frames[MAX_FRAMES];
    unsigned frame_count;
} reply_t;

typedef struct {
    int listen_fd;
    unsigned short port;
    reply_t replies[MAX_REPLIES];
    unsigned reply_count;
    unsigned request_count;
    uint8_t last_request[32];
    size_t last_request_len;
} server_t;

static uint64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static void sleep_ms(unsigned ms) {
    struct timespec ts = {(time_t)(ms / 1000u), (long)(ms % 1000u) * 1000000L};
    nanosleep(&ts, NULL);
}

static size_t moip_frame(uint8_t *out, uint8_t src, uint8_t dst, const uint8_t *uds, size_t ulen) {
    uint32_t payload = 2u + (uint32_t)ulen;
    out[0] = (uint8_t)(payload >> 24);
    out[1] = (uint8_t)(payload >> 16);
    out[2] = (uint8_t)(payload >> 8);
    out[3] = (uint8_t)payload;
    out[4] = (uint8_t)(E84_MOIP_PAYLOAD_DIAG >> 8);
    out[5] = (uint8_t)E84_MOIP_PAYLOAD_DIAG;
    out[6] = src;
    out[7] = dst;
    memcpy(out + 8, uds, ulen);
    return 8u + ulen;
}

static int read_all(int fd, uint8_t *buf, size_t len) {
    size_t got = 0;
    while (got < len) {
        ssize_t n = read(fd, buf + got, len - got);
        if (n <= 0) return -1;
        got += (size_t)n;
    }
    return 0;
}

static int write_all(int fd, const uint8_t *buf, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = write(fd, buf + sent, len - sent);
        if (n <= 0) return -1;
        sent += (size_t)n;
    }
    return 0;
}

static void *serve(void *arg) {
    server_t *s = arg;
    int fd = accept(s->listen_fd, NULL, NULL);
    if (fd < 0) return NULL;

    for (;;) {
        uint8_t header[6];
        uint8_t body[64];
        uint32_t payload;
        if (read_all(fd, header, sizeof(header)) != 0) break;
        payload = ((uint32_t)header[0] << 24) | ((uint32_t)header[1] << 16) |
                  ((uint32_t)header[2] << 8) | header[3];
        if (payload > sizeof(body) || (payload && read_all(fd, body, payload) != 0)) break;

        s->last_request_len = sizeof(header) + payload;
        memcpy(s->last_request, header, sizeof(header));
        memcpy(s->last_request + sizeof(header), body, payload);
        ++s->request_count;
        if (s->request_count > s->reply_count) continue;

        for (unsigned i = 0; i < s->replies[s->request_count - 1].frame_count; ++i) {
            const frame_t *f = &s->replies[s->request_count - 1].frames[i];
            if (f->delay_ms) sleep_ms(f->delay_ms);
            if (write_all(fd, f->bytes, f->len) != 0) break;
        }
    }
    close(fd);
    return NULL;
}

static void server_start(server_t *s, pthread_t *thread) {
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);

    memset(s, 0, sizeof(*s));
    s->listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    assert(s->listen_fd >= 0);
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    assert(bind(s->listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == 0);
    assert(listen(s->listen_fd, 1) == 0);
    assert(getsockname(s->listen_fd, (struct sockaddr *)&addr, &len) == 0);
    s->port = ntohs(addr.sin_port);
    assert(pthread_create(thread, NULL, serve, s) == 0);
}

static void server_stop(server_t *s, pthread_t thread) {
    pthread_join(thread, NULL);
    close(s->listen_fd);
}

static e84_moip_result_t exchange(server_t *s, uint8_t ecu, const uint8_t *req, uint8_t req_len,
                                  uint32_t timeout_ms) {
    e84_moip_ro_t client;
    e84_moip_result_t out;

    e84_moip_ro_init(&client, timeout_ms);
    assert(e84_moip_ro_connect(&client, "127.0.0.1", s->port, 1000u));
    assert(e84_moip_ro_submit(&client, ecu, req, req_len, now_ms()) == E84_MOIP_SUBMIT_OK);
    memset(&out, 0, sizeof(out));
    for (int i = 0; i < 2000; ++i) {
        if (e84_moip_ro_poll(&client, now_ms(), &out)) break;
        sleep_ms(2);
    }
    e84_moip_ro_close(&client);
    return out;
}

static void expect_ok(void) {
    static const uint8_t uds[] = {0x62, 0xF4, 0x0F, 0x2A};
    static const uint8_t req[] = {0x22, 0xF4, 0x0F};
    uint8_t frame[16];
    server_t s;
    pthread_t thread;
    e84_moip_result_t out;

    server_start(&s, &thread);
    s.reply_count = 1;
    s.replies[0].frame_count = 1;
    s.replies[0].frames[0] = (frame_t){0, frame, moip_frame(frame, 0x12, E84_MOIP_TESTER_ADDR, uds, sizeof(uds))};
    out = exchange(&s, 0x12, req, sizeof(req), 500u);
    server_stop(&s, thread);

    assert(out.state == E84_MOIP_OK);
    assert(out.resp_len == sizeof(uds) && memcmp(out.resp, uds, sizeof(uds)) == 0);
    assert(out.stale_frames == 0);
    assert(s.request_count == 1 && s.last_request_len == 11);
    assert(s.last_request[6] == E84_MOIP_TESTER_ADDR && s.last_request[7] == 0x12);
    assert(memcmp(s.last_request + 8, req, sizeof(req)) == 0);
}

static void expect_nrc(void) {
    static const uint8_t uds[] = {0x7F, 0x22, 0x31};
    static const uint8_t req[] = {0x22, 0xF4, 0x0F};
    uint8_t frame[16];
    server_t s;
    pthread_t thread;
    e84_moip_result_t out;

    server_start(&s, &thread);
    s.reply_count = 1;
    s.replies[0].frame_count = 1;
    s.replies[0].frames[0] = (frame_t){0, frame, moip_frame(frame, 0x12, E84_MOIP_TESTER_ADDR, uds, sizeof(uds))};
    out = exchange(&s, 0x12, req, sizeof(req), 500u);
    server_stop(&s, thread);

    assert(out.state == E84_MOIP_NRC && out.nrc == 0x31);
    assert(out.resp_len == sizeof(uds));
}

static void expect_pending_then_ok(void) {
    static const uint8_t pending[] = {0x7F, 0x22, 0x78};
    static const uint8_t uds[] = {0x62, 0xF4, 0x0F, 0x2A};
    static const uint8_t req[] = {0x22, 0xF4, 0x0F};
    uint8_t first[16], second[16];
    server_t s;
    pthread_t thread;
    e84_moip_result_t out;

    server_start(&s, &thread);
    s.reply_count = 1;
    s.replies[0].frame_count = 2;
    s.replies[0].frames[0] = (frame_t){0, first, moip_frame(first, 0x12, E84_MOIP_TESTER_ADDR, pending, sizeof(pending))};
    s.replies[0].frames[1] = (frame_t){20, second, moip_frame(second, 0x12, E84_MOIP_TESTER_ADDR, uds, sizeof(uds))};
    out = exchange(&s, 0x12, req, sizeof(req), 500u);
    server_stop(&s, thread);

    assert(out.state == E84_MOIP_OK && out.stale_frames == 0);
    assert(out.resp_len == sizeof(uds));
    assert(out.latency_ms >= 20);
}

static void expect_stale_frame_skipped(void) {
    static const uint8_t other_did[] = {0x62, 0x40, 0x00, 0x11};
    static const uint8_t other_ecu[] = {0x62, 0xF4, 0x0F, 0x22};
    static const uint8_t uds[] = {0x62, 0xF4, 0x0F, 0x2A};
    static const uint8_t req[] = {0x22, 0xF4, 0x0F};
    uint8_t first[16], second[16], third[16];
    server_t s;
    pthread_t thread;
    e84_moip_result_t out;

    server_start(&s, &thread);
    s.reply_count = 1;
    s.replies[0].frame_count = 3;
    s.replies[0].frames[0] = (frame_t){0, first, moip_frame(first, 0x12, E84_MOIP_TESTER_ADDR, other_did, sizeof(other_did))};
    s.replies[0].frames[1] = (frame_t){0, second, moip_frame(second, 0x18, E84_MOIP_TESTER_ADDR, other_ecu, sizeof(other_ecu))};
    s.replies[0].frames[2] = (frame_t){0, third, moip_frame(third, 0x12, E84_MOIP_TESTER_ADDR, uds, sizeof(uds))};
    out = exchange(&s, 0x12, req, sizeof(req), 500u);
    server_stop(&s, thread);

    assert(out.state == E84_MOIP_OK && out.stale_frames == 2);
    assert(out.resp_len == sizeof(uds) && out.resp[3] == 0x2A);
}

static void expect_timeout(void) {
    static const uint8_t req[] = {0x21, 0x01};
    server_t s;
    pthread_t thread;
    e84_moip_result_t out;

    server_start(&s, &thread);
    s.reply_count = 1;
    out = exchange(&s, 0x18, req, sizeof(req), 100u);
    server_stop(&s, thread);

    assert(out.state == E84_MOIP_TIMEOUT && out.resp_len == 0);
    assert(s.request_count == 1);
}

static void expect_whitelist_and_states(void) {
    static const uint8_t write[] = {0x2E, 0xF4, 0x0F};
    static const uint8_t routine[] = {0x31, 0x01, 0x02};
    static const uint8_t session[] = {0x10, 0x03};
    static const uint8_t req[] = {0x22, 0xF4, 0x0F};
    server_t s;
    pthread_t thread;
    e84_moip_ro_t client;

    assert(e84_moip_ro_readonly_sid(0x1A) && e84_moip_ro_readonly_sid(0x21) &&
           e84_moip_ro_readonly_sid(0x22));
    assert(!e84_moip_ro_readonly_sid(0x2E) && !e84_moip_ro_readonly_sid(0x31) &&
           !e84_moip_ro_readonly_sid(0x10));

    e84_moip_ro_init(&client, 100u);
    assert(e84_moip_ro_submit(&client, 0x12, req, sizeof(req), now_ms()) ==
           E84_MOIP_SUBMIT_UNAVAILABLE);

    server_start(&s, &thread);
    s.reply_count = 1;
    assert(e84_moip_ro_connect(&client, "127.0.0.1", s.port, 1000u));
    assert(e84_moip_ro_submit(&client, 0x12, write, sizeof(write), now_ms()) ==
           E84_MOIP_SUBMIT_REJECTED);
    assert(e84_moip_ro_submit(&client, 0x12, routine, sizeof(routine), now_ms()) ==
           E84_MOIP_SUBMIT_REJECTED);
    assert(e84_moip_ro_submit(&client, 0x12, session, sizeof(session), now_ms()) ==
           E84_MOIP_SUBMIT_REJECTED);
    assert(e84_moip_ro_submit(&client, 0x12, req, 0, now_ms()) == E84_MOIP_SUBMIT_REJECTED);
    assert(e84_moip_ro_submit(&client, 0x12, req, E84_MOIP_MAX_REQ + 1, now_ms()) ==
           E84_MOIP_SUBMIT_REJECTED);

    assert(e84_moip_ro_submit(&client, 0x12, req, sizeof(req), now_ms()) == E84_MOIP_SUBMIT_OK);
    assert(e84_moip_ro_submit(&client, 0x12, req, sizeof(req), now_ms()) == E84_MOIP_SUBMIT_BUSY);
    e84_moip_ro_close(&client);
    server_stop(&s, thread);

    assert(s.request_count == 0);
    assert(strcmp(e84_moip_state_name(E84_MOIP_OK), "ok") == 0);
    assert(strcmp(e84_moip_state_name(E84_MOIP_TIMEOUT), "timeout") == 0);
}

int main(void) {
    expect_ok();
    expect_nrc();
    expect_pending_then_ok();
    expect_stale_frame_skipped();
    expect_timeout();
    expect_whitelist_and_states();
    puts("MOIP read-only client checks passed");
    return 0;
}
