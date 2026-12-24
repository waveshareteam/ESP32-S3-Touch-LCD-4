# ASCII 字符表

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 GFX 内置字体绘制字符表。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`02_AsciiTable.ino`](02_AsciiTable.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

黑底上显示白色字符和绿色、蓝色索引。

## 常见问题

字符表仅在 `setup()` 中绘制一次，画面会保持静止。
