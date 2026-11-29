#include "emdaq/engine.h"

#include <string.h>

emdaq_err_t emdaq_engine_init(emdaq_engine_t *engine, const emdaq_engine_config_t *config) {
    if (engine == NULL || config == NULL) {
        return EMDAQ_ERR_INVALID_ARG;
    }

    memset(engine, 0, sizeof(*engine));
    engine->config = *config;
    engine->state = EMDAQ_TASK_IDLE;
    return EMDAQ_OK;
}

emdaq_task_state_t emdaq_engine_state(const emdaq_engine_t *engine) {
    if (engine == NULL) {
        return EMDAQ_TASK_IDLE;
    }
    return engine->state;
}

emdaq_err_t emdaq_engine_cancel(emdaq_engine_t *engine) {
    if (engine == NULL) {
        return EMDAQ_ERR_INVALID_ARG;
    }

    if (engine->state == EMDAQ_TASK_IDLE ||
        engine->state == EMDAQ_TASK_SUCCEEDED ||
        engine->state == EMDAQ_TASK_FAILED ||
        engine->state == EMDAQ_TASK_CANCELLED ||
        engine->state == EMDAQ_TASK_TIMED_OUT) {
        return EMDAQ_ERR_STATE;
    }

    engine->state = EMDAQ_TASK_CANCELLED;
    return EMDAQ_OK;
}
