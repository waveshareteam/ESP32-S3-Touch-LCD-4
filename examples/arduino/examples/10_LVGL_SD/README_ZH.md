# microSD 信息

[English](README.md) | [简体中文](README_ZH.md)

## 功能

以单线模式挂载 microSD 卡并在 LVGL 界面列出根目录。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4 和一张 microSD 卡。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`10_LVGL_SD.ino`](10_LVGL_SD.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

屏幕显示卡类型、容量和根目录条目。

## 常见问题

显示文本缓冲区为 256 字节，过长的目录列表会被截断。请在启动前插卡。
