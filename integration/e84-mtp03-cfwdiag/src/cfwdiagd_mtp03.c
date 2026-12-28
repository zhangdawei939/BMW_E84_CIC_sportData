/* cfwdiagd_mtp03: Drop-in replacement for /mnt/hbdebug/cicfw/cfwdiagd on BMW E84 CIC.
 *
 * Speaks CFW's exact 127.0.0.1:10210 CQ/CR/CA wire protocol to CFW apps (n57-monitor, e84f1),
 * and talks directly to the car's native QNX IPC channel /dev/name/local/mtp03-out & mtp03-in
 * (GMTP v1, b[11]=0x01 fix) using bmw-cic-sport-data's real-car-verified moip_ro.c stack.
 *
 * Zero NOR Flash writes. Zero HmiMain changes. Strictly read-only (sdata_diag_allowed()).
 */
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include "sdata/moip_ro.h"
#include "sdata/plat.h"

#define LISTEN_PORT_DEFAULT 10210u
#define WIRE_REQ_HEAD       13u
#define WIRE_REP_HEAD       12u
#define WIRE_MAX_STEPS      16u
#define WIRE_MAX_STEP_LEN   128u
#define WIRE_REQ_MAX        (WIRE_REQ_HEAD + WIRE_MAX_STEPS * (1u + WIRE_MAX_STEP_LEN))
#define WIRE_REP_MAX        (WIRE_REP_HEAD + 512u)
#define MAX_CLIENTS         8
#define IDLE_RELEASE_MS     15000u
#define IDLE_EXIT_MS        60000u
#define REOPEN_COOLDOWN_MS  3000u
#define PENDING_MS          5000u
#define DEFAULT_TESTER      0xf7u

static volatile sig_atomic_t g_stop = 0;

static void on_sig(int sig)
{
    (void)sig;
    g_stop = 1;
}

static void put16(uint8_t *b, uint16_t v)
{
    b[0] = (uint8_t)(v >> 8);
    b[1] = (uint8_t)(v & 0xffu);
}

static void put32(uint8_t *b, uint32_t v)
{
    put16(b, (uint16_t)(v >> 16));
    put16(b + 2, (uint16_t)(v & 0xffffu));
}

static uint16_t get16(const uint8_t *b)
{
    return (uint16_t)(((uint16_t)b[0] << 8) | (uint16_t)b[1]);
}

static int send_all(int fd, const uint8_t *buf, size_t len)
{
    while (len > 0u) {
        ssize_t n = send(fd, buf, len, 0);
        if (n <= 0) {
            if (n < 0 && errno == EINTR) continue;
            return -1;
        }
        buf += (size_t)n;
        len -= (size_t)n;
    }
    return 0;
}

static int send_cr(int fd, uint8_t result, uint8_t nrc,
                   const uint8_t *payload, size_t payload_len)
{
    uint8_t pkt[WIRE_REP_MAX];
    if (payload_len > 512u) payload_len = 512u;
    put16(pkt, (uint16_t)(WIRE_REP_HEAD + payload_len));
    pkt[2] = 'C';
    pkt[3] = 'R';
    pkt[4] = 1u;
    pkt[5] = result;
    pkt[6] = nrc;
    pkt[7] = 0u; /* cached */
    put32(pkt + 8, 0u); /* age_ms */
    if (payload_len > 0u && payload) {
        memcpy(pkt + WIRE_REP_HEAD, payload, payload_len);
    }
    return send_all(fd, pkt, WIRE_REP_HEAD + payload_len);
}

static int send_cr_err(int fd, uint8_t reason, const char *text)
{
    size_t n = text ? strlen(text) : 0u;
    return send_cr(fd, 0xffu, reason, (const uint8_t *)text, n);
}

static int send_ca_empty_err(int fd)
{
    uint8_t pkt[WIRE_REP_HEAD];
    put16(pkt, WIRE_REP_HEAD);
    pkt[2] = 'C';
    pkt[3] = 'A';
    pkt[4] = 1u;
    pkt[5] = 0xffu;
    pkt[6] = 0u;
    pkt[7] = 0u;
    put32(pkt + 8, 0u);
    return send_all(fd, pkt, sizeof(pkt));
}

typedef struct {
    sdata_moip_t     moip;
    sdata_moip_cfg_t cfg;
    int              open;
    uint32_t         last_used_ms;
    uint32_t         last_fail_ms;
    int              has_failed;
    uint8_t          active_tester;
    int              use_tcp_test;
} DiagSession;

static sdata_diag_frame_t g_reply_frame;

static void sess_close(DiagSession *s)
{
    if (s->open) {
        sdata_moip_close(&s->moip);
        s->open = 0;
    }
}

