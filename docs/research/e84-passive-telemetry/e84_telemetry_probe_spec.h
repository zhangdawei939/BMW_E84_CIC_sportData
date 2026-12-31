/*
 * e84_telemetry_probe_spec.h
 *
 * Directly compilable C99 interface specification for an in-process read-only
 * / subscription telemetry probe on BMW E84 X1 CIC HIGH:
 *   Firmware : B1203-490-1143A Build 72 / Rev 66393 (CicHighAsn, QNX 6.3.2 SH-4 LE)
 *   HmiMain  : ET_EXEC (non-PIE fixed base 0x08040000),
 *              SHA-256 0b767b6842e976bfb17f54328293d969b11a22ffab9855546896cebc77964a1d
 *   ndr      : /usr/bin/ndr (main_ifs), resource manager /dev/ndr/{name,id}
 *
 * Evidence tags used throughout this header:
 *   PROVEN   - Directly confirmed by SH-4 disassembly / symbol table / live capture.
 *   INFERRED - Strongly supported by consumers or cross-checks; verify on-car.
 *   UNKNOWN  - Not provable from static firmware alone; probe and log on-car.
 *
 * IMPORTANT SAFETY / USAGE CONSTRAINTS:
 *   1. CPxyVehicle (FBlock 0x05) subscription calls HmiMain's existing
 *      MOST Notification.Set path (vtable[13] @ 0x08d26b54). It does NOT open
 *      /dev/ipc/ioc/ch4 directly and does NOT bypass vehicle safety interlocks.
 *   2. /dev/ndr/name and /dev/ndr/id are pure POSIX read/select endpoints
 *      served by ndr (no custom devctl required). Open with O_RDONLY | O_NONBLOCK.
 *   3. Do NOT treat CGearBox values 0x01 / 0x03 / 0x05 as PROVEN until checked
 *      on the live vehicle. Only 0x02 == Reverse is PROVEN.
 *   4. Only probe inside a matching B1203-490-1143A Build 72 HmiMain binary
 *      (verify build / binary identity before dereferencing fixed ET_EXEC VAs).
 */

#ifndef E84_TELEMETRY_PROBE_SPEC_H
#define E84_TELEMETRY_PROBE_SPEC_H

#include <stddef.h>
#include <stdint.h>

#ifdef E84_PROBE_WITH_POSIX
#include <fcntl.h>
#include <unistd.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * 1. HmiMain.elf Fixed-Base Memory Map & Key Addresses (PROVEN)
 *    Non-PIE ET_EXEC (e_type=2, e_machine=42 SH4, e_entry=0x081f5bc0).
 *    PT_LOAD[0]: va=0x08040000 filesz=0x0114a980 RX
 *    PT_LOAD[1]: va=0x0918b980 filesz=0x0017a098 RW
 *    DT_PLTGOT : 0x09273164
 * ========================================================================= */

#define E84_HMIMAIN_RX_BASE         0x08040000UL
#define E84_HMIMAIN_RX_SIZE         0x0114a980UL
#define E84_HMIMAIN_RW_BASE         0x0918b980UL
#define E84_HMIMAIN_ENTRY           0x081f5bc0UL
#define E84_HMIMAIN_PLTGOT          0x09273164UL

/* Globals (PROVEN via .dynsym / DT_RELA R_SH_GLOB_DAT) */
#define E84_VA_CPXY_VEHICLE_CLASSINFO      0x092fbc08UL /* sz=4  */
#define E84_VA_CPXY_VEHICLE_FACTORY        0x092fbc0cUL /* sz=8  */
#define E84_VA_CPXY_VEHICLE_INSTID_CHAMP2  0x092fbc14UL /* sz=20 */
#define E84_VA_SVC_CREATED_PROXIES         0x092fc550UL /* sz=24, CSvcFactory::m_CreatedProxies */
#define E84_VA_ACTIVE_NOTIF_COUNT          0x0923d3bcUL /* g_iNumberOfActiveNotifications */
#define E84_VA_VTV_CPXY_VEHICLE            0x09239458UL /* _ZTV11CPxyVehicle */
#define E84_VA_VTV_SVC_FUNC_PROXY          0x0923d3c0UL /* _ZTV17CSvcFunctionProxy */

/* Key functions (PROVEN via disassembly) */
#define E84_VA_FN_PROXY_IS_VALID           0x08d267d0UL /* int (const void *subobj) */
#define E84_VA_FN_PROXY_ADD_DATA_LISTENER  0x08d26888UL /* LOW-LEVEL: see ABI note below! */
#define E84_VA_FN_PROXY_REM_DATA_LISTENER  0x08d269d4UL /* int (void *sub_p50, void *obs, uintptr_t pfn, int32_t delta) */
#define E84_VA_FN_PROXY_REQ_NOTIFICATION   0x08d26b54UL /* vtable[13] -> MOST Notification.Set */
#define E84_VA_FN_WRAP_ADD_DATA_LISTENER   0x08e26030UL /* SAFE 4-reg wrapper: (subobj, obs, pfn, delta) */
#define E84_VA_FN_WRAP_REM_DATA_LISTENER   0x08e0923cUL /* SAFE 4-reg wrapper: (subobj, obs, pfn, delta) */
#define E84_VA_FN_LIST_ADD_STATUS          0x08d7a954UL /* secondary list (+0x70) */
#define E84_VA_FN_LIST_REM_STATUS          0x08d7a9bcUL /* secondary list (+0x70) */
#define E84_VA_FN_FACTORY_FIND_OR_CREATE   0x08d24708UL /* allocates if absent; prefer passive list walk */

