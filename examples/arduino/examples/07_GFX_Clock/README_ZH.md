# 模拟时钟

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 Arduino GFX 绘制表盘并更新指针。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`07_GFX_Clock.ino`](07_GFX_Clock.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

红色秒针沿表盘移动，分针为蓝色，时针为白色。

## 常见问题

初始时间取自编译时的 `__TIME__`，复位后将从该时间重新开始。