static int sess_ensure_open(DiagSession *s, char *note, size_t note_cap)
{
    static const uint8_t testers[3] = { DEFAULT_TESTER, 0xfau, 0xf4u };
    uint32_t now = sdata_clock_ms();
    int i;
    int last_rc = -1;

    if (s->open) return 0;
    if (s->has_failed && (now - s->last_fail_ms) < REOPEN_COOLDOWN_MS) {
        if (note && note_cap) {
            snprintf(note, note_cap, "mtp03 cooldown");
        }
        return -1;
    }

    for (i = 0; i < 3; ++i) {
        int rc;
        sdata_moip_init(&s->moip);
        s->cfg.tester = testers[i];
        s->cfg.auto_pick_preferred = 1;
        if (s->use_tcp_test) {
            s->cfg.use_qnx_channel = 0;
            s->cfg.settle_ms = 200u;
            s->cfg.no_settle = 0;
        } else {
            s->cfg.use_qnx_channel = 1;
            s->cfg.qnx_rx_name = "mtp03-out";
            s->cfg.qnx_tx_name = "mtp03-in";
            s->cfg.settle_ms = 1200u;
            s->cfg.no_settle = 0;
        }
        rc = sdata_moip_open(&s->moip, &s->cfg, sdata_clock_ms() + 8000u);
        if (rc == 0) {
            s->open = 1;
            s->has_failed = 0;
            s->active_tester = s->moip.tester;
            s->last_used_ms = sdata_clock_ms();
            if (note && note_cap) {
                snprintf(note, note_cap, "mtp03 %02X OK (%s)",
                         (unsigned)s->active_tester,
                         s->moip.proto_gmtp ? "GMTP" : "MOIP");
            }
            return 0;
        }
        last_rc = rc;
        /* -1 or -2 means transport/network down; don't spin all 3 testers */
        if (rc != -3) break;
    }

    s->has_failed = 1;
    s->last_fail_ms = sdata_clock_ms();
    if (note && note_cap) {
        snprintf(note, note_cap, "mtp03 open=%d net=%d", last_rc, s->moip.network);
    }
    return last_rc;
}

static void handle_request(DiagSession *s, int fd, const uint8_t *buf, size_t len)
{
    uint8_t target, count;
    uint16_t timeout_ms;
    char note[96];
    size_t at;
    uint8_t i;

    if (len < WIRE_REQ_HEAD || buf[2] != 'C' || buf[4] != 1u) {
        (void)send_cr_err(fd, 1u, "bad request");
        return;
    }
    if (buf[3] == 'A') {
        (void)send_ca_empty_err(fd);
        return;
    }
    if (buf[3] != 'Q') {
        (void)send_cr_err(fd, 1u, "unknown command");
        return;
    }

    target = buf[5];
    count = buf[6];
    timeout_ms = (uint16_t)(get16(buf + 11) & 0x7fffu);
    if (timeout_ms == 0u) timeout_ms = 1000u;
    if (timeout_ms > 5000u) timeout_ms = 5000u;

    /* Ready check (count == 0) */
    if (count == 0u) {
        note[0] = '\0';
        if (sess_ensure_open(s, note, sizeof(note)) == 0) {
            (void)send_cr(fd, 0u, 0u, (const uint8_t *)note, strlen(note));
        } else {
            (void)send_cr_err(fd, 2u, note);
        }
        return;
    }

    if (count > WIRE_MAX_STEPS) {
        (void)send_cr_err(fd, 1u, "too many steps");
        return;
    }
    if (!sdata_ecu_addr_allowed(target)) {
        (void)send_cr_err(fd, 1u, "broadcast refused");
        return;
    }

    /* Validate all steps strictly read-only BEFORE opening/sending anything */
    at = WIRE_REQ_HEAD;
    for (i = 0u; i < count; ++i) {
        uint8_t slen;
        if (at + 1u > len) {
            (void)send_cr_err(fd, 1u, "truncated step");
            return;
        }
        slen = buf[at++];
        if (slen == 0u || slen > WIRE_MAX_STEP_LEN || at + slen > len) {
            (void)send_cr_err(fd, 1u, "bad step size");
            return;
        }
        if (!sdata_diag_allowed(buf + at, slen)) {
            (void)send_cr_err(fd, 1u, "read-only allowlist refused");
            return;
        }
        at += slen;
    }

    note[0] = '\0';
    if (sess_ensure_open(s, note, sizeof(note)) != 0) {
        (void)send_cr_err(fd, 2u, note);
        return;
    }

    /* Execute steps sequentially; return final step's reply (or first failure) */
    at = WIRE_REQ_HEAD;
    for (i = 0u; i < count; ++i) {
        uint8_t slen = buf[at++];
        const uint8_t *req = buf + at;
        uint8_t nrc = 0u;
        int r;

        at += slen;
        memset(&g_reply_frame, 0, sizeof(g_reply_frame));
        r = sdata_diag_query(&s->moip, &s->cfg, target, req, slen,
                             &g_reply_frame, &nrc, timeout_ms, PENDING_MS);
        s->last_used_ms = sdata_clock_ms();

        if (r == 0) {
            if (i + 1u == count) {
                (void)send_cr(fd, 0u, 0u, g_reply_frame.bytes, g_reply_frame.size);
                return;
            }
            continue;
        }
        if (r == 1) {
            /* Match upstream cfwdiagd: NRC 0x31 on block-clear (2C 03) before define is benign */
            if (req[0] == 0x2cu && req[1] == 0x03u && i + 1u < count) {
                continue;
            }
            (void)send_cr(fd, 1u, nrc, (const uint8_t *)0, 0u);
            return;
        }
        if (r == 2) {
            (void)send_cr(fd, 2u, 0u, (const uint8_t *)0, 0u);
            return;
        }
        /* Transport error: close session so next request reconnects cleanly */
        sess_close(s);
        snprintf(note, sizeof(note), "mtp03 io err ecu=%02X", (unsigned)target);
        (void)send_cr_err(fd, 3u, note);
        return;
    }
}