/* CPxyBase & CSvcFunctionProxy struct offsets (PROVEN) */
#define E84_CPXY_VEHICLE_SIZE              0x538cUL     /* 21388 bytes */
#define E84_CPXY_VEHICLE_FBLOCK_ID         0x05U
#define E84_CPXY_VEHICLE_INST_ID_DEFAULT   0x00U

#define E84_CPXY_BASE_OFF_NODE_ADDR        0x38UL       /* uint16_t, init 0xffff */
#define E84_CPXY_BASE_OFF_FBLOCK_ID        0x3aUL       /* uint8_t  (0x05 for CPxyVehicle) */
#define E84_CPXY_BASE_OFF_INST_ID          0x3bUL       /* uint8_t  (0x00 for CPxyVehicle) */
#define E84_CPXY_BASE_OFF_CONN_STATE       0x58UL       /* uint32_t (2 == connected, checked @ 0x8d26b88) */

#define E84_SUB_OFF_VTABLE                 0x00UL       /* void ** ([12]=notify, [13]=notif_set, [14]=notif_clr) */
#define E84_SUB_OFF_PARENT                 0x14UL       /* CPxyBase *m_parent */
#define E84_SUB_OFF_FKT_ID                 0x1cUL       /* uint16_t m_fktId */
#define E84_SUB_OFF_DATA_LISTENERS         0x50UL       /* CEventList head; +(0x0c) = back-ptr to subobj */
#define E84_SUB_OFF_DATA_LIST_OWNER        0x5cUL       /* void *back_ptr == subobj */
#define E84_SUB_OFF_VALID                  0x64UL       /* uint32_t m_valid (returned by 0x08d267d0) */
#define E84_SUB_OFF_TIMER_ID               0x68UL       /* int32_t  m_timerId (-1 if inactive) */
#define E84_SUB_OFF_TIMEOUT_MS             0x6cUL       /* uint32_t timeout (init 16000 ms) */
#define E84_SUB_OFF_STATUS_LISTENERS       0x70UL       /* CEventList head (used by CCdsProperty::slot[2]) */
#define E84_SUB_OFF_PAYLOAD                0x7cUL       /* first parsed payload member */

/* =========================================================================
 * 2. CPxyVehicle Singleton Lookup & Direct Subscription ABI (PROVEN)
 *
 * Passive walk of CSvcFactory::m_CreatedProxies (0x092fc550):
 *   List node layout (proven from 0x08d24ab4 begin / 0x08d24ac4 next+deref):
 *     +0x00: next node pointer (NULL-terminated per 0x08d24a36)
 *     +0x04: prev / link word
 *     +0x08: CPxyBase *proxy
 *
 * GCC 3.x SH-4 Itanium PMF callback ABI (proven from 0x08b5e85c..0x08b5e880):
 *   When pmf_pfn is EVEN (normal C function pointer on SH-4):
 *     ((void (*)(void *obs_adj, void *subobj))pmf_pfn)((char *)obs + pmf_delta, subobj);
 *   Passing pmf_delta == 0 lets a plain C function serve as the listener.
 *
 * CRITICAL CALLING-CONVENTION NOTE (proven from 0x08e26030 & 0x08d26888):
 *   - 0x08d26888 expects r4=sub+0x50, r5=obs, r6=key(=obs), r7=ignored,
 *     stack[0]=pmf_pfn, stack[1]=pmf_delta.
 *   - 0x08e26030 wraps 0x08d26888 into a clean 4-register call:
 *       r4=subobj, r5=obs, r6=pmf_pfn, r7=pmf_delta.
 *   - 0x08e0923c wraps 0x08d269d4 into a clean 4-register call:
 *       r4=subobj, r5=obs, r6=pmf_pfn, r7=pmf_delta.
 *   Always prefer the two 4-register wrappers below to avoid struct-splitting
 *   differences between compiler versions.
 *
 * Direct subscription on sub+0x50 registers the callback AND sends MOST
 * Notification.Set when listener count transitions 0 -> 1, bypassing
 * CCdsProperty's 0x4e66/0x4e67 coding gate.
 * ========================================================================= */

typedef struct E84ProxyListNode {
    struct E84ProxyListNode *next; /* +0x00 */
    struct E84ProxyListNode *prev; /* +0x04 */
    void *proxy;                   /* +0x08 */
} E84ProxyListNode;

typedef struct E84Sh4Pmf {
    uintptr_t pfn;   /* even = plain fn ptr; odd = (vtable_byte_off | 1) */
    int32_t   delta; /* added to observer ptr before dispatch */
} E84Sh4Pmf;

typedef void (*e84_proxy_cb_t)(void *ctx, void *subobj);
typedef int  (*e84_wrap_listener_fn_t)(void *subobj, void *obs,
                                       uintptr_t pmf_pfn, int32_t pmf_delta);
typedef int  (*e84_is_valid_fn_t)(const void *subobj);

/* Passive read-only lookup; never allocates or mutates HmiMain state.
 * Call only on HmiMain's thread (or with HmiMain proxy lifecycle paused). */
