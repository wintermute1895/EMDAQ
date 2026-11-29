#ifndef EMDAQ_TYPES_H
#define EMDAQ_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    EMDAQ_OK = 0,
    EMDAQ_ERR_INVALID_ARG = -1,
    EMDAQ_ERR_NO_MEM = -2,
    EMDAQ_ERR_SPOOL_FULL = -3,
    EMDAQ_ERR_TRANSPORT = -4,
    EMDAQ_ERR_TIMEOUT = -5,
    EMDAQ_ERR_CANCELLED = -6,
    EMDAQ_ERR_STATE = -7
} emdaq_err_t;

typedef enum {
    EMDAQ_MODALITY_IMAGE_JPEG = 1,
    EMDAQ_MODALITY_AUDIO_PCM = 2,
    EMDAQ_MODALITY_SENSOR_JSON = 3,
    EMDAQ_MODALITY_BUNDLE = 4
} emdaq_modality_t;

typedef enum {
    EMDAQ_TASK_IDLE = 0,
    EMDAQ_TASK_CAPTURED,
    EMDAQ_TASK_SPOOLED,
    EMDAQ_TASK_UPLOADING,
    EMDAQ_TASK_RUNNING,
    EMDAQ_TASK_SUCCEEDED,
    EMDAQ_TASK_FAILED,
    EMDAQ_TASK_CANCELLED,
    EMDAQ_TASK_TIMED_OUT
} emdaq_task_state_t;

typedef struct {
    char device_id[32];
    uint32_t max_ram_bytes;
    uint32_t max_spool_bytes;
    uint32_t max_payload_bytes;
    uint32_t capabilities_mask;
} emdaq_device_caps_t;

typedef struct {
    char envelope_id[37];
    char task_type[32];
    uint64_t captured_at_ms;
    emdaq_modality_t modality;
    const uint8_t *payload;
    uint32_t payload_len;
    uint32_t payload_crc32;
} emdaq_envelope_t;

typedef struct {
    emdaq_envelope_t envelope;
    uint32_t timeout_ms;
    bool allow_offline_spool;
} emdaq_task_request_t;

typedef struct {
    char envelope_id[37];
    emdaq_task_state_t final_state;
    emdaq_err_t error_code;
    const uint8_t *result_json;
    size_t result_len;
    uint32_t elapsed_ms;
} emdaq_task_result_t;

#ifdef __cplusplus
}
#endif

#endif /* EMDAQ_TYPES_H */