typedef struct {
    int      fd;
    uint8_t  buf[WIRE_REQ_MAX];
    size_t   have;
} Client;

static Client g_clients[MAX_CLIENTS];

static void client_drop(Client *c)
{
    if (c->fd >= 0) {
        close(c->fd);
        c->fd = -1;
    }
    c->have = 0u;
}

static int make_listener(uint16_t port)
{
    struct sockaddr_in a;
    int one = 1;
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return -1;
    (void)setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    a.sin_addr.s_addr = htonl(0x7f000001UL);
    if (bind(s, (struct sockaddr *)&a, sizeof(a)) != 0 || listen(s, 8) != 0) {
        close(s);
        return -1;
    }
    return s;
}

int main(int argc, char **argv)
{
    DiagSession sess;
    uint16_t listen_port = LISTEN_PORT_DEFAULT;
    uint16_t moip_port = 10200u;
    int use_tcp_test = 0;
    int ls, i;
    uint32_t last_client_ms;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-l") == 0 && i + 1 < argc) {
            listen_port = (uint16_t)strtoul(argv[++i], NULL, 10);
        } else if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            moip_port = (uint16_t)strtoul(argv[++i], NULL, 10);
            use_tcp_test = 1;
        }
    }

    signal(SIGPIPE, SIG_IGN);
    signal(SIGTERM, on_sig);
    signal(SIGINT, on_sig);

    for (i = 0; i < MAX_CLIENTS; ++i) {
        g_clients[i].fd = -1;
        g_clients[i].have = 0u;
    }

    ls = make_listener(listen_port);
    if (ls < 0) {
        /* Another instance already owns the port; exit quietly like upstream cfwdiagd. */
        return 0;
    }

    memset(&sess, 0, sizeof(sess));
    sess.cfg.port = moip_port;
    sess.use_tcp_test = use_tcp_test;
    last_client_ms = sdata_clock_ms();

    while (!g_stop) {
        fd_set rfds;
        struct timeval tv;
        int maxfd = ls;
        int active = 0;
        int r;
        uint32_t now;

        FD_ZERO(&rfds);
        FD_SET(ls, &rfds);
        for (i = 0; i < MAX_CLIENTS; ++i) {
            if (g_clients[i].fd >= 0) {
                FD_SET(g_clients[i].fd, &rfds);
                if (g_clients[i].fd > maxfd) maxfd = g_clients[i].fd;
                ++active;
            }
        }

        tv.tv_sec = 0;
        tv.tv_usec = 500000;
        r = select(maxfd + 1, &rfds, NULL, NULL, &tv);
        now = sdata_clock_ms();

        if (active > 0) {
            last_client_ms = now;
        } else if ((now - last_client_ms) >= IDLE_EXIT_MS) {
            break;
        }
        if (sess.open && (now - sess.last_used_ms) >= IDLE_RELEASE_MS) {
            sess_close(&sess);
        }

        if (r <= 0) continue;

        if (FD_ISSET(ls, &rfds)) {
            int cfd = accept(ls, NULL, NULL);
            if (cfd >= 0) {
                int placed = 0;
                for (i = 0; i < MAX_CLIENTS; ++i) {
                    if (g_clients[i].fd < 0) {
                        g_clients[i].fd = cfd;
                        g_clients[i].have = 0u;
                        placed = 1;
                        last_client_ms = sdata_clock_ms();
                        break;
                    }
                }
                if (!placed) close(cfd);
            }
        }

        for (i = 0; i < MAX_CLIENTS; ++i) {
            Client *c = &g_clients[i];
            ssize_t n;
            uint16_t want;
            if (c->fd < 0 || !FD_ISSET(c->fd, &rfds)) continue;

            n = recv(c->fd, c->buf + c->have, sizeof(c->buf) - c->have, 0);
            if (n <= 0) {
                client_drop(c);
                continue;
            }
            c->have += (size_t)n;

            while (c->have >= 2u) {
                want = get16(c->buf);
                if (want < WIRE_REQ_HEAD || want > WIRE_REQ_MAX) {
                    client_drop(c);
                    break;
                }
                if (c->have < want) break;
                handle_request(&sess, c->fd, c->buf, want);
                if (c->have > want) {
                    memmove(c->buf, c->buf + want, c->have - want);
                }
                c->have -= want;
                last_client_ms = sdata_clock_ms();
            }
        }
    }

    for (i = 0; i < MAX_CLIENTS; ++i) {
        client_drop(&g_clients[i]);
    }
    sess_close(&sess);
    close(ls);
    return 0;
}
