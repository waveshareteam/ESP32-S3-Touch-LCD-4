#pragma once

#include "esp_board_device.h"
#include "esp_io_expander.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Board Manager stores the address of the CH32 handle.
static inline esp_io_expander_handle_t lcd4_expander_handle(void)
{
    void *handle = NULL;
    ESP_ERROR_CHECK(esp_board_device_get_handle("gpio_expander", &handle));
    return *(esp_io_expander_handle_t *)handle;
}

// Preserve the standalone SD and expander tests' three attempts at startup.
static inline esp_err_t lcd4_expander_start(void)
{
    esp_err_t err = ESP_FAIL;
    for (int attempt = 0; attempt < 3; ++attempt) {
        err = esp_board_device_init("gpio_expander");
        if (err == ESP_OK) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(20 + attempt * 20));
    }
    return err;
}
