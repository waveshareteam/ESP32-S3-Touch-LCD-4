/* RTC - Simple example

   Initializes the PCF85063A over the board's shared I2C bus, configures an
   alarm, and observes the alarm path through the CH32V003 helper controller.
*/
#include <stdint.h>

#include "custom_io_expander_ch32v003.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_io_expander.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pcf85063a.h"
#include "esp_board_device.h"
#include "esp_board_periph.h"
#include "dev_gpio_expander.h"
#include "gen_board_device_custom.h"

static const char *TAG = "RTC";

static pcf85063a_dev_t s_rtc;
static esp_io_expander_handle_t s_ch32;

static const pcf85063a_datetime_t s_set_time = {
    .year = 2024,
    .month = 2,
    .day = 2,
    .dotw = 5,
    .hour = 9,
    .min = 0,
    .sec = 0,
};

static const pcf85063a_datetime_t s_set_alarm_time = {
    .year = 2024,
    .month = 2,
    .day = 2,
    .dotw = 5,
    .hour = 9,
    .min = 0,
    .sec = 2,
};

static char s_datetime_str[256];

static void rtc_init(void)
{
    dev_custom_rtc_pcf85063a_config_t *rtc;
    ESP_ERROR_CHECK(esp_board_device_get_config("rtc_pcf85063a", (void **)&rtc));
    // pcf85063a_init in driver 2.0.0 uses a fixed 400 kHz clock.
    ESP_ERROR_CHECK(rtc->frequency == 400000 ? ESP_OK : ESP_ERR_NOT_SUPPORTED);
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(esp_board_periph_ref_handle(rtc->peripheral_name, (void **)&bus));
    ESP_ERROR_CHECK(pcf85063a_init(&s_rtc, bus, rtc->address));

    // The RTC test only reads the interrupt. The full CH32 factory would
    // power-cycle the panel and touch controller after setting up the RTC.
    dev_io_expander_config_t *io;
    ESP_ERROR_CHECK(esp_board_device_get_config("gpio_expander", (void **)&io));
    ESP_ERROR_CHECK(io->i2c_addr_count && rtc->int_expander_pin >= 0 &&
                    rtc->int_expander_pin < io->max_pins ? ESP_OK : ESP_ERR_INVALID_ARG);
    ESP_ERROR_CHECK(custom_io_expander_new_i2c_ch32v003(bus, io->i2c_addr[0] >> 1, &s_ch32));
    ESP_ERROR_CHECK(esp_io_expander_set_dir(s_ch32, 1U << rtc->int_expander_pin, IO_EXPANDER_INPUT));
}

void app_main(void)
{
    pcf85063a_datetime_t now_time;
    rtc_init();

    ESP_ERROR_CHECK(pcf85063a_set_time_date(&s_rtc, s_set_time));
    ESP_ERROR_CHECK(pcf85063a_set_alarm(&s_rtc, s_set_alarm_time));
    ESP_ERROR_CHECK(pcf85063a_enable_alarm(&s_rtc));

    while (1) {
        ESP_ERROR_CHECK(pcf85063a_get_time_date(&s_rtc, &now_time));
        pcf85063a_datetime_to_str(s_datetime_str, sizeof(s_datetime_str), now_time);
        ESP_LOGI(TAG, "Now_time is %s", s_datetime_str);

        uint8_t ch32_rtc_int_reg = 0;
        uint8_t rtc_status = 0;
        ESP_ERROR_CHECK(custom_io_expander_get_int(s_ch32, &ch32_rtc_int_reg));
        ESP_ERROR_CHECK(pcf85063a_get_alarm_flag(&s_rtc, &rtc_status));
        if ((rtc_status & PCF85063A_RTC_CTRL_2_AF) != 0) {
            // Comment this out when the alarm should run only once.
            ESP_ERROR_CHECK(pcf85063a_enable_alarm(&s_rtc));
            ESP_LOGI(TAG, "The alarm clock goes off (CH32 RTC_INT register=%u).", ch32_rtc_int_reg);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
