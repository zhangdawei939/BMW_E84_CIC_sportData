#ifndef E84_F1_TYPES_H
#define E84_F1_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define CIC_SCREEN_W      1280
#define CIC_SCREEN_H      480
#define CIC_SAFE_X        24
#define CIC_SAFE_Y        14
#define CIC_SAFE_W        1232
#define CIC_SAFE_H        452

#define F1_RPM_SEGS       36
#define F1_TORQUE_SEGS    20

/* DSC CDS invalid sentinel for E84 2WD missing longitudinal sensor */
#define DSC_ACCEL_SENTINEL_RAW 65535u

typedef enum {
    BUS_MODE_PASSIVE_KCAN = 0,
    BUS_MODE_HYBRID_UDS   = 1
} bus_mode_t;

typedef enum {
    GEAR_UNKNOWN = 0,
    GEAR_P,
    GEAR_R,
    GEAR_N,
    GEAR_D,   /* D1..D8 */
    GEAR_S,   /* S1..S8 (never DS) */
    GEAR_M,   /* M1..M8 */
    GEAR_PN   /* ambiguous diagnostic fallback */
} gear_mode_t;

typedef enum {
    DZONE_RPM_BAR = 0,  /* D01: Top 36-seg RPM bar */
    DZONE_SPEED,        /* D02: Top-left SPEED */
    DZONE_GFORCE,       /* D03: Top-mid-left G-FORCE dot + cur + max */
    DZONE_THR,          /* D04: Mid-left THR bar + % */
    DZONE_BRK,          /* D05: Mid-left BRK solid red status lamp + ON/OFF */
    DZONE_STEER,        /* D06: Bot-left STEER slider + deg (wheel icon static) */
    DZONE_GEAR,         /* D07: Center giant GEAR + mode box */
    DZONE_TORQUE,       /* D08: Top-right 20-seg TORQUE bar + Nm */
    DZONE_COOLANT,      /* D09: Mid-right-left COOLANT 3-digit */
    DZONE_OIL,          /* D10: Mid-right-right OIL 3-digit */
    DZONE_IAT,          /* D11: Bot-right-left IAT 3-digit (1 Hz UDS) */
    DZONE_RPM_NUM,      /* D12: Bot-right-right RPM numeric */
    DZONE_COUNT
} f1_zone_id_t;

typedef struct {
    int32_t x, y, w, h;
} cic_rect_t;

typedef struct {
    int16_t  value_c;
    bool     valid;
    uint64_t updated_ms;
} temp_slot_t;

/* Fixed-size snapshot stored inside the Lock-Free Double-Buffer Memory Pool (zero malloc) */
typedef struct {
    uint64_t snapshot_ms;

    /* High-frequency passive K-CAN */
    uint16_t rpm;
    bool     rpm_valid;
    uint64_t rpm_updated_ms;

    uint8_t  thr_pct;           /* 0..100% from 0x0AA */
    bool     thr_valid;
    uint64_t thr_updated_ms;

    bool     brk_active;        /* 0/1 switch from 0x0A8 -> solid red status bar */
    bool     brk_valid;
    uint64_t brk_updated_ms;

    uint16_t speed_kmh;         /* 0x1A0 */
    bool     speed_valid;
    uint64_t speed_updated_ms;

    int16_t  steer_deg_x10;     /* 0x0C4/0x0C8, 0.1 deg */
    bool     steer_valid;
    uint64_t steer_updated_ms;

    int16_t  torque_raw_nm;     /* 0x0A8 */
    int32_t  torque_ema_x10;    /* fixed-point Nm * 10 */
    bool     torque_valid;
    uint64_t torque_updated_ms;

    /* G-Force (0.01 G fixed-point): DSC sensor + 0x0CE wheel-speed fallback when sentinel 65535 */
    int16_t  g_lat_x100;
    int16_t  g_lon_x100;
    uint16_t g_total_x100;
    uint16_t g_max_x100;
    bool     g_lon_used_fallback;
    bool     g_valid;
    uint64_t g_updated_ms;

    /* Event-driven Gear (D1-D8, S1-S8, M1-M8, P, R, N) */
    gear_mode_t gear_mode;
    uint8_t     gear_num;
    bool        gear_valid;
    uint64_t    gear_updated_ms; /* monotonic time of the last independent gear sample, not the SHM heartbeat */

    /* Slow temps (1-2 Hz passive 0x1D0 + 1 Hz read-only UDS IAT) */
    temp_slot_t coolant;
    temp_slot_t oil;
    temp_slot_t iat;

    /* Reverse PDC yield */
    bool     pdc_active;
    bool     reverse_latched;
    uint64_t pdc_updated_ms;
} telemetry_snapshot_t;

#endif /* E84_F1_TYPES_H */
