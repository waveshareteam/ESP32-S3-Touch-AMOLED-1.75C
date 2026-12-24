#include "board_bus.h"
#include "esp_board_periph.h"
#include "esp_check.h"

esp_err_t board_bus_start(const char *name, int port, bool pmu, i2c_master_bus_handle_t *bus)
{
    i2c_master_bus_config_t *defaults;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config(name, (void **)&defaults), "bus", "I2C config");
    i2c_master_bus_config_t cfg = *defaults;
    cfg.i2c_port = port;
    cfg.intr_priority = 0;
    cfg.glitch_ignore_cnt = pmu ? 7 : 0;
    cfg.flags.enable_internal_pullup = pmu;
#ifdef CONFIG_PMU_I2C_SDA
    // The PMU example also exposes its pin choices through menuconfig.
    if (pmu) {
        cfg.sda_io_num = CONFIG_PMU_I2C_SDA;
        cfg.scl_io_num = CONFIG_PMU_I2C_SCL;
    }
#endif
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config(name, &cfg, sizeof(cfg)), "bus", "I2C override");
    return esp_board_periph_get_handle(name, (void **)bus);
}
