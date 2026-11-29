#ifndef EMDAQ_TRANSPORT_H
#define EMDAQ_TRANSPORT_H

#include "emdaq/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Reliable upload / async inference gateway transport port interface. */
typedef struct {
    emdaq_err_t (*submit)(
        void *ctx,
        const emdaq_task_request_t *req,
        char *out_remote_task_id,
        size_t remote_task_id_cap
    );
    emdaq_err_t (*poll)(
        void *ctx,
        const char *remote_task_id,
        emdaq_task_state_t *out_state,
        uint8_t *out_result_buf,
        size_t result_buf_cap,
        size_t *out_result_len
    );
    emdaq_err_t (*cancel)(void *ctx, const char *remote_task_id);
    void *ctx;
} emdaq_transport_port_t;

#ifdef __cplusplus
}
#endif

#endif /* EMDAQ_TRANSPORT_H */
