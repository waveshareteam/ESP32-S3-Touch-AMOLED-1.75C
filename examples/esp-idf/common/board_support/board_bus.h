#pragma once

#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

// Configure only the bus used by the example, without powering unrelated devices.
esp_err_t board_bus_start(const char *name, int port, bool pmu, i2c_master_bus_handle_t *bus);

#ifdef __cplusplus
}
#endif
