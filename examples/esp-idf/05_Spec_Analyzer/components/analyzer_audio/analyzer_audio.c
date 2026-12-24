/*
 * SPDX-FileCopyrightText: 2015-2024 Espressif Systems (Shanghai) CO LTD
 * SPDX-License-Identifier: Apache-2.0
 */

#include "analyzer_audio.h"
#include "dev_audio_codec.h"
#include "esp_board_device.h"
#include "esp_board_manager.h"
#include "esp_check.h"
#include "periph_i2s.h"

static const char *TAG = "analyzer_audio";

static esp_err_t init_codec(const char *name, esp_codec_dev_handle_t *handle)
{
    const dev_audio_codec_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config(name, (void **)&defaults), TAG, "%s config", name);
    dev_audio_codec_config_t cfg = *defaults;
    cfg.i2c_cfg.port = I2C_NUM_1;
    cfg.i2c_cfg.frequency = 100000;
    cfg.i2s_cfg.port = I2S_NUM_1;
    if (cfg.adc_enabled) {
        // The analyzer uses ES7210 MIC1 and MIC2, without a reference slot.
        cfg.codec_adc_cfg.label = "FL,FR";
    } else {
        // Let the ES8311 driver assert the active-high PA when it opens.
        // The generic PA peripheral would pull it up and drive it high early.
        cfg.pa_peripheral.name = NULL;
        cfg.codec_pa_cfg.hw_gain.pa_gain = 0;
        cfg.codec_pa_cfg.hw_gain.pa_voltage = 5.0f;
        cfg.codec_pa_cfg.hw_gain.codec_dac_voltage = 3.3f;
    }

    const periph_i2s_config_t *bus;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(cfg.i2s_cfg.name, (void **)&bus), TAG, "I2S config");
    periph_i2s_config_t i2s = *bus;
    i2s.port = cfg.i2s_cfg.port;
    // Preserve the original duplex startup format before opening the codecs.
    i2s.i2s_cfg.std.clk_cfg = (i2s_std_clk_config_t)I2S_STD_CLK_DEFAULT_CONFIG(22050);
    i2s.i2s_cfg.std.slot_cfg = (i2s_std_slot_config_t)I2S_STD_PHILIP_SLOT_DEFAULT_CONFIG(
        I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(cfg.i2s_cfg.name, &i2s, sizeof(i2s)), TAG, "I2S override");
    ESP_RETURN_ON_ERROR(esp_board_device_override_config(name, &cfg, sizeof(cfg)), TAG, "%s override", name);
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(name), TAG, "%s init", name);
    dev_audio_codec_handles_t *codec;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(name, (void **)&codec), TAG, "%s handle", name);
    *handle = codec->codec_dev;
    return ESP_OK;
}

esp_err_t analyzer_audio_start(uint32_t sample_rate, esp_codec_dev_handle_t *microphone)
{
    esp_codec_dev_handle_t speaker;
    ESP_RETURN_ON_ERROR(init_codec("audio_dac", &speaker), TAG, "ES8311");
    ESP_RETURN_ON_ERROR(init_codec("audio_adc", microphone), TAG, "ES7210");
    esp_codec_dev_sample_info_t format = {
        .sample_rate = sample_rate,
        .channel = 2,
        .bits_per_sample = 16,
    };
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(speaker, &format), TAG, "Open output");
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(*microphone, &format), TAG, "Open input");
    return esp_codec_dev_set_in_gain(*microphone, 24.0f);
}
