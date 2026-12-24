#pragma once

#include "esp_lv_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif

// Pass zero for the adapter's default task stack.
lv_display_t *amoled_display_start(size_t psram_stack_size);

#ifdef __cplusplus
}
#endif