static inline void *e84_find_proxy_by_fblock(uint8_t fblock_id, uint8_t inst_id,
                                             int match_any_inst) {
    E84ProxyListNode *const *head_ptr =
        (E84ProxyListNode *const *)(uintptr_t)E84_VA_SVC_CREATED_PROXIES;
    E84ProxyListNode *node = *head_ptr;
    while (node != NULL) {
        const uint8_t *p = (const uint8_t *)node->proxy;
        if (p != NULL && p[E84_CPXY_BASE_OFF_FBLOCK_ID] == fblock_id &&
            (match_any_inst || p[E84_CPXY_BASE_OFF_INST_ID] == inst_id)) {
            return node->proxy;
        }
        node = node->next;
    }
    return NULL;
}

static inline void *e84_find_cpxy_vehicle(void) {
    void *p = e84_find_proxy_by_fblock(E84_CPXY_VEHICLE_FBLOCK_ID,
                                       E84_CPXY_VEHICLE_INST_ID_DEFAULT, 0);
    if (p == NULL) {
        p = e84_find_proxy_by_fblock(E84_CPXY_VEHICLE_FBLOCK_ID, 0, 1);
    }
    return p;
}

static inline uint32_t e84_proxy_conn_state(const void *cpxy_base) {
    if (cpxy_base == NULL) return 0U;
    return *(const uint32_t *)((const uint8_t *)cpxy_base + E84_CPXY_BASE_OFF_CONN_STATE);
}

static inline void *e84_vehicle_subobj(void *cpxy_vehicle, uint32_t sub_off) {
    if (cpxy_vehicle == NULL) return NULL;
    return (uint8_t *)cpxy_vehicle + sub_off;
}

static inline int e84_subobj_is_valid(const void *subobj) {
    if (subobj == NULL) return 0;
    return *(const uint32_t *)((const uint8_t *)subobj + E84_SUB_OFF_VALID) != 0U;
}

static inline uint16_t e84_subobj_fkt_id(const void *subobj) {
    if (subobj == NULL) return 0U;
    return *(const uint16_t *)((const uint8_t *)subobj + E84_SUB_OFF_FKT_ID);
}

static inline int e84_subobj_subscribe(void *subobj, void *ctx, e84_proxy_cb_t cb) {
    e84_wrap_listener_fn_t fn =
        (e84_wrap_listener_fn_t)(uintptr_t)E84_VA_FN_WRAP_ADD_DATA_LISTENER;
    if (subobj == NULL || ctx == NULL || cb == NULL) return 0;
    return fn(subobj, ctx, (uintptr_t)cb, 0);
}

static inline int e84_subobj_unsubscribe(void *subobj, void *ctx, e84_proxy_cb_t cb) {
    e84_wrap_listener_fn_t fn =
        (e84_wrap_listener_fn_t)(uintptr_t)E84_VA_FN_WRAP_REM_DATA_LISTENER;
    if (subobj == NULL || ctx == NULL || cb == NULL) return 0;
    return fn(subobj, ctx, (uintptr_t)cb, 0);
}

/* =========================================================================
 * 3. CPxyVehicle Subobject Offsets & Parsed Member Layouts (PROVEN)
 *    All subobject offsets are relative to CPxyVehicle* (size 0x538c).
 *    Wire stream endianness: BIG-ENDIAN (_Z10readUInt16P10IHmiStreamRt @ 0x08d7f4c0).
 *    Parsed struct fields live at (subobj + 0x7c + ...) in native SH-4 LE order.
 * ========================================================================= */

