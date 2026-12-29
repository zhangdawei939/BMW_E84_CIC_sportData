#ifndef E84_IOC_INPUT_H
#define E84_IOC_INPUT_H

#include "f1_idrive.h"

typedef enum {
    E84_PDC_UNKNOWN,
    E84_PDC_OFF,
    E84_PDC_LAMP_ONLY,
    E84_PDC_PAGE
} e84_pdc_state_t;

typedef struct {
    bool knob_seen;
    uint16_t knob_position;
    unsigned pressed;
    e84_pdc_state_t pdc;
    uint32_t pdc_ms;
    bool reverse_hint;
} e84_ioc_input_t;

typedef void (*e84_ioc_key_fn)(void *context, idrive_ev_t event);

/* A ch4 read may contain several frames. Active or unrecognized PDC and
 * suspected selector reports set parking_seen even if a later frame is clear. */
bool e84_ioc_input_read(e84_ioc_input_t *input, const uint8_t *data, size_t size,
                        uint32_t now_ms, bool *parking_seen, e84_ioc_key_fn key, void *context);

#endif
