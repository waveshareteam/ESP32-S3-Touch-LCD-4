#pragma once

#include "driver/twai.h"
#include "esp_board_device.h"
#include "gen_board_device_custom.h"

// can_twai describes the wiring. The examples own the driver and its alerts.
static inline twai_general_config_t lcd4_twai_config(void)
{
    void *config = NULL;
    ESP_ERROR_CHECK(esp_board_device_get_config("can_twai", &config));
    const dev_custom_can_twai_config_t *bus = (const dev_custom_can_twai_config_t *)config;
    // The examples use the IDF 500 kbit/s timing preset.
    ESP_ERROR_CHECK(bus->bitrate == 500000 ? ESP_OK : ESP_ERR_NOT_SUPPORTED);
    const twai_general_config_t general = TWAI_GENERAL_CONFIG_DEFAULT(
        (gpio_num_t)bus->tx_gpio, (gpio_num_t)bus->rx_gpio, TWAI_MODE_NORMAL);
    return general;
}