#define E84_VEH_OFF_HAND_BRAKE_LIGHT          0x0a3cUL /* 0x210 CHandBrakeLight (used w/ 0x228==3) */
#define E84_VEH_OFF_CAR_SPEED                 0x0bdcUL /* 0x221 CCarSpeed */
#define E84_VEH_OFF_GEAR_BOX                  0x0e74UL /* 0x228 CGearBox */
#define E84_VEH_OFF_ENGINE_STATUS             0x0ff4UL /* 0x22b CEngineStatus */
#define E84_VEH_OFF_REVERSE_GEAR              0x1074UL /* 0x22c CReverseGear */
#define E84_VEH_OFF_OIL_DIPSTICK              0x1194UL /* 0x22e COilDipstick */
#define E84_VEH_OFF_OIL_DIPSTICK2             0x121cUL /* 0x22f COilDipstick2 */
#define E84_VEH_OFF_ACCEL_VEHICLE             0x18c8UL /* 0x500 CAccelerationVehicle */
#define E84_VEH_OFF_ANGULAR_VELOCITY          0x194cUL /* 0x501 CAngularVelocity */
#define E84_VEH_OFF_STEERING_WHEEL_ANGLE      0x1a54UL /* 0x505 CSteeringWheelAngle */
#define E84_VEH_OFF_STEERING_ANGLE_DRIVER     0x1be8UL /* 0x620 CSteeringAngleDriver */
#define E84_VEH_OFF_CAR_SPEED2                0x1c70UL /* 0x621 CCarSpeed2 */
#define E84_VEH_OFF_LONG_ACCEL_MASS_CENTER    0x1cf0UL /* 0x622 CLongitudinalAccelerationMassCenter */
#define E84_VEH_OFF_LAT_ACCEL_MASS_CENTER     0x1d70UL /* 0x623 CLateralAccelerationMassCenter */
#define E84_VEH_OFF_YAW_VELOCITY_VEHICLE      0x1df0UL /* 0x624 CYawVelocityVehicle */
#define E84_VEH_OFF_WHEEL_SPEED               0x2120UL /* 0x712 CWheelSpeed */
#define E84_VEH_OFF_TYRE_PRESSURE             0x263cUL /* 0xc02 CTyrePressure */
#define E84_VEH_OFF_TYRE_TEMPERATURE          0x28b0UL /* 0xc09 CTyreTemperature */
#define E84_VEH_OFF_VEHICLE_DYNAMIC           0x3938UL /* 0xc73 CVehicleDynamic */
#define E84_VEH_OFF_VEHICLE_DYN_ENG_SCALING   0x3b68UL /* 0xc7a CVehicleDynamicEngineScaling */
#define E84_VEH_OFF_VEHICLE_DYN_ENGINE        0x3bf8UL /* 0xc7b CVehicleDynamicEngine */
#define E84_VEH_OFF_ENGINE_TEMPERATURE        0x487cUL /* 0xcb8 CEngineTemperature */
#define E84_VEH_OFF_ANGLE_ACCEL_PEDAL         0x48fcUL /* 0xcb9 CAngleAcceleratorPedal */
#define E84_VEH_OFF_ENGINE_SPEED              0x4b88UL /* 0xcbe CEngineSpeed */
#define E84_VEH_OFF_GEAR_INDICATOR            0x4d0cUL /* 0xcc2 CGearIndicator */
#define E84_VEH_OFF_ACTUAL_VALUE_TORQUE       0x510cUL /* 0xccb CActualValueTorque */
#define E84_VEH_OFF_ACTUAL_VALUE_MAX_TORQUE   0x518cUL /* 0xccc CActualValueMaxTorque */
#define E84_VEH_OFF_BRAKE_PRESSURE            0x528cUL /* 0xcce CBrakePressure */
#define E84_VEH_OFF_CONTACT_BRAKEPEDAL_DME    0x530cUL /* 0xccf CContactBrakepedalDME */

/*
 * Parsed member offsets relative to each subobject pointer (PROVEN):
 *
 *  FktID  Name                         SubOff   Members (offset: type [wire range])
 *  -----  ---------------------------  -------  ---------------------------------------------------------
 *  0x210  CHandBrakeLight              0x0a3c   +0x7c: u32 (0..3; ==2 checked w/ CGearBox==3 @ 0x8296220)
 *  0x221  CCarSpeed                    0x0bdc   +0x7c: u16be   (parse=0x8cd397c, Get=0x8cd38be)
 *  0x228  CGearBox                     0x0e74   +0x7c: u32     (0..15, 4-bit; parse=0x8cd4188, Get=0x8cd40c4)
 *  0x22b  CEngineStatus                0x0ff4   +0x7c: u32     (0..3,  2-bit; parse=0x8cd4550, Get=0x8cd44a0)
 *  0x22c  CReverseGear                 0x1074   +0x7c: u32     (0..3,  2-bit; parse=0x8cd4660, Get=0x8cd45c4)
 *  0x22e  COilDipstick                 0x1194   +0x7c: u16be, +0x80: u32 (0..255), +0x84: u32 (0..15)
 *  0x22f  COilDipstick2                0x121c   +0x7c: u32 (0..3), +0x80: u16 (0..4095), +0x82: u16 (0..4095), +0x84: u32
 *  0x500  CAccelerationVehicle         0x18c8   +0x7c: u16be (hdr), +0x7e: i16be (lat/long*), +0x80: i16be (12-bit signed * 0.025 m/s^2)
 *  0x505  CSteeringWheelAngle          0x1a54   +0x7c: u16be (hdr), +0x7e: i16be (angle), +0x80: u32 (0..3), +0x84: i16be (ang vel)
 *  0x620  CSteeringAngleDriver         0x1be8   +0x7c: u16be (angle; 0xffff=invalid), +0x80: u32 (status), +0x84: u16be (vel; 0xffff=invalid)
 *  0x621  CCarSpeed2                   0x1c70   +0x7c: u16be   (raw >> 6 == 1/64 km/h; PROVEN @ 0x8e276ec)
 *  0x622  CLongitudinalAccelMassCenter 0x1cf0   +0x7c: u16be   (scale UNKNOWN; probe raw)
 *  0x623  CLateralAccelMassCenter      0x1d70   +0x7c: u16be   (scale UNKNOWN; probe raw)
 *  0x624  CYawVelocityVehicle          0x1df0   +0x7c: u16be   (scale UNKNOWN; probe raw)
 *  0x712  CWheelSpeed                  0x2120   +0x7c: u16be (hdr), +0x7e/+0x80/+0x82/+0x84: 4 x i16be (LSB UNKNOWN; probe raw)
 *  0xc02  CTyrePressure                0x263c   +0x7c/+0x7e/+0x80/+0x82: 4 x u16be (0x00a0? check raw on-car)
 *  0xc09  CTyreTemperature             0x28b0   +0x7c/+0x7e/+0x80/+0x82: 4 x u16be (scale UNKNOWN; probe raw)
 *  0xc73  CVehicleDynamic              0x3938   +0x7c/+0x80/+0x84/+0x88: 4 x u32 (4-bit 0..15)
 *  0xc7a  CVehicleDynamicEngineScaling 0x3b68   +0x7c/+0x80: 2 x u32 (0..15), +0x84/+0x88: 2 x u32 (0..255), +0x8c/+0x8e: 2 x u16
 *  0xc7b  CVehicleDynamicEngine        0x3bf8   +0x7c: u8, +0x7d: u8
 *  0xcb8  CEngineTemperature           0x487c   +0x7c: u8 (b0-48 degC coolant), +0x7d: u8 (b1-48 degC oil INFERRED)
 *  0xcb9  CAngleAcceleratorPedal       0x48fc   +0x7c: u8 (raw * 0.39063 %; PROVEN @ 0x8e27274)
 *  0xcbe  CEngineSpeed                 0x4b88   +0x7c: u16be (raw >> 2 RPM; PROVEN @ 0x8e285d0)
 *  0xcc2  CGearIndicator               0x4d0c   +0x7c: u32 (0..3, 2-bit)
 *  0xccb  CActualValueTorque           0x510c   +0x7c: i16be (wire [-32768..32767]; see shlr note below!)
 *  0xccc  CActualValueMaxTorque        0x518c   +0x7c: i16be (wire [-2048..2047]; see shlr note below!)
 *  0xcce  CBrakePressure               0x528c   +0x7c/+0x7d/+0x7e/+0x7f: 4 x u8 (note: E-series may omit/zero!)
 *  0xccf  CContactBrakepedalDME        0x530c   +0x7c: u32 (0..7, 3-bit)
 */

