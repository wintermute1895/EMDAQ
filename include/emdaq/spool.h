#ifndef EMDAQ_SPOOL_H
#define EMDAQ_SPOOL_H

#include "emdaq/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Bounded memory / optional flash spool port interface. */
typedef struct {
    emdaq_err_t (*push)(void *ctx, const emdaq_envelope_t *env);
    emdaq_err_t (*peek)(void *ctx, emdaq_envelope_t *out_env);
    emdaq_err_t (*ack_pop)(void *ctx, const char *envelope_id);
    size_t (*pending_count)(void *ctx);
    void *ctx;
} emdaq_spool_port_t;

#ifdef __cplusplus
}
#endif

#endif /* EMDAQ_SPOOL_H */
