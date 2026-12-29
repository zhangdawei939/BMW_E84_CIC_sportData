/*
 * e84_uds_probe.c
 *
 * One-shot, strictly read-only MOIP (127.0.0.1:10200, Tester 0xF7) probe for
 * BMW E84 X1 18i (N20B20 MEVD17.2.4 + ZF 8HP) dashboard-only gap signals:
 *   - DME (0x12): ECU ID, IAT (Intake Air Temp), Oil Temp fallback
 *   - EGS (0x18): ECU ID, ZF 8HP sub-gear (1..8) candidates
 *
 * Hardcoded read-only service whitelist: ONLY 0x1A, 0x21, 0x22.
 * Never sends write, clear-DTC, routine-control, or diagnostic-session-change.
 * Completes in a few seconds and disconnects immediately.
 */

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define MOIP_DEFAULT_HOST "127.0.0.1"
#define MOIP_DEFAULT_PORT 10200
#define MOIP_TESTER_ADDR  0xF7U
#define MOIP_PAYLOAD_DIAG 0x0001U

typedef struct {
    const char *tag;
    uint8_t     ecu;
    uint8_t     req[4];
    uint8_t     req_len;
} uds_query_t;

/* Strictly dashboard-only gap queries (no voltage, no fuel, no tyre) */
static const uds_query_t k_queries[] = {
    /* DME 0x12 (MEVD17.2.4) */
    { "dme_id_1a80",      0x12U, { 0x1AU, 0x80U },        2U },
    { "dme_vin_22f190",   0x12U, { 0x22U, 0xF1U, 0x90U }, 3U },
    { "dme_iat_22f40f",   0x12U, { 0x22U, 0xF4U, 0x0FU }, 3U },
    { "dme_iat_225806",   0x12U, { 0x22U, 0x58U, 0x06U }, 3U },
    { "dme_blk_224000",   0x12U, { 0x22U, 0x40U, 0x00U }, 3U },
    { "dme_oil_225822",   0x12U, { 0x22U, 0x58U, 0x22U }, 3U },
    { "dme_oil_224408",   0x12U, { 0x22U, 0x44U, 0x08U }, 3U },
    { "dme_oil_22f45c",   0x12U, { 0x22U, 0xF4U, 0x5CU }, 3U },
    /* EGS 0x18 (ZF 8HP sub-gear 1..8) */
    { "egs_id_1a80",      0x18U, { 0x1AU, 0x80U },        2U },
    { "egs_gear_22100b",  0x18U, { 0x22U, 0x10U, 0x0BU }, 3U },
    { "egs_gear_222001",  0x18U, { 0x22U, 0x20U, 0x01U }, 3U },
    { "egs_gear_2101",    0x18U, { 0x21U, 0x01U },        2U },
    { "egs_gear_2104",    0x18U, { 0x21U, 0x04U },        2U },
};

#define QUERY_COUNT ((int)(sizeof(k_queries) / sizeof(k_queries[0])))

static int is_readonly_sid(uint8_t sid)
{
    return (sid == 0x1AU || sid == 0x21U || sid == 0x22U);
}

static void write_status(const char *path, const char *state, int hits, int total)
{
    char buf[128];
    int n, fd;
    if (!path || !path[0]) return;
    n = snprintf(buf, sizeof(buf), "uds_state=%s\nuds_hits=%d\nuds_total=%d\n",
                 state, hits, total);
    if (n <= 0 || n >= (int)sizeof(buf)) return;
    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        ssize_t wr = write(fd, buf, (size_t)n);
        (void)wr;
        close(fd);
    }
}

static int connect_timeout(const char *host, int port, int timeout_ms)
{
    int fd, flags, rc, err = 0;
    struct sockaddr_in addr;
    fd_set wfds;
    struct timeval tv;
    socklen_t elen = sizeof(err);

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;

    flags = fcntl(fd, F_GETFL, 0);
    if (flags >= 0) (void)fcntl(fd, F_SETFL, flags | O_NONBLOCK);

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    if (inet_aton(host, &addr.sin_addr) == 0) {
        close(fd);
        return -1;
    }

    rc = connect(fd, (struct sockaddr *)&addr, sizeof(addr));
    if (rc < 0 && errno != EINPROGRESS) {
        close(fd);
        return -1;
    }
    if (rc < 0) {
        FD_ZERO(&wfds);
        FD_SET(fd, &wfds);
        tv.tv_sec = timeout_ms / 1000;
        tv.tv_usec = (timeout_ms % 1000) * 1000;
        rc = select(fd + 1, NULL, &wfds, NULL, &tv);
        if (rc <= 0 || getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &elen) < 0 || err != 0) {
            close(fd);
            return -1;
        }
    }
    return fd;
}

static int read_exact(int fd, uint8_t *buf, size_t len, int timeout_ms)
{
    size_t got = 0;
    while (got < len) {
        fd_set rfds;
        struct timeval tv;
        int rc;
        FD_ZERO(&rfds);
        FD_SET(fd, &rfds);
        tv.tv_sec = timeout_ms / 1000;
        tv.tv_usec = (timeout_ms % 1000) * 1000;
        rc = select(fd + 1, &rfds, NULL, NULL, &tv);
        if (rc <= 0) return -1;
        ssize_t n = recv(fd, buf + got, len - got, 0);
        if (n <= 0) return -1;
        got += (size_t)n;
    }
    return 0;
}