/* Helper reads on parsed subobject memory (returns 0 if invalid) */
static inline int e84_sub_read_u8(const void *subobj, uint32_t off, uint8_t *out) {
    if (!e84_subobj_is_valid(subobj)) return 0;
    *out = *((const uint8_t *)subobj + off);
    return 1;
}

static inline int e84_sub_read_u16(const void *subobj, uint32_t off, uint16_t *out) {
    if (!e84_subobj_is_valid(subobj)) return 0;
    *out = *(const uint16_t *)((const uint8_t *)subobj + off);
    return 1;
}

static inline int e84_sub_read_i16(const void *subobj, uint32_t off, int16_t *out) {
    if (!e84_subobj_is_valid(subobj)) return 0;
    *out = *(const int16_t *)((const uint8_t *)subobj + off);
    return 1;
}

static inline int e84_sub_read_u32(const void *subobj, uint32_t off, uint32_t *out) {
    if (!e84_subobj_is_valid(subobj)) return 0;
    *out = *(const uint32_t *)((const uint8_t *)subobj + off);
    return 1;
}

/* Big-endian wire helpers (for raw MOST / ch4 payloads) */
static inline uint16_t e84_be16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static inline int16_t e84_be16s(const uint8_t *p) {
    return (int16_t)e84_be16(p);
}

/* =========================================================================
 * 4. Verified Scaling Functions (PROVEN constants from HmiMain.elf)
 * ========================================================================= */

/* 0x500 CAccelerationVehicle: 12-bit signed sign-extension @ 0x8e270ce..0x8e27108,
 * constant @ 0x8e27188 = 0.025 (m/s^2 per LSB). */
static inline int16_t e84_signext_12bit(int16_t raw) {
    if (raw > 0x07ff) {
        return (int16_t)((uint16_t)raw | 0xf000U);
    }
    return raw;
}

static inline double e84_scale_accel_0x500_mps2(int16_t raw) {
    return (double)e84_signext_12bit(raw) * 0.025;
}

/* 0x620 CSteeringAngleDriver: constants @ 0x8e299b4..0x8e299cc (PROVEN).
 * Invalid sentinel: raw == 0xffff. */
static inline int e84_scale_steering_0x620_deg(uint16_t raw, double *out_deg) {
    if (raw == 0xffffU) return 0;
    *out_deg = (double)raw * 0.04395 - 1440.11;
    return 1;
}

static inline int e84_scale_steering_vel_0x620_degps(uint16_t raw, double *out_degps) {
    if (raw == 0xffffU) return 0;
    *out_degps = (double)raw * 0.08789 - 2879.9;
    return 1;
}

/* 0x621 CCarSpeed2: PROVEN @ 0x8e276ec (extu.w; shld #-6) == 1/64 km/h. */
static inline double e84_scale_speed_0x621_kmh(uint16_t raw) {
    return (double)raw / 64.0;
}

static inline uint16_t e84_scale_speed_0x621_kmh_int(uint16_t raw) {
    return (uint16_t)(raw >> 6);
}

/* 0xcb8 CEngineTemperature: PROVEN @ 0x8e2877a..0x8e28790 (u8 - 48 degC).
 * b0 = coolant (PROVEN in CCdsProperty); b1 = oil temp (INFERRED, verify on-car). */
static inline int e84_scale_engine_temp_0xcb8_c(uint8_t raw) {
    return (int)raw - 48;
}

/* 0xcb9 CAngleAcceleratorPedal: PROVEN @ 0x8e27274 = 0.39063 (% per LSB). */
static inline double e84_scale_accel_pedal_0xcb9_pct(uint8_t raw) {
    return (double)raw * 0.39063;
}

/* 0xcbe CEngineSpeed: PROVEN @ 0x8e285d0 (extu.w; shlr2) == raw / 4 RPM. */
static inline uint16_t e84_scale_rpm_0xcbe(uint16_t raw) {
    return (uint16_t)(raw >> 2);
}

