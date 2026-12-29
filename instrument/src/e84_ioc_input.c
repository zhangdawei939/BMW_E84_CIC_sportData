#include "e84_ioc_input.h"

enum { CH4_HEADER = 12, CH4_TRAILER = 2 };

static size_t frame_size(const uint8_t *frame, size_t available) {
    if (available < CH4_HEADER + CH4_TRAILER) return 0;
    unsigned payload_size = frame[9];
    size_t size = CH4_HEADER + payload_size + CH4_TRAILER;
    if (size > available || payload_size > 244u || frame[0] != payload_size + 11u ||
        frame[5] > 0x0fu || frame[size - 2] != 0xfau || frame[size - 1] != 0xdeu) return 0;
    return size;
}

static void decode_key(e84_ioc_input_t *input, unsigned function, const uint8_t *p,
                       e84_ioc_key_fn key, void *context) {
    if (p[0] != 0x01u || p[1] != 0x1du) return;
    if (function == 0x0c10u && p[5] == 0x1eu && p[6] == 0) {
        uint16_t position = (uint16_t)((p[3] << 8) | p[4]);
        if (input->knob_seen) {
            unsigned delta = (uint16_t)(position - input->knob_position);
            if (delta == 1) key(context, IDRIVE_CW);
            if (delta == UINT16_MAX) key(context, IDRIVE_CCW);
        }
        input->knob_position = position;
        input->knob_seen = true;
        return;
    }
    if (function != 0x0c20u || p[3] > 1 || p[4] != 0) return;
    idrive_ev_t ev = IDRIVE_NONE;
    if (p[5] == 0x1eu && p[6] == 0x01u) ev = IDRIVE_PUSH;
    if (p[5] == 0 && p[6] == 0x04u) ev = IDRIVE_OPTION;
    if (p[5] == 0 && p[6] == 0x02u) ev = IDRIVE_BACK;
    if (ev == IDRIVE_NONE) return;
    unsigned bit = 1u << (unsigned)ev;
    if (p[3] == 0) {
        input->pressed &= ~bit;
    } else if (!(input->pressed & bit)) {
        input->pressed |= bit;
        key(context, ev);
    }
}

bool e84_ioc_input_read(e84_ioc_input_t *input, const uint8_t *data, size_t size,
                        uint32_t now_ms, bool *parking_seen, e84_ioc_key_fn key, void *context) {
    /* The on-car read starts with the two-byte IOC read header. Subsequent
     * frames in the same read start directly with the length byte. */
    if (size < 2) return false;
    size_t offset = 2;
    if (offset == size) return false;
    while (offset < size) {
        size_t length = frame_size(data + offset, size - offset);
        if (!length) return false;
        offset += length;
    }

    for (offset = 2; offset < size;) {
        const uint8_t *frame = data + offset;
        const uint8_t *p = frame + CH4_HEADER;
        unsigned plen = frame[9];
        unsigned function = (unsigned)((frame[5] << 8) | frame[6]);
        if (frame[3] == 0xc0u && frame[4] == 0x03u && function == 0x0c22u) {
            e84_pdc_state_t state = E84_PDC_UNKNOWN;
            if (plen == 2 && p[0] == 0 && p[1] == 0) state = E84_PDC_OFF;
            if (plen == 2 && p[0] == 1 && p[1] == 0) state = E84_PDC_LAMP_ONLY;
            if (plen == 2 && p[0] == 1 && p[1] == 1) state = E84_PDC_PAGE;
            if (state == E84_PDC_UNKNOWN || state == E84_PDC_PAGE || (state == E84_PDC_LAMP_ONLY &&
                    input->pdc != E84_PDC_LAMP_ONLY)) *parking_seen = true;
            input->pdc = state;
            input->pdc_ms = now_ms;
        } else if (frame[3] == 0x05u && frame[4] == 0x00u && plen == 1 &&
                   (function == 0x0228u || (function == 0x022cu && p[0] == 0x02u))) {
            /* E84 0x228 accompanies selector changes; 0x22C/02 accompanies
             * reverse on F13. These can only yield, never certify non-R. */
            *parking_seen = true;
            input->reverse_hint = true;
        } else if (frame[3] == 0xe5u && frame[4] == 0x01u && plen == 7) {
            decode_key(input, function, p, key, context);
        }
        offset += CH4_HEADER + plen + CH4_TRAILER;
    }
    return true;
}
