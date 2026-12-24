#include <stdio.h>
#include <cstring>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"
#include "board_bus.h"
#include "esp_board_manager.h"
#include "gen_board_device_custom.h"
#include "sdkconfig.h"

#define TAG "main"

#define I2C_MASTER_TIMEOUT_MS 1000

static i2c_master_bus_handle_t i2c_bus_handle = NULL;
static i2c_master_dev_handle_t pmu_dev_handle = NULL;

// Function declarations
extern esp_err_t pmu_init();
extern void pmu_isr_handler();

// Keep the example's register-level PMU setup. The board power manager
// would configure charging before the example reads the initial state.
static esp_err_t i2c_init()
{
    ESP_ERROR_CHECK(esp_board_manager_prepare());
    dev_custom_axp2101_power_manager_config_t *pmu;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("axp2101_power_manager", (void **)&pmu));
    ESP_ERROR_CHECK(board_bus_start(pmu->peripheral_name, CONFIG_I2C_MASTER_PORT_NUM, true, &i2c_bus_handle));

    i2c_device_config_t dev_config = {};
    dev_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dev_config.device_address = pmu->i2c_addr;
    dev_config.scl_speed_hz = CONFIG_I2C_MASTER_FREQUENCY;
    return i2c_master_bus_add_device(i2c_bus_handle, &dev_config, &pmu_dev_handle);
}

// PMU read function using new API
int pmu_register_read(uint8_t devAddr, uint8_t regAddr, uint8_t *data, uint8_t len) {
    (void)devAddr;
    esp_err_t ret = i2c_master_transmit_receive(pmu_dev_handle, &regAddr, 1, data, len, I2C_MASTER_TIMEOUT_MS);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PMU READ FAILED!");
        return -1;
    }
    return 0;
}

// PMU write function using new API
int pmu_register_write_byte(uint8_t devAddr, uint8_t regAddr, uint8_t *data, uint8_t len) {
    (void)devAddr;
    uint8_t *buffer = (uint8_t *)malloc(len + 1);
    if (!buffer) return -1;
    buffer[0] = regAddr;
    memcpy(&buffer[1], data, len);

    esp_err_t ret = i2c_master_transmit(pmu_dev_handle, buffer, len + 1, I2C_MASTER_TIMEOUT_MS);
    free(buffer);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PMU WRITE FAILED!");
        return -1;
    }
    return 0;
}

// PMU event task
static void pmu_hander_task(void *args) {
    while (1) {
        pmu_isr_handler();
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main(void) {
    ESP_ERROR_CHECK(i2c_init());
    ESP_LOGI(TAG, "I2C initialized successfully");

    ESP_ERROR_CHECK(pmu_init());

    xTaskCreate(pmu_hander_task, "App/pwr", 4 * 1024, NULL, 10, NULL);
}