/* 0xccb CActualValueTorque / 0xccc CActualValueMaxTorque:
 * parse() validates signed ranges [-32768..32767] and [-2048..2047] via 0x8d2ad94,
 * while CCdsProperty (@ 0x8e288f2 and 0x8e283d6) executes `shlr r1` (unsigned >> 1).
 * Verify signedness of negative engine braking torque on-car before relying on sign! */
static inline uint16_t e84_scale_torque_cds_shlr_nm(uint16_t raw) {
    return (uint16_t)(raw >> 1);
}

static inline double e84_scale_torque_signed_nm(int16_t raw) {
    return (double)raw * 0.5;
}

/* =========================================================================
 * 5. CGearBox (0x228) Enum Mapping (PROVEN vs INFERRED/UNKNOWN)
 *
 * Evidence summary:
 *   - 0x02 = REVERSE (PROVEN):
 *       * CicHighAsnRoot 0x081eb2c6 'RGear active'
 *       * HmiMain CPDCRuekoController::onGearBox (0x086afdac) -> 0x089a73ac
 *       * HmiMain CPDCController::onGearBox     (0x086ab088) -> 0x089a73ac
 *       * E84 V2 live capture: 5732:02 (878 ms before c0:03/c22=0101 PDC ON)
 *   - 0x01 = UNKNOWN / INFERRED Neutral or intermediate:
 *       * Early-return "hold / no PDC change" in both PDC controllers
 *       * E84 V2 live capture: 5672:01 (before R) and 33534:01 (between D and 03)
 *   - 0x03 = INFERRED Park (P):
 *       * Early-return "hold / no PDC change" in both PDC controllers
 *       * CParkingBrakeProvider (0x0829621a..0x0829624c) and 0x085375e6 return TRUE
 *         when ((CHandBrakeLight_0x210 & 3) == 2) || (CGearBox_0x228 == 3)
 *       * E84 V2 live capture ends on 34384:03
 *   - 0x05 = INFERRED Forward Drive (D) (or S/M):
 *       * Calls 0x08900f64(obj, 95, 0) (PDC cancel path) in both PDC controllers
 *       * E84 V2 live capture: 19473:05 (after exiting R)
 *   - All other values (0x00, 0x04, 0x06..0x0f): UNKNOWN; log raw value on-car.
 * ========================================================================= */

typedef enum E84GearBoxRaw {
    E84_GEARBOX_UNKNOWN_00 = 0x00, /* UNKNOWN; hits PDC cancel path */
    E84_GEARBOX_HOLD_01    = 0x01, /* INFERRED (N/interm.); PDC hold; V2: 5672:01, 33534:01 */
    E84_GEARBOX_REVERSE    = 0x02, /* PROVEN: Reverse (R); V2: 5732:02 */
    E84_GEARBOX_PARK_INF   = 0x03, /* INFERRED: Park (P); paired w/ 0x210&3==2; V2: 34384:03 */
    E84_GEARBOX_UNKNOWN_04 = 0x04, /* UNKNOWN; hits PDC cancel path */
    E84_GEARBOX_DRIVE_INF  = 0x05  /* INFERRED: Drive (D); PDC cancel; V2: 19473:05 */
} E84GearBoxRaw;

static inline const char *e84_gearbox_name_debug(uint32_t raw) {
    switch (raw & 0x0fU) {
    case E84_GEARBOX_HOLD_01:   return "HOLD_01_INF_N";
    case E84_GEARBOX_REVERSE:   return "R_PROVEN";
    case E84_GEARBOX_PARK_INF:  return "PARK_03_INF_P";
    case E84_GEARBOX_DRIVE_INF: return "DRIVE_05_INF_D";
    default:                    return "UNKNOWN";
    }
}

/* =========================================================================
 * 6. /dev/ndr/name & /dev/ndr/id Client API & Sensor Structs (ndr, ch5)
 *
 * POSIX interface (PROVEN from ndr io_funcs @ 0x08095c44..0x08096a00):
 *   - Paths: /dev/ndr/name/<sensor_path>  (symlinked to /dev/navi/<sensor_path>)
 *            /dev/ndr/id/<hex_id>         (parsed via strtol(name, &end, 16))
 *   - NO custom devctl required.
 *   - read() in Normal (binary) mode returns the raw struct bytes stored in
 *     CIDNode (getDataPtr @ 0x0804a530, getDataLen @ 0x0804a878, memcpy @ 0x0809759a).
 *   - Blocking read() waits until next sensor update (0x08095eec -> 0x08095fa0);
 *     pass O_NONBLOCK to avoid blocking, or multiplex via select()/poll()
 *     (io_notify @ 0x08096848 delegates to iofunc_notify).
 * ========================================================================= */

/* Sensor IDs from etc/hfs.cfg (PROVEN) */
#define E84_NDR_ID_GYRO_INTERNAL     0x00021000UL
#define E84_NDR_ID_WHEEL_0           0x00021001UL /* emitted by hfs_02_wheel @ 0x8062030 */
#define E84_NDR_ID_WHEEL_1           0x00021002UL /* emitted by hfs_02_wheel @ 0x8062046 */
#define E84_NDR_ID_WHEEL_2           0x00021003UL /* emitted by hfs_02_wheel @ 0x806205c */
#define E84_NDR_ID_WHEEL_3           0x00021004UL /* emitted by hfs_02_wheel @ 0x8062072 */
#define E84_NDR_ID_WHEEL_ALL         0x00021005UL
#define E84_NDR_ID_REVERSE_GEAR      0x00021006UL
#define E84_NDR_ID_TEMPERATURE       0x00021008UL
#define E84_NDR_ID_ACCEL_3D          0x00021009UL

