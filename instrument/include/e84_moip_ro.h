#ifndef E84_MOIP_RO_H
#define E84_MOIP_RO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define E84_MOIP_DEFAULT_HOST "127.0.0.1"
#define E84_MOIP_DEFAULT_PORT 10200
#define E84_MOIP_TESTER_ADDR  0xF7u
#define E84_MOIP_PAYLOAD_DIAG 0x0001u
#define E84_MOIP_MAX_REQ      8u
#define E84_MOIP_MAX_RESP     256u
#define E84_MOIP_MAX_FRAME    512u

typedef enum {
    E84_MOIP_IDLE = 0,
    E84_MOIP_PENDING,
    E84_MOIP_OK,
    E84_MOIP_NRC,
    E84_MOIP_OTHER,
    E84_MOIP_TIMEOUT,
    E84_MOIP_ERROR
} e84_moip_state_t;

typedef enum {
    E84_MOIP_SUBMIT_OK = 0,
    E84_MOIP_SUBMIT_BUSY,
    E84_MOIP_SUBMIT_REJECTED,
    E84_MOIP_SUBMIT_UNAVAILABLE
} e84_moip_submit_t;

typedef struct {
    e84_moip_state_t state;
    uint8_t  ecu;
    uint8_t  req[E84_MOIP_MAX_REQ];
    uint8_t  req_len;
    uint8_t  resp[E84_MOIP_MAX_RESP];
    size_t   resp_len;
    uint8_t  nrc;
    uint64_t started_ms;
    uint64_t latency_ms;
    unsigned stale_frames;
} e84_moip_result_t;

typedef struct {
    int      fd;
    bool     connected;
    bool     inflight;
    uint32_t timeout_ms;
    e84_moip_result_t cur;
    uint8_t  tx[8 + E84_MOIP_MAX_REQ];
    size_t   tx_len;
    size_t   tx_sent;
    uint8_t  rx[6 + E84_MOIP_MAX_FRAME];
    size_t   rx_len;
} e84_moip_ro_t;

void e84_moip_ro_init(e84_moip_ro_t *client, uint32_t timeout_ms);
bool e84_moip_ro_connect(e84_moip_ro_t *client, const char *host, int port,
                         uint32_t connect_timeout_ms);
void e84_moip_ro_close(e84_moip_ro_t *client);

/* Only 0x1A, 0x21 and 0x22 may ever leave this client. */
bool e84_moip_ro_readonly_sid(uint8_t sid);

e84_moip_submit_t e84_moip_ro_submit(e84_moip_ro_t *client, uint8_t ecu,
                                     const uint8_t *req, uint8_t req_len, uint64_t now_ms);

/* Never blocks. Returns true once per request, when *out holds the final result. */
bool e84_moip_ro_poll(e84_moip_ro_t *client, uint64_t now_ms, e84_moip_result_t *out);

const char *e84_moip_state_name(e84_moip_state_t state);

#endif
