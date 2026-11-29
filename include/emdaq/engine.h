#ifndef EMDAQ_ENGINE_H
#define EMDAQ_ENGINE_H

#include "emdaq/spool.h"
#include "emdaq/transport.h"
#include "emdaq/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*emdaq_result_cb_t)(const emdaq_task_result_t *result, void *user_ctx);

typedef struct {
    emdaq_device_caps_t caps;
    emdaq_spool_port_t spool;
    emdaq_transport_port_t transport;
    emdaq_result_cb_t on_result;
    void *user_ctx;
} emdaq_engine_config_t;

typedef struct {
    emdaq_engine_config_t config;
    emdaq_task_state_t state;
    char active_envelope_id[37];
} emdaq_engine_t;

emdaq_err_t emdaq_engine_init(emdaq_engine_t *engine, const emdaq_engine_config_t *config);
emdaq_task_state_t emdaq_engine_state(const emdaq_engine_t *engine);
emdaq_err_t emdaq_engine_cancel(emdaq_engine_t *engine);

#ifdef __cplusplus
}
#endif

#endif /* EMDAQ_ENGINE_H */
