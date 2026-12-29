#define _POSIX_C_SOURCE 200809L
#include "e84_moip_ro.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static uint16_t be16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

void e84_moip_ro_init(e84_moip_ro_t *client, uint32_t timeout_ms) {
    memset(client, 0, sizeof(*client));
    client->fd = -1;
    client->timeout_ms = timeout_ms ? timeout_ms : 800u;
}

bool e84_moip_ro_readonly_sid(uint8_t sid) {
    return sid == 0x1Au || sid == 0x21u || sid == 0x22u;
}

bool e84_moip_ro_connect(e84_moip_ro_t *client, const char *host, int port,
                         uint32_t connect_timeout_ms) {
    struct sockaddr_in addr;
    struct timeval tv;
    fd_set wfds;
    socklen_t errlen = sizeof(int);
    int err = 0;
    int flags;

    e84_moip_ro_close(client);
    client->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client->fd < 0) return false;

    flags = fcntl(client->fd, F_GETFL, 0);
    if (flags < 0 || fcntl(client->fd, F_SETFL, flags | O_NONBLOCK) < 0) {
        e84_moip_ro_close(client);
        return false;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    if (inet_pton(AF_INET, host, &addr.sin_addr) != 1) {
        e84_moip_ro_close(client);
        return false;
    }

    if (connect(client->fd, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
        client->connected = true;
        return true;
    }
    if (errno != EINPROGRESS) {
        e84_moip_ro_close(client);
        return false;
    }

    FD_ZERO(&wfds);
    FD_SET(client->fd, &wfds);
    tv.tv_sec = (time_t)(connect_timeout_ms / 1000u);
    tv.tv_usec = (suseconds_t)((connect_timeout_ms % 1000u) * 1000u);
    if (select(client->fd + 1, NULL, &wfds, NULL, &tv) <= 0 ||
        getsockopt(client->fd, SOL_SOCKET, SO_ERROR, &err, &errlen) < 0 || err != 0) {
        e84_moip_ro_close(client);
        return false;
    }
    client->connected = true;
    return true;
}

void e84_moip_ro_close(e84_moip_ro_t *client) {
    if (client->fd >= 0) close(client->fd);
    client->fd = -1;
    client->connected = false;
    client->inflight = false;
    client->tx_len = 0;
    client->tx_sent = 0;
    client->rx_len = 0;
}

e84_moip_submit_t e84_moip_ro_submit(e84_moip_ro_t *client, uint8_t ecu,
                                     const uint8_t *req, uint8_t req_len, uint64_t now_ms) {
    uint32_t payload;

    if (!client->connected || client->fd < 0) return E84_MOIP_SUBMIT_UNAVAILABLE;
    if (client->inflight) return E84_MOIP_SUBMIT_BUSY;
    if (!req || req_len == 0 || req_len > E84_MOIP_MAX_REQ || !e84_moip_ro_readonly_sid(req[0]))
        return E84_MOIP_SUBMIT_REJECTED;

    /* MOIP header: 4-byte BE payload_len + 2-byte BE type + src + dst + UDS request. */
    payload = 2u + req_len;
    client->tx[0] = (uint8_t)(payload >> 24);
    client->tx[1] = (uint8_t)(payload >> 16);
    client->tx[2] = (uint8_t)(payload >> 8);
    client->tx[3] = (uint8_t)payload;
    client->tx[4] = (uint8_t)(E84_MOIP_PAYLOAD_DIAG >> 8);
    client->tx[5] = (uint8_t)E84_MOIP_PAYLOAD_DIAG;
    client->tx[6] = E84_MOIP_TESTER_ADDR;
    client->tx[7] = ecu;
    memcpy(client->tx + 8, req, req_len);
    client->tx_len = 6u + payload;
    client->tx_sent = 0;
    /* Bytes buffered while idle can only belong to an abandoned request. */
    client->rx_len = 0;

    memset(&client->cur, 0, sizeof(client->cur));
    client->cur.state = E84_MOIP_PENDING;
    client->cur.ecu = ecu;
    client->cur.req_len = req_len;
    client->cur.started_ms = now_ms;
    memcpy(client->cur.req, req, req_len);
    client->inflight = true;
    return E84_MOIP_SUBMIT_OK;
}

static bool finish(e84_moip_ro_t *client, e84_moip_state_t state, uint64_t now_ms,
                   e84_moip_result_t *out) {
    client->cur.state = state;
    client->cur.latency_ms = now_ms - client->cur.started_ms;
    client->inflight = false;
    if (out) *out = client->cur;
    return true;
}

/* A frame for another request on the same ECU must not be mistaken for ours. */
static bool echo_matches(const e84_moip_result_t *cur, const uint8_t *uds, size_t ulen) {
    if (ulen == 0) return false;
    if (uds[0] == 0x7Fu) return ulen >= 2 && uds[1] == cur->req[0];
    if (uds[0] != (uint8_t)(cur->req[0] + 0x40u)) return false;
    if (cur->req[0] == 0x22u && cur->req_len >= 3)
        return ulen >= 3 && uds[1] == cur->req[1] && uds[2] == cur->req[2];
    if (cur->req[0] == 0x1Au && cur->req_len >= 2) return ulen >= 2 && uds[1] == cur->req[1];
    return true;
}

static void consume(e84_moip_ro_t *client, size_t bytes) {
    memmove(client->rx, client->rx + bytes, client->rx_len - bytes);
    client->rx_len -= bytes;
}

bool e84_moip_ro_poll(e84_moip_ro_t *client, uint64_t now_ms, e84_moip_result_t *out) {
    if (!client->inflight) return false;

    while (client->tx_sent < client->tx_len) {
        ssize_t sent = send(client->fd, client->tx + client->tx_sent,
                            client->tx_len - client->tx_sent, 0);
        if (sent > 0) {
            client->tx_sent += (size_t)sent;
            continue;
        }
        if (sent < 0 && errno == EINTR) continue;
        if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) break;
        return finish(client, E84_MOIP_ERROR, now_ms, out);
    }

    for (;;) {
        ssize_t got = recv(client->fd, client->rx + client->rx_len,
                           sizeof(client->rx) - client->rx_len, 0);
        if (got > 0) {
            client->rx_len += (size_t)got;
            if (client->rx_len == sizeof(client->rx)) break;
            continue;
        }
        if (got == 0) return finish(client, E84_MOIP_ERROR, now_ms, out);
        if (errno == EINTR) continue;
        if (errno == EAGAIN || errno == EWOULDBLOCK) break;
        return finish(client, E84_MOIP_ERROR, now_ms, out);
    }

    while (client->rx_len >= 6) {
        uint32_t rlen = be32(client->rx);
        uint16_t rtype = be16(client->rx + 4);
        const uint8_t *body = client->rx + 6;
        const uint8_t *uds = body + 2;
        size_t ulen;

        if (rlen > E84_MOIP_MAX_FRAME) return finish(client, E84_MOIP_ERROR, now_ms, out);
        if (client->rx_len < 6u + rlen) break;
        ulen = (size_t)rlen - 2u;

        if (rtype != E84_MOIP_PAYLOAD_DIAG || rlen < 3u || body[0] != client->cur.ecu ||
            body[1] != E84_MOIP_TESTER_ADDR || !echo_matches(&client->cur, uds, ulen)) {
            ++client->cur.stale_frames;
            consume(client, 6u + rlen);
            continue;
        }
        /* NRC 0x78 means the ECU is still working; keep waiting for the real answer. */
        if (ulen >= 3 && uds[0] == 0x7Fu && uds[2] == 0x78u) {
            consume(client, 6u + rlen);
            continue;
        }

        if (ulen > E84_MOIP_MAX_RESP) ulen = E84_MOIP_MAX_RESP;
        memcpy(client->cur.resp, uds, ulen);
        client->cur.resp_len = ulen;
        if (uds[0] == 0x7Fu) {
            client->cur.nrc = ulen >= 3 ? uds[2] : 0u;
            consume(client, 6u + rlen);
            return finish(client, ulen >= 3 ? E84_MOIP_NRC : E84_MOIP_OTHER, now_ms, out);
        }
        consume(client, 6u + rlen);
        return finish(client, E84_MOIP_OK, now_ms, out);
    }

    if (client->rx_len == sizeof(client->rx)) return finish(client, E84_MOIP_ERROR, now_ms, out);
    if (now_ms - client->cur.started_ms >= client->timeout_ms)
        return finish(client, E84_MOIP_TIMEOUT, now_ms, out);
    return false;
}

const char *e84_moip_state_name(e84_moip_state_t state) {
    switch (state) {
    case E84_MOIP_IDLE: return "idle";
    case E84_MOIP_PENDING: return "pending";
    case E84_MOIP_OK: return "ok";
    case E84_MOIP_NRC: return "nrc";
    case E84_MOIP_OTHER: return "other";
    case E84_MOIP_TIMEOUT: return "timeout";
    case E84_MOIP_ERROR: return "error";
    }
    return "unknown";
}
