#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_log.h"
#include "lcd4_expander.h"
#include "lcd4_lvgl.h"
#include "custom_io_expander_ch32v003.h"
#include "lvgl.h"

static const char *TAG = "battery_lvgl";

#define BATTERY_ADC_MAX         1023.0f
#define BATTERY_ADC_REF_VOLTAGE 3.3f
#define BATTERY_DIVIDER_RATIO   3.0f

static lv_obj_t *battery_label;
static esp_io_expander_handle_t io_expander;

static float battery_voltage_from_raw(uint16_t raw)
{
    if (raw > 1023) {
        raw = 1023;
    }

    float adc_voltage = ((float)raw * BATTERY_ADC_REF_VOLTAGE) / BATTERY_ADC_MAX;
    return adc_voltage * BATTERY_DIVIDER_RATIO;
}

static esp_err_t read_battery_voltage(float *voltage, uint16_t *raw)
{
    ESP_RETURN_ON_FALSE(voltage != NULL, ESP_ERR_INVALID_ARG, TAG, "voltage is NULL");

    uint32_t total = 0;
    const int samples = 8;

    for (int i = 0; i < samples; ++i) {
        uint16_t sample = 0;
        ESP_RETURN_ON_ERROR(custom_io_expander_get_adc(io_expander, &sample), TAG, "Read CH32V003 ADC failed");
        total += sample;
        vTaskDelay(pdMS_TO_TICKS(5));
    }

    uint16_t average = (uint16_t)((total + samples / 2) / samples);
    if (raw) {
        *raw = average;
    }
    *voltage = battery_voltage_from_raw(average);

    return ESP_OK;
}

static void battery_task(void *arg)
{
    while (1) {
        float voltage = 0.0f;
        uint16_t raw = 0;
        esp_err_t ret = read_battery_voltage(&voltage, &raw);

        if (lvgl_port_lock(0)) {
            if (ret == ESP_OK) {
                lv_label_set_text_fmt(battery_label, "Battery\n%.2f V\nADC %u", voltage, raw);
            } else {
                lv_label_set_text_fmt(battery_label, "Battery\nread failed\n%s", esp_err_to_name(ret));
            }
            lvgl_port_unlock();
        }

        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "Battery: %.3f V, raw ADC: %u", voltage, raw);
        } else {
            ESP_LOGW(TAG, "Battery read failed: %s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    lcd4_lvgl_start(NULL);
    io_expander = lcd4_expander_handle();

    if (lvgl_port_lock(0)) {
        lv_obj_t *screen = lv_screen_active();
        lv_obj_set_style_bg_color(screen, lv_color_hex(0x101418), LV_PART_MAIN);

        battery_label = lv_label_create(screen);
        lv_label_set_text(battery_label, "Battery\n--.-- V");
        lv_obj_set_style_text_color(battery_label, lv_color_hex(0xffffff), LV_PART_MAIN);
        lv_obj_set_style_text_align(battery_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
        lv_obj_set_style_text_font(battery_label, &lv_font_montserrat_40, LV_PART_MAIN);
        lv_obj_align(battery_label, LV_ALIGN_CENTER, 0, 0);

        lvgl_port_unlock();
    }

    xTaskCreate(battery_task, "battery_task", 4096, NULL, 5, NULL);
}
