# Arduino GFX 实时时钟

[English](README.md) | [简体中文](README_ZH.md)

## 功能

设置 PCF85063 时钟并用 Arduino GFX 显示日期和时间。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`05_GFX_PCF85063_simpleTime.ino`](05_GFX_PCF85063_simpleTime.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕上的时间每秒刷新一次。

## 常见问题

每次启动都会写入 `setup()` 中的初始时间，检测不到 RTC 时程序会一直等待。
