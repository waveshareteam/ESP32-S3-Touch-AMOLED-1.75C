#include "amoled_display.h"
#include "board_bus.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "esp_board_device.h"
#include "esp_board_entry.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "periph_spi.h"

// The board pack provides the CST9217 factory. Use its configured address
// directly so the first bus access still happens after the touch reset.
extern esp_err_t lcd_touch_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                          const esp_lcd_touch_config_t *config,
                                          esp_lcd_touch_handle_t *touch);

static esp_lcd_touch_handle_t start_touch(void)
{
    const dev_lcd_touch_config_t *cfg;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("lcd_touch", (void **)&cfg));
    const dev_lcd_touch_i2c_sub_config_t *i2c = &cfg->sub_cfg.i2c;
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(board_bus_start(i2c->i2c_name, I2C_NUM_1, false, &bus));
    esp_lcd_panel_io_i2c_config_t io_cfg = i2c->io_i2c_config;
    io_cfg.dev_addr = i2c->i2c_addr[0] >> 1;
    esp_lcd_panel_io_handle_t io;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(bus, &io_cfg, &io));
    esp_lcd_touch_handle_t touch;
    ESP_ERROR_CHECK(lcd_touch_factory_entry_t(io, &cfg->touch_config, &touch));
    return touch;
}

static void round_area(lv_event_t *event)
{
    // CO5300 requires even start coordinates and an even pixel count.
    lv_area_t *area = lv_event_get_param(event);
    area->x1 &= ~1;
    area->y1 &= ~1;
    area->x2 |= 1;
    area->y2 |= 1;
}

lv_display_t *amoled_display_start(size_t psram_stack_size)
{
    ESP_ERROR_CHECK(esp_board_manager_prepare());
    esp_lv_adapter_config_t adapter = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    if (psram_stack_size) {
        adapter.task_stack_size = psram_stack_size;
        adapter.stack_in_psram = true;
    }
    ESP_ERROR_CHECK(esp_lv_adapter_init(&adapter));

    const dev_display_lcd_config_t *defaults;
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("display_lcd", (void **)&defaults));
    dev_display_lcd_config_t lcd = *defaults;
    const char *spi_name = lcd.sub_cfg.spi.spi_name;
    const periph_spi_config_t *spi_defaults;
    ESP_ERROR_CHECK(esp_board_periph_get_config(spi_name, (void **)&spi_defaults));
    periph_spi_config_t spi = *spi_defaults;
    spi.spi_bus_config.max_transfer_sz = lcd.lcd_width * lcd.lcd_height * lcd.bits_per_pixel / 8;
    ESP_ERROR_CHECK(esp_board_periph_override_config(spi_name, &spi, sizeof(spi)));
    lcd.sub_cfg.spi.io_spi_config.trans_queue_depth = 10;
    ESP_ERROR_CHECK(esp_board_device_override_config(lcd.name, &lcd, sizeof(lcd)));

    // The 1.75C SPI factory already resets, initializes and enables the panel.
    // Use its subtype directly to avoid replaying the two 600 ms delays.
    const esp_board_entry_desc_t *ops = esp_board_entry_find_subtype_desc("display_lcd", lcd.sub_type);
    ESP_ERROR_CHECK(ops ? ESP_OK : ESP_ERR_NOT_FOUND);
    ESP_ERROR_CHECK(esp_board_device_set_ops(lcd.name, ops->init_func, ops->deinit_func));
    ESP_ERROR_CHECK(esp_board_manager_init_device_by_name(lcd.name));
    dev_display_lcd_handles_t *handles;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle(lcd.name, (void **)&handles));

    const esp_lv_adapter_display_config_t display_cfg = {
        .panel = handles->panel_handle,
        .panel_io = handles->io_handle,
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_OTHER,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = lcd.lcd_width,
            .ver_res = lcd.lcd_height,
            .buffer_height = 50,
            .use_psram = true,
            .require_double_buffer = true,
        },
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_NONE,
    };
    lv_display_t *display = esp_lv_adapter_register_display(&display_cfg);
    ESP_ERROR_CHECK(display ? ESP_OK : ESP_FAIL);
    lv_display_add_event_cb(display, round_area, LV_EVENT_INVALIDATE_AREA, NULL);
    esp_lcd_touch_handle_t touch = start_touch();
    const esp_lv_adapter_touch_config_t touch_cfg = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(display, touch);
    ESP_ERROR_CHECK(esp_lv_adapter_register_touch(&touch_cfg) ? ESP_OK : ESP_FAIL);
    const uint8_t brightness = 255;
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_param(handles->io_handle, 0x02005100, &brightness, 1));
    ESP_ERROR_CHECK(esp_lv_adapter_start());
    return display;
}