#define E84_NDR_PATH_GYRO            "/dev/ndr/name/sensor/Gyro/InternalGyro"
#define E84_NDR_PATH_WHEEL_ALL       "/dev/ndr/name/sensor/WheelCounter/AllWheels"
#define E84_NDR_PATH_REV_GEAR        "/dev/ndr/name/sensor/ReverseGear"
#define E84_NDR_PATH_TEMP            "/dev/ndr/name/sensor/Temperature"
#define E84_NDR_PATH_ACCEL_3D        "/dev/ndr/name/sensor/Accelerometer/Internal3Daccelerometer"

/* Output structs published by CProcessCh5_hfs handlers (native SH-4 LE).
 * Exact byte sizes PROVEN from trace/publish calls in ndr_hfs_handlers.asm;
 * fields marked INFERRED must be cross-checked against live /dev/ndr dumps. */

/* hfs_01_gyro (r9+0x100, 12 bytes; PROVEN size @ 0x080629b6) */
typedef struct E84NdrGyroSample {
    uint32_t timestamp_ms; /* +0x00: from r9+0xe8 (PROVEN) */
    uint8_t  status_0;     /* +0x04: 0 (PROVEN) */
    uint8_t  status_1;     /* +0x05: 0 (PROVEN) */
    uint16_t raw_cnt;      /* +0x06: raw u16 from ch5 pkt+4 (PROVEN) */
    uint32_t rate_counts;  /* +0x08: delta/dt, inverted as 1024-v if (r9[0xec]&1)==0 (PROVEN) */
} E84NdrGyroSample;

/* hfs_02_wheel (r8+0x190, 20 bytes; PROVEN size @ 0x08061ff6; 4 x 4B? No: 1x4B hdr + 4x4B entries!)
 * Wait: exact offsets verified from 0x08061f00..0x08062004:
 *   r8+0x190 (0x00): uint32_t timestamp_ms (from r8+0xe8)
 *   Each wheel slot is 4 bytes (status_u8, flag_u8, tick_count_u16) at
 *   offsets +0x04..+0x07 (r8+0x194), +0x08..+0x0b (0x198), +0x0c..+0x0f (0x19c),
 *   +0x10..+0x13 (0x1a0). Verify FL/FR/RL/RR bit order (bit 0..3) on-car! */
typedef struct E84NdrWheelEntry {
    uint8_t  valid_flag;   /* 3 when updated, 0 otherwise (PROVEN @ 0x8061f16/0x8062112) */
    uint8_t  reserved;     /* 0 (PROVEN) */
    uint16_t tick_count;   /* cumulative wheel pulse counter from ch5 pkt (PROVEN) */
} E84NdrWheelEntry;

typedef struct E84NdrWheelAllSample {
    uint32_t         timestamp_ms; /* +0x00: from r8+0xe8 */
    E84NdrWheelEntry wheel[4];     /* +0x04, +0x08, +0x0c, +0x10 (wheel order INFERRED) */
} E84NdrWheelAllSample;

/* hfs_03_rev (r8+0x1a4, 8 bytes; PROVEN size @ 0x08061e2e) */
typedef struct E84NdrReverseSample {
    uint32_t timestamp_ms; /* +0x00: from r8+0xbc+0x2c */
    uint8_t  status_0;     /* +0x04: 0 (PROVEN) */
    uint8_t  status_1;     /* +0x05: 0 (PROVEN) */
    uint8_t  rev_active;   /* +0x06: (pkt[0] == 2) ? 1 : 0 (PROVEN @ 0x8061e1e..0x8061e6c) */
    uint8_t  pad;          /* +0x07 */
} E84NdrReverseSample;

#if defined(__GNUC__)
#define E84_PACKED __attribute__((packed))
#else
#define E84_PACKED
#endif

/* hfs_0f_temp (r8+0x1ac, 10 bytes; PROVEN size @ 0x08061b9e) */
typedef struct E84_PACKED E84NdrTempSample {
    uint32_t timestamp_ms; /* +0x00: from r8+0xe8 */
    uint8_t  status_0;     /* +0x04: 0 when valid, 3 when invalid bit set (PROVEN @ 0x8061b82) */
    uint8_t  status_1;     /* +0x05: 0 (PROVEN @ 0x8061b7c) */
    int8_t   temp_deg_c;   /* +0x06: (raw_i16 + 5) / 10 (PROVEN @ 0x8061be4..0x8061c00) */
    uint8_t  pad[3];       /* +0x07..+0x09 (total read len 10 B; packed avoids 2B tail pad) */
} E84NdrTempSample;

#define E84_NDR_SIZE_GYRO       12U
#define E84_NDR_SIZE_WHEEL_ALL  20U
#define E84_NDR_SIZE_REV         8U
#define E84_NDR_SIZE_TEMP       10U
#define E84_NDR_SIZE_ACCEL_3D   20U

