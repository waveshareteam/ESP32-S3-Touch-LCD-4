# LVGL 控件

[English](README.md) | [简体中文](README_ZH.md)

## 功能

运行随附 Arduino LVGL 库中的控件演示。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`09_LVGL_Widgets.ino`](09_LVGL_Widgets.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕显示控件，触摸版可点击或拖动控件。

## 常见问题

未检测到 GT911 时界面仍会显示，触摸输入不可用。请将随附的 `lv_conf.h` 保留在 LVGL 库的同级目录。
