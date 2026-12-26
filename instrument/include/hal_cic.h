#ifndef E84_HAL_CIC_H
#define E84_HAL_CIC_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "f1_types.h"

#define RGB32(r, g, b) (0xFF000000u | ((uint32_t)(r) << 16) | ((uint32_t)(g) << 8) | ((uint32_t)(b)))

/* K-CAN IDs (including backup steering 0x0C8 and gear 0x304) */
#define KCAN_ID_RPM_THR    0x0AAu
#define KCAN_ID_TRQ_BRK    0x0A8u
#define KCAN_ID_WHEELS     0x0CEu
#define KCAN_ID_STEER      0x0C4u
#define KCAN_ID_STEER_ALT  0x0C8u
#define KCAN_ID_SPEED      0x1A0u
#define KCAN_ID_TEMPS      0x1D0u
#define KCAN_ID_GEAR       0x1D2u
#define KCAN_ID_GEAR_ALT   0x304u
#define KCAN_ID_DSC_ACCEL  0x2B3u
#define KCAN_ID_PDC        0x246u

#define UDS_ECU_DME        0x12u
#define UDS_DID_IAT        0xF40Fu
#define UDS_DID_OIL        0x5805u

typedef struct {
    uint16_t can_id;
    uint8_t  dlc;
    uint8_t  data[8];
    uint64_t ts_ms;
} kcan_msg_t;

typedef struct {
    uint8_t  ecu_addr;
    uint8_t  req_len;
    uint8_t  req[8];
    uint8_t  resp_len;
    uint8_t  resp[16];
    uint32_t latency_ms;
} uds_req_t;

typedef enum {
    UDS_OK = 0,
    UDS_BLOCKED_WRITE,
    UDS_TIMEOUT,
    UDS_NEG_RESP
} uds_res_t;

/* Simulated Fujitsu Carmine Graphics HAL + Explicit Display-Layer Yield (D01) */
bool     cic_gfx_init(int32_t w, int32_t h);
void     cic_gfx_shutdown(void);
void     cic_gfx_release_layer(void);
void     cic_gfx_resume_layer(void);
bool     cic_gfx_is_layer_released(void);
uint32_t cic_gfx_layer_release_count(void);
uint32_t cic_gfx_layer_resume_count(void);
void     cic_gfx_begin_frame(void);
void     cic_gfx_mark_dirty(cic_rect_t r);
void     cic_gfx_end_frame(void);
void     cic_gfx_fill_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t argb);
void     cic_gfx_fill_round_rect(int32_t x, int32_t y, int32_t w, int32_t h, int32_t rad, uint32_t argb);
void     cic_gfx_draw_rect_border(int32_t x, int32_t y, int32_t w, int32_t h, int32_t thick, uint32_t argb);
void     cic_gfx_draw_rect_dashed(int32_t x, int32_t y, int32_t w, int32_t h, int32_t dash, uint32_t argb);
void     cic_gfx_draw_circle_outline(int32_t cx, int32_t cy, int32_t r, uint32_t argb);
void     cic_gfx_fill_circle(int32_t cx, int32_t cy, int32_t r, uint32_t argb);
void     cic_gfx_put_pixel(int32_t x, int32_t y, uint32_t argb);
uint32_t cic_gfx_get_pixel(int32_t x, int32_t y);
uint32_t cic_gfx_dirty_count(void);
uint64_t cic_gfx_dirty_pixels(void);
bool     cic_gfx_save_ppm(const char *path);

/* NEC V850 dev-ipc / K-CAN / mtp03 UDS HAL */
bool      cic_bus_init(void);
void      cic_bus_shutdown(void);
bool      cic_bus_poll_kcan(kcan_msg_t *out);
bool      cic_bus_uds_allowlist_ok(const uint8_t *req, uint8_t len);
uds_res_t cic_bus_uds_query(uds_req_t *txn);
double    cic_bus_get_uds_bandwidth_pct(void);
uint64_t  cic_bus_get_drop_count(void);
bool      cic_bus_oob_pdc_active(void);
bool      cic_bus_oob_rev_latched(void);

/* Virtual CIC Host OS & Storage Sandbox HAL */
uint64_t cic_sys_now_ms(void);
bool     cic_sys_check_nor_quota(const char *nor_dir, size_t max_bytes, size_t *out_bytes);
bool     cic_sys_file_exists(const char *path);
bool     cic_sys_write_text(const char *path, const char *txt);
bool     cic_sys_read_text(const char *path, char *buf, size_t sz);
bool     cic_sys_remove(const char *path);

#endif /* E84_HAL_CIC_H */