/* hfs_10_3dacc (r9+0x144, 20 bytes; PROVEN size @ 0x080623b6) */
typedef struct E84NdrAccel3DSample {
    uint32_t timestamp_ms; /* +0x00: from r9+0xbc+0x2c */
    uint8_t  status_0;     /* +0x04: 0 (PROVEN) */
    uint8_t  status_1;     /* +0x05: 0 (PROVEN) */
    uint16_t raw_cnt;      /* +0x06: frame counter from ch5 pkt (PROVEN @ 0x8062210) */
    int32_t  accel_x_mg;   /* +0x08: scaled axis X (PROVEN math @ 0x8062234..0x80622a8) */
    int32_t  accel_y_mg;   /* +0x0c: scaled axis Y (PROVEN math @ 0x80622ac..0x8062314) */
    int32_t  accel_z_mg;   /* +0x10: scaled axis Z (PROVEN math @ 0x806231e..0x806237e) */
} E84NdrAccel3DSample;

/* hfs_10_3dacc ADC scaling (PROVEN @ 0x080624c2..0x0806254a):
 *   uRef_mV in [200..3300], res in [8..16], sens in [100..1000] (mV/g -> mg output). */
static inline float e84_ndr_accel_scale(uint32_t u_ref_mv, uint32_t res_bits,
                                        uint32_t sens_mv_per_g) {
    return ((float)u_ref_mv * 1000.0f) / (float)(1UL << res_bits) / (float)sens_mv_per_g;
}

static inline int32_t e84_ndr_accel_convert_axis(int32_t raw_axis, int32_t off_axis,
                                                 uint32_t dt_ticks, uint32_t res_bits,
                                                 float scale) {
    double centered = ((double)(raw_axis - off_axis) / (double)dt_ticks)
                    - (double)(1UL << (res_bits - 1U));
    double val = centered * (double)scale;
    return (val < 0.0) ? -(int32_t)(-val + 0.5) : (int32_t)(val + 0.5);
}

/* Raw ch5_hfs tag IDs (PROVEN from jump table @ 0x08062acc):
 *   0x01: hfs_01_gyro  (len == 6)   -> 0x080628ec
 *   0x02: hfs_02_wheel (len 1..8)   -> 0x08061ea8
 *   0x03: hfs_03_rev   (len 1..4)   -> 0x08061dac
 *   0x05: handler @ 0x08062750      (speed/aux, UNKNOWN layout)
 *   0x0c: handler @ 0x08061d10      (UNKNOWN layout)
 *   0x0e: handler @ 0x08061c74      (UNKNOWN layout)
 *   0x0f: hfs_0f_temp  (len == 16)  -> 0x08061b38
 *   0x10: hfs_10_3dacc (len == 14)  -> 0x080621c8
 */
#define E84_CH5_HFS_TAG_GYRO         0x01U
#define E84_CH5_HFS_TAG_WHEEL        0x02U
#define E84_CH5_HFS_TAG_REV          0x03U
#define E84_CH5_HFS_TAG_TEMP         0x0fU
#define E84_CH5_HFS_TAG_ACCEL_3D     0x10U

static inline int e84_ch5_decode_rev_raw(const uint8_t *payload, size_t len, uint8_t *out_rev) {
    if (payload == NULL || len < 1U || len > 4U) return 0;
    *out_rev = (payload[0] == 0x02U) ? 1U : 0U;
    return 1;
}

#ifdef E84_PROBE_WITH_POSIX
static inline int e84_ndr_open_nonblock(const char *path) {
    return open(path, O_RDONLY | O_NONBLOCK);
}

static inline ssize_t e84_ndr_read_sample(int fd, void *buf, size_t expected_len) {
    if (fd < 0 || buf == NULL || expected_len == 0U) return -1;
    return read(fd, buf, expected_len);
}
#endif

/* =========================================================================
 * 7. Raw /dev/ipc/ioc/ch4 Passive Sync Framing (PARTIAL / PROVEN + UNKNOWN)
 *
 * From CicHighAsnRoot CHBIpcProtocol (0x0838498c..0x083849c8, 0x08490d54):
 *   - Sync marker expected by receiveThread: 0xFADE (PROVEN string @ 0x08490d54).
 *   - transmitTelegram writes [seq_u8, 0x80] prefix before body (PROVEN @ 0x083849b8).
 *   - Full ch4 RX frame header/checksum layout is NOT re-derived here; mark
 *     byte offsets beyond 0xFADE as UNKNOWN until CHBIpcProtocol::receiveThread
 *     is parsed byte-for-byte. Do NOT co-read /dev/ipc/ioc/ch4 concurrently
 *     with CicHighAsnRoot on-car (single-reader contention risk).
 * ========================================================================= */

#define E84_CH4_SYNC_MARKER_16       0xFADEU

static inline size_t e84_ch4_find_fade_le_or_be(const uint8_t *buf, size_t len,
                                                int big_endian) {
    size_t i;
    uint8_t b0 = big_endian ? 0xFAU : 0xDEU;
    uint8_t b1 = big_endian ? 0xDEU : 0xFAU;
    for (i = 0; i + 1U < len; ++i) {
        if (buf[i] == b0 && buf[i + 1U] == b1) {
            return i;
        }
    }
    return len; /* not found */
}

#ifdef __cplusplus
}
#endif

#endif /* E84_TELEMETRY_PROBE_SPEC_H */
