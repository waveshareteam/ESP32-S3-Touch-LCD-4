/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_log.h"
#include <string.h>
#include "lcd4_uart.h"
#include "lcd4_twai.h"
#include "lcd4_lvgl.h"
#include "esp_brookesia.hpp"
#include "private/esp_brookesia_utils.h"
#include "apps.h"
#include "can.hpp"
#define ECHO_TASK_STACK_SIZE (2048)

static const char *TAG = "main";

void can_communication_task(void *pvParameters)
{
    // TWAI configuration settings
    static const twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
    static const twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    const twai_general_config_t g_config = lcd4_twai_config();

    // Initialize the CAN communication interface
    esp_err_t err = CAN::init(t_config, f_config, g_config);
    if (err != ESP_OK)
    {
        // 处理初始化失败的情况
        vTaskDelete(NULL); // 删除当前任务
        return;
    }

    twai_message_t message;
    message.identifier = 0x123;   // 设置 CAN ID
    message.extd = 0;             // 标准帧
    message.rtr = 0;              // 数据帧
    message.data_length_code = 8; // 数据长度 8 字节
    message.data[0] = 0x11;
    message.data[1] = 0x22;
    message.data[2] = 0x33;
    message.data[3] = 0x44;
    message.data[4] = 0x55;
    message.data[5] = 0x66;
    message.data[6] = 0x77;
    message.data[7] = 0x88;

    // 持续发送 CAN 消息
    while (1)
    {
        CAN::write_message(message);           // 发送 CAN 帧
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 每 1 秒发送一次
    }
    vTaskDelete(NULL);
}

extern "C" void echo_task(void *arg)
{
    const uart_port_t port = lcd4_rs485_start();
    const char *response = "RS485 OK!";
    int len = strlen(response);

    while (1)
    {
        uart_write_bytes(port, response, len);
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 每秒发送一次
    }

    vTaskDelete(NULL);
}

extern "C" void app_main(void)
{
    lv_indev_t *touch = nullptr;
    lv_display_t *disp = lcd4_lvgl_start(&touch);
    lvgl_port_lock(0);
    lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_180);

    ESP_Brookesia_Phone *phone = new ESP_Brookesia_Phone(disp);
    assert(phone != nullptr && "Failed to create phone");

    ESP_Brookesia_PhoneStylesheet_t *stylesheet = nullptr;
    stylesheet = new ESP_Brookesia_PhoneStylesheet_t(ESP_BROOKESIA_PHONE_480_480_DARK_STYLESHEET());
    ESP_BROOKESIA_CHECK_NULL_EXIT(stylesheet, "Create stylesheet failed");

    if (stylesheet != nullptr)
    {
        ESP_LOGI(TAG, "Using stylesheet (%s)", stylesheet->core.name);
        ESP_BROOKESIA_CHECK_FALSE_EXIT(phone->addStylesheet(stylesheet), "Add stylesheet failed");
        ESP_BROOKESIA_CHECK_FALSE_EXIT(phone->activateStylesheet(stylesheet), "Activate stylesheet failed");
        delete stylesheet;
    }

    ESP_BROOKESIA_CHECK_FALSE_EXIT(phone->setTouchDevice(touch), "Set touch device failed");
    phone->registerLvLockCallback((ESP_Brookesia_GUI_LockCallback_t)(lvgl_port_lock), 0);
    phone->registerLvUnlockCallback((ESP_Brookesia_GUI_UnlockCallback_t)(lvgl_port_unlock));
    ESP_BROOKESIA_CHECK_FALSE_EXIT(phone->begin(), "Begin failed");

    Calculator *calculator = new Calculator();
    assert(calculator != nullptr && "Failed to create calculator");
    assert((phone->installApp(calculator) >= 0) && "Failed to begin calculator");

    Drawpanel *drawpanel = new Drawpanel();
    assert(drawpanel != nullptr && "Failed to create drawpanel");
    assert((phone->installApp(drawpanel) >= 0) && "Failed to begin drawpanel");

    PhoneAppSimpleConf *app_simple_conf = new PhoneAppSimpleConf();
    ESP_BROOKESIA_CHECK_NULL_EXIT(app_simple_conf, "Create app simple conf failed");
    ESP_BROOKESIA_CHECK_FALSE_EXIT((phone->installApp(app_simple_conf) >= 0), "Install app simple conf failed");

    // PhoneAppComplexConf *app_complex_conf = new PhoneAppComplexConf();
    // ESP_BROOKESIA_CHECK_NULL_EXIT(app_complex_conf, "Create app complex conf failed");
    // ESP_BROOKESIA_CHECK_FALSE_EXIT((phone->installApp(app_complex_conf) >= 0), "Install app complex conf failed");

    PhoneAppSquareline *app_squareline = PhoneAppSquareline::getInstance();
    ESP_BROOKESIA_CHECK_NULL_EXIT(app_squareline, "Create app squareline failed");
    ESP_BROOKESIA_CHECK_FALSE_EXIT((phone->installApp(app_squareline) >= 0), "Install app squareline failed");

    lvgl_port_unlock();

    xTaskCreate(echo_task, "uart_echo_task", ECHO_TASK_STACK_SIZE, NULL, 10, NULL);
    xTaskCreate(can_communication_task, "CAN_Communication_Task", ECHO_TASK_STACK_SIZE, NULL, 10, NULL);
}
