#ifndef E84_SHM_TELEMETRY_H
#define E84_SHM_TELEMETRY_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "f1_types.h"

/*
 * Dual-Process Decoupled Shared Memory Telemetry ABI (Option B).
 *
 * Backend daemon (`e84_telemetry_d`) owns CAN/UDS I/O and is the SOLE writer of
 * `/dev/shmem/e84_telemetry_v2`. Frontend (`e84_dash_ui`), CLI tools, and SSH
 * diagnostics open it STRICTLY read-only (PROT_READ).
 *
 * SH-4A QNX 6.3.2 safety rule:
 *   - All atomic fields are strictly 32-bit (no __atomic_*_8 libatomic dependency).
 *   - Zero float/double inside IPC header structs (no fpchg risk).
 *   - SeqLock protocol: seq odd = write in progress; seq even = stable snapshot.
 */
#define E84_SHM_MAGIC          0x45383454u /* "E84T" */
#define E84_SHM_ABI_VERSION    2u
#define E84_SHM_CTRL_MAGIC     0x45383443u /* "E84C" */

#define E84_DEFAULT_SHM_PATH   "/dev/shmem/e84_telemetry_v2"
#define E84_DEFAULT_CTRL_PATH  "/dev/shmem/e84_telemetry_ctrl_v2"
#define E84_HMI_CACHE_PATH     "/dev/shmem/e84_hmi_cache_v2"
#define E84_HMI_CACHE_CTRL     "/dev/shmem/e84_hmi_cache_ctrl_v2"
#define E84_PRD_DIR           "/mnt/hbdebug/e84_dash_prd"
#define E84_PRD_INPUT_PATH    E84_PRD_DIR "/input"

/* Set only when an independent speed sample confirms zero before rounding. */
#define E84_SAFETY_EXACT_ZERO_SPEED (1u << 0)

typedef enum {
    E84_SRC_SIM_DEMO  = 0u,
    E84_SRC_REAL_KCAN = 1u,
    E84_SRC_UNAVAILABLE = 2u,
    E84_SRC_HMI_CACHE = 3u /* Display data only; cannot authorize installation or display ownership. */
} e84_source_tag_t;

typedef struct {
    uint32_t             magic;
    uint32_t             abi_version;
    uint32_t             struct_size;
    uint32_t             seq;              /* 32-bit atomic SeqLock counter */
    uint32_t             backend_pid;
    uint32_t             heartbeat_ms_lo;  /* monotonic ms (low 32 bits) */
    uint32_t             source_tag;       /* e84_source_tag_t */
    uint32_t             bus_mode;         /* bus_mode_t */
    uint32_t             kcan_rx_lo;
    uint32_t             uds_ok_lo;
    uint32_t             uds_err_lo;
    uint32_t             uds_blocked_lo;
    uint32_t             safety_flags; /* applies to the snapshot's speed_updated_ms */
    uint32_t             reserved[3];
    telemetry_snapshot_t snap;
} e84_shm_telemetry_t;

/* Separate writable control mailbox so frontend never needs PROT_WRITE on telemetry shm. */
typedef struct {
    uint32_t magic;
    uint32_t abi_version;
    uint32_t struct_size;
    uint32_t gmax_reset_seq;     /* Incremented by frontend to request G-MAX reset */
    uint32_t bus_mode_req_seq;   /* Incremented by frontend to request bus mode change */
    uint32_t bus_mode_req_val;   /* Desired bus_mode_t (validated fail-closed by backend) */
    uint32_t reserved[2];
} e84_shm_ctrl_t;

typedef struct {
    int                  fd;
    e84_shm_telemetry_t *ptr;
    bool                 is_writer;
    uint32_t             last_seq;
#ifdef __QNXNTO__
    struct _name_attach  *writer_lock;
#endif
} e84_shm_chan_t;

typedef struct {
    int             fd;
    e84_shm_ctrl_t *ptr;
    bool            is_owner;
    uint32_t        seen_gmax_seq;
    uint32_t        seen_bus_seq;
} e84_ctrl_chan_t;

typedef struct {
    uint32_t             seq;
    uint32_t             backend_pid;
    uint32_t             heartbeat_ms_lo;
    uint32_t             source_tag;
    uint32_t             bus_mode;
    uint32_t             kcan_rx_lo;
    uint32_t             uds_ok_lo;
    uint32_t             uds_err_lo;
    uint32_t             uds_blocked_lo;
    uint32_t             safety_flags;
    telemetry_snapshot_t snap;
} e84_telemetry_read_t;

/* Backend writer API */
bool e84_shm_create_writer(e84_shm_chan_t *ch, const char *path, uint32_t source_tag);
void e84_shm_publish(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                     uint32_t now_ms_lo, uint32_t bus_mode,
                     uint32_t kcan_rx, uint32_t uds_ok,
                     uint32_t uds_err, uint32_t uds_blocked, uint32_t safety_flags);
/* Publish a changing source and its snapshot together under the same sequence lock. */
void e84_shm_publish_source(e84_shm_chan_t *ch, const telemetry_snapshot_t *snap,
                            uint32_t now_ms_lo, uint32_t bus_mode, uint32_t source_tag);
void e84_shm_close(e84_shm_chan_t *ch);

/* Frontend strictly read-only API (PROT_READ only!) */
bool e84_shm_open_reader(e84_shm_chan_t *ch, const char *path);
/* Wait-free SeqLock read. Returns true if a coherent even-seq snapshot was copied. */
bool e84_shm_read(const e84_shm_chan_t *ch, e84_telemetry_read_t *out);
uint32_t e84_mono_ms_lo(void);
uint64_t e84_mono_ms(void);
bool e84_shm_is_fresh(const e84_telemetry_read_t *tr, uint32_t now_ms, uint32_t timeout_ms);
bool e84_deployment_stopped(const char *disabled_flag, const char *config_path);

/* Control mailbox API */
bool e84_ctrl_create_owner(e84_ctrl_chan_t *ch, const char *path);
bool e84_ctrl_open_client(e84_ctrl_chan_t *ch, const char *path);
bool e84_ctrl_poll(e84_ctrl_chan_t *ch, bool *out_gmax_reset,
                   bool *out_bus_mode_req, bus_mode_t *out_bus_mode);
void e84_ctrl_request_gmax_reset(e84_ctrl_chan_t *ch);
void e84_ctrl_request_bus_mode(e84_ctrl_chan_t *ch, bus_mode_t mode);
void e84_ctrl_close(e84_ctrl_chan_t *ch);

#endif /* E84_SHM_TELEMETRY_H */
