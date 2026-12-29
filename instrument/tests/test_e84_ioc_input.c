#include "e84_ioc_input.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* CH4 frame bodies; add the two-byte read header once per batch. */
static const uint8_t pdc_off[] =
    {13, 0, 0, 0xc0, 0x03, 0x0c, 0x22, 12, 0, 2, 0, 0, 0, 0, 0xfa, 0xde};
static const uint8_t pdc_lamp[] =
    {13, 0, 0, 0xc0, 0x03, 0x0c, 0x22, 12, 0, 2, 0, 0, 1, 0, 0xfa, 0xde};
static const uint8_t pdc_unknown[] =
    {13, 0, 0, 0xc0, 0x03, 0x0c, 0x22, 12, 0, 2, 0, 0, 5, 1, 0xfa, 0xde};
static const uint8_t selector_hint[] =
    {12, 0, 0, 0x05, 0x00, 0x02, 0x28, 12, 0, 1, 0, 0, 0x05, 0xfa, 0xde};
static const uint8_t reverse_hint[] =
    {12, 0, 0, 0x05, 0x00, 0x02, 0x2c, 12, 0, 1, 0, 0, 0x02, 0xfa, 0xde};
static const uint8_t option_down[] =
    {18, 1, 2, 0xe5, 0x01, 0x0c, 0x20, 12, 0, 7, 6, 0,
     0x01, 0x1d, 0xa6, 1, 0, 0, 4, 0xfa, 0xde};

static void count_key(void *context, idrive_ev_t event) {
    unsigned *count = context;
    assert(event == IDRIVE_OPTION);
    ++*count;
}

int main(void) {
    e84_ioc_input_t input = {0};
    uint8_t read[2 + sizeof(option_down) + sizeof(pdc_off) + sizeof(pdc_unknown)] = {0};
    unsigned presses = 0;
    bool parking = false;

    memcpy(read + 2, option_down, sizeof(option_down));
    memcpy(read + 2 + sizeof(option_down), pdc_off, sizeof(pdc_off));
    const size_t with_off = 2 + sizeof(option_down) + sizeof(pdc_off);
    assert(!e84_ioc_input_read(&input, read, with_off - 1, 1, &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_UNKNOWN && presses == 0 && !parking);
    assert(e84_ioc_input_read(&input, read, with_off, 2, &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_OFF && presses == 1 && !parking);

    memcpy(read + with_off, selector_hint, sizeof(selector_hint));
    assert(e84_ioc_input_read(&input, read, with_off + sizeof(selector_hint), 3,
                              &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_OFF && presses == 1 && parking && input.reverse_hint);
    parking = false;
    input.reverse_hint = false;
    memcpy(read + with_off, reverse_hint, sizeof(reverse_hint));
    assert(e84_ioc_input_read(&input, read, with_off + sizeof(reverse_hint), 4,
                              &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_OFF && presses == 1 && parking && input.reverse_hint);

    parking = false;
    memcpy(read + 2, pdc_unknown, sizeof(pdc_unknown));
    memcpy(read + 2 + sizeof(pdc_unknown), pdc_off, sizeof(pdc_off));
    assert(e84_ioc_input_read(&input, read, 2 + sizeof(pdc_unknown) + sizeof(pdc_off), 5,
                              &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_OFF && parking);

    parking = false;
    memcpy(read + 2, pdc_lamp, sizeof(pdc_lamp));
    assert(e84_ioc_input_read(&input, read, 2 + sizeof(pdc_lamp), 6,
                              &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_LAMP_ONLY && parking);
    parking = false;
    assert(e84_ioc_input_read(&input, read, 2 + sizeof(pdc_lamp), 7,
                              &parking, count_key, &presses));
    assert(input.pdc == E84_PDC_LAMP_ONLY && !parking);
    puts("IOC input: malformed/coalesced reads, selector hints, PDC, and OPTION edge passed");
    return 0;
}
