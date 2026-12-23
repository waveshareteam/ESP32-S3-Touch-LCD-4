# 电池电压显示

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 WS_CH32_IO 读取电池 ADC 并更新 LVGL 标签。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4 和一块配套电池。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`14_LVGL_BatteryVoltage.ino`](14_LVGL_BatteryVoltage.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕和 USB 串口每秒显示一次电压和 ADC 原始值。

## 常见问题

若显示 `read failed`，请检查串口中是否有 CH32V003 初始化错误。
