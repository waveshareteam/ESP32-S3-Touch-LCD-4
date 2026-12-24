#include "lcd4_lvgl.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "esp_board_manager.h"

lv_display_t *lcd4_lvgl_start(lv_indev_t **input)
{
    // The board recovers I2C before the first device acquires the bus.
    ESP_ERROR_CHECK(esp_board_manager_prepare());
    const lvgl_port_cfg_t port = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_ERROR_CHECK(lvgl_port_init(&port));

    ESP_ERROR_CHECK(esp_board_device_init("display_lcd"));
    dev_display_lcd_handles_t *lcd;
    dev_display_lcd_config_t *config;
    ESP_ERROR_CHECK(esp_board_device_get_handle("display_lcd", (void **)&lcd));
    ESP_ERROR_CHECK(esp_board_device_get_config("display_lcd", (void **)&config));
    ESP_ERROR_CHECK(config->frame_format == DEV_DISPLAY_LCD_FRAME_FORMAT_RGB565_LE
                    ? ESP_OK : ESP_ERR_NOT_SUPPORTED);

    // Keep the 100-line LVGL draw buffer separate from the panel frame buffers.
    const lvgl_port_display_cfg_t display = {
        .panel_handle = lcd->panel_handle,
        .buffer_size = config->lcd_width * 100,
        .hres = config->lcd_width,
        .vres = config->lcd_height,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .flags.sw_rotate = true,
    };
    const lvgl_port_display_rgb_cfg_t rgb = {0};
    lv_display_t *disp = lvgl_port_add_disp_rgb(&display, &rgb);
    ESP_ERROR_CHECK(disp ? ESP_OK : ESP_ERR_NO_MEM);

    ESP_ERROR_CHECK(esp_board_device_init("lcd_touch"));
    dev_lcd_touch_handles_t *touch;
    ESP_ERROR_CHECK(esp_board_device_get_handle("lcd_touch", (void **)&touch));
    const lvgl_port_touch_cfg_t touch_config = {
        .disp = disp,
        .handle = touch->touch_handle,
    };
    lv_indev_t *indev = lvgl_port_add_touch(&touch_config);
    ESP_ERROR_CHECK(indev ? ESP_OK : ESP_FAIL);
    if (input) {
        *input = indev;
    }
    return disp;
}
