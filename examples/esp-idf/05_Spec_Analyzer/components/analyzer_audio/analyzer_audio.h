// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "esp_codec_dev.h"
#include "esp_err.h"

esp_err_t analyzer_audio_start(uint32_t sample_rate, esp_codec_dev_handle_t *microphone);