static int moip_exchange(int fd, uint8_t ecu, const uint8_t *req, uint8_t req_len,
                         uint8_t *resp, size_t resp_cap, size_t *resp_len, int timeout_ms)
{
    uint8_t frame[32];
    uint32_t plen = 2U + (uint32_t)req_len;
    if (req_len == 0 || !is_readonly_sid(req[0]) || 6U + plen > sizeof(frame)) {
        return -2;
    }

    /* MOIP header: 4-byte BE payload_len + 2-byte BE type (0x0001) + src + dst + UDS */
    frame[0] = (uint8_t)((plen >> 24) & 0xffU);
    frame[1] = (uint8_t)((plen >> 16) & 0xffU);
    frame[2] = (uint8_t)((plen >> 8) & 0xffU);
    frame[3] = (uint8_t)(plen & 0xffU);
    frame[4] = (uint8_t)((MOIP_PAYLOAD_DIAG >> 8) & 0xffU);
    frame[5] = (uint8_t)(MOIP_PAYLOAD_DIAG & 0xffU);
    frame[6] = MOIP_TESTER_ADDR;
    frame[7] = ecu;
    memcpy(frame + 8, req, req_len);

    if (send(fd, frame, 6U + plen, 0) != (ssize_t)(6U + plen)) {
        return -1;
    }

    /* Read up to 4 frames (skip ACK/0x78 ResponsePending) */
    for (int tries = 0; tries < 4; ++tries) {
        uint8_t hdr[6];
        if (read_exact(fd, hdr, sizeof(hdr), timeout_ms) != 0) return -1;
        uint32_t rlen = ((uint32_t)hdr[0] << 24) | ((uint32_t)hdr[1] << 16) |
                        ((uint32_t)hdr[2] << 8) | (uint32_t)hdr[3];
        uint16_t rtype = (uint16_t)(((uint16_t)hdr[4] << 8) | hdr[5]);
        if (rlen > 512U) return -1;

        uint8_t body[512];
        if (rlen > 0 && read_exact(fd, body, rlen, timeout_ms) != 0) return -1;
        if (rtype != MOIP_PAYLOAD_DIAG || rlen < 3U) continue;
        if (body[0] != ecu || body[1] != MOIP_TESTER_ADDR) continue;
        /* Ignore NRC 0x78 ResponsePending */
        if (rlen >= 5U && body[2] == 0x7FU && body[4] == 0x78U) continue;

        size_t ulen = rlen - 2U;
        if (ulen > resp_cap) ulen = resp_cap;
        memcpy(resp, body + 2, ulen);
        *resp_len = ulen;
        return 0;
    }
    return -1;
}

static void print_hex(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; ++i) {
        printf("%02x", buf[i]);
    }
}

int main(int argc, char **argv)
{
    const char *host = MOIP_DEFAULT_HOST;
    const char *status_path = NULL;
    int port = MOIP_DEFAULT_PORT;
    int timeout_ms = 800;
    int opt, fd, hits = 0;

    while ((opt = getopt(argc, argv, "h:p:t:s:")) != -1) {
        switch (opt) {
        case 'h': host = optarg; break;
        case 'p': port = atoi(optarg); break;
        case 't': timeout_ms = atoi(optarg); break;
        case 's': status_path = optarg; break;
        default:
            fprintf(stderr, "Usage: %s [-h host] [-p port] [-t timeout_ms] [-s status_file]\n", argv[0]);
            return 2;
        }
    }

    printf("meta probe=e84_uds_probe mode=readonly_whitelist host=%s port=%d queries=%d\n",
           host, port, QUERY_COUNT);
    write_status(status_path, "RUNNING", 0, QUERY_COUNT);

    fd = connect_timeout(host, port, 1500);
    if (fd < 0) {
        printf("warn moip_connect_failed host=%s port=%d errno=%d\n", host, port, errno);
        printf("done connected=0 hits=0 total=%d\n", QUERY_COUNT);
        write_status(status_path, "UNAVAILABLE", 0, QUERY_COUNT);
        return 3;
    }

    for (int i = 0; i < QUERY_COUNT; ++i) {
        const uds_query_t *q = &k_queries[i];
        uint8_t resp[256];
        size_t rlen = 0;
        int rc = moip_exchange(fd, q->ecu, q->req, q->req_len, resp, sizeof(resp), &rlen, timeout_ms);
        if (rc != 0) {
            printf("uds tag=%s ecu=0x%02x status=timeout\n", q->tag, q->ecu);
            continue;
        }
        if (rlen >= 1 && resp[0] == (uint8_t)(q->req[0] + 0x40U)) {
            hits++;
            printf("uds tag=%s ecu=0x%02x status=ok len=%lu hex=",
                   q->tag, q->ecu, (unsigned long)rlen);
            print_hex(resp, rlen);
            if (strcmp(q->tag, "dme_iat_22f40f") == 0 && rlen >= 4) {
                printf(" iat_c=%d", (int)resp[3] - 40);
            } else if (strcmp(q->tag, "dme_oil_225822") == 0 && rlen >= 4) {
                printf(" oil_c=%d", (int)resp[3] - 60);
            } else if (strcmp(q->tag, "dme_oil_22f45c") == 0 && rlen >= 4) {
                printf(" oil_c=%d", (int)resp[3] - 40);
            }
            printf("\n");
        } else if (rlen >= 3 && resp[0] == 0x7FU) {
            printf("uds tag=%s ecu=0x%02x status=nrc nrc=0x%02x\n", q->tag, q->ecu, resp[2]);
        } else {
            printf("uds tag=%s ecu=0x%02x status=other len=%lu hex=",
                   q->tag, q->ecu, (unsigned long)rlen);
            print_hex(resp, rlen);
            printf("\n");
        }
        fflush(stdout);
    }

    close(fd);
    printf("done connected=1 hits=%d total=%d\n", hits, QUERY_COUNT);
    write_status(status_path, (hits > 0) ? "DONE_OK" : "DONE_EMPTY", hits, QUERY_COUNT);
    return (hits > 0) ? 0 : 4;
}
