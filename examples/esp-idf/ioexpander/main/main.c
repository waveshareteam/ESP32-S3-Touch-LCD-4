#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>

#include "lcd4_expander.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_io_expander.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "custom_io_expander_ch32v003.h"

static const char *TAG = "ch32_ioexpander";

#define CH32_TP_RST_MASK  IO_EXPANDER_PIN_NUM_1
#define CH32_LCD_RST_MASK IO_EXPANDER_PIN_NUM_3
#define CH32_SYS_EN_MASK  IO_EXPANDER_PIN_NUM_5
#define CH32_BEE_EN_MASK  IO_EXPANDER_PIN_NUM_6
#define CH32_RTC_INT_MASK IO_EXPANDER_PIN_NUM_7

#define CH32_OUTPUT_MASK (CH32_TP_RST_MASK | CH32_LCD_RST_MASK | CH32_SYS_EN_MASK | CH32_BEE_EN_MASK)

#define CH32_PWM_MAX              255
#define CH32_ADC_MAX              1023.0f
#define CH32_ADC_REF_VOLTAGE      3.3f
#define BATTERY_DIVIDER_RATIO     3.0f

static esp_io_expander_handle_t s_ch32;

static float battery_voltage_from_raw(uint16_t raw)
{
    if (raw > 1023) {
        raw = 1023;
    }

    const float adc_voltage = ((float)raw * CH32_ADC_REF_VOLTAGE) / CH32_ADC_MAX;
    return adc_voltage * BATTERY_DIVIDER_RATIO;
}

static esp_err_t read_battery_voltage(float *voltage, uint16_t *raw)
{
    ESP_RETURN_ON_FALSE(voltage != NULL, ESP_ERR_INVALID_ARG, TAG, "voltage is NULL");

    uint32_t total = 0;
    const int samples = 8;

    for (int i = 0; i < samples; ++i) {
        uint16_t sample = 0;
        ESP_RETURN_ON_ERROR(custom_io_expander_get_adc(s_ch32, &sample), TAG, "Read CH32 ADC failed");
        total += sample;
        vTaskDelay(pdMS_TO_TICKS(5));
    }

    const uint16_t average = (uint16_t)((total + samples / 2) / samples);
    if (raw) {
        *raw = average;
    }
    *voltage = battery_voltage_from_raw(average);

    return ESP_OK;
}

static esp_err_t ch32_print_status(void)
{
    uint32_t output_levels = 0;
    uint32_t rtc_int_level = 0;
    uint8_t rtc_int_reg = 0;
    uint16_t raw = 0;
    float voltage = 0.0f;

    ESP_RETURN_ON_ERROR(esp_io_expander_get_level(s_ch32, CH32_OUTPUT_MASK, &output_levels),
                        TAG, "Read CH32 output levels failed");
    ESP_RETURN_ON_ERROR(esp_io_expander_get_level(s_ch32, CH32_RTC_INT_MASK, &rtc_int_level),
                        TAG, "Read CH32 RTC_INT level failed");
    ESP_RETURN_ON_ERROR(custom_io_expander_get_int(s_ch32, &rtc_int_reg),
                        TAG, "Read CH32 RTC_INT register failed");
    ESP_RETURN_ON_ERROR(read_battery_voltage(&voltage, &raw),
                        TAG, "Read CH32 battery voltage failed");

    ESP_LOGI(TAG, "CH32 output mask=0x%02" PRIX32
                  " SYS_EN=%d LCD_RST=%d TP_RST=%d BEE_EN=%d RTC_INT pin=%d reg=%u",
             output_levels,
             (output_levels & CH32_SYS_EN_MASK) ? 1 : 0,
             (output_levels & CH32_LCD_RST_MASK) ? 1 : 0,
             (output_levels & CH32_TP_RST_MASK) ? 1 : 0,
             (output_levels & CH32_BEE_EN_MASK) ? 1 : 0,
             (rtc_int_level & CH32_RTC_INT_MASK) ? 1 : 0,
             rtc_int_reg);
    ESP_LOGI(TAG, "Battery ADC raw=%u, voltage=%.3f V", raw, voltage);

    esp_io_expander_print_state(s_ch32);

    return ESP_OK;
}

static esp_err_t ch32_set_backlight_percent(uint8_t percent)
{
    if (percent > 100) {
        percent = 100;
    }

    const uint8_t duty = (uint8_t)((percent * CH32_PWM_MAX + 50) / 100);
    ESP_LOGI(TAG, "Set LCD backlight to %u%% (PWM duty %u/255)", percent, duty);
    return custom_io_expander_set_pwm(s_ch32, duty);
}

static esp_err_t ch32_beep_once(uint32_t on_ms)
{
    ESP_LOGI(TAG, "Buzzer on for %" PRIu32 " ms", on_ms);
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(s_ch32, CH32_BEE_EN_MASK, 1), TAG, "Buzzer on failed");
    vTaskDelay(pdMS_TO_TICKS(on_ms));
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(s_ch32, CH32_BEE_EN_MASK, 0), TAG, "Buzzer off failed");
    return ESP_OK;
}

static esp_err_t ch32_reset_lcd_and_touch(void)
{
    ESP_LOGI(TAG, "Pulse LCD_RST and TP_RST low");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(s_ch32, CH32_LCD_RST_MASK | CH32_TP_RST_MASK, 0),
                        TAG, "Assert reset failed");
    vTaskDelay(pdMS_TO_TICKS(120));
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(s_ch32, CH32_LCD_RST_MASK | CH32_TP_RST_MASK, 1),
                        TAG, "Release reset failed");
    vTaskDelay(pdMS_TO_TICKS(120));
    return ESP_OK;
}

void app_main(void)
{
    ESP_ERROR_CHECK(lcd4_expander_start());
    s_ch32 = lcd4_expander_handle();
    ESP_ERROR_CHECK(ch32_print_status());
    ESP_ERROR_CHECK(ch32_beep_once(80));
    ESP_ERROR_CHECK(ch32_reset_lcd_and_touch());

    const uint8_t brightness_steps[] = {10, 40, 80, 100, 60, 20, 100};
    for (size_t i = 0; i < sizeof(brightness_steps) / sizeof(brightness_steps[0]); ++i) {
        ESP_ERROR_CHECK(ch32_set_backlight_percent(brightness_steps[i]));
        vTaskDelay(pdMS_TO_TICKS(800));
    }

    while (1) {
        ESP_ERROR_CHECK(ch32_print_status());
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
