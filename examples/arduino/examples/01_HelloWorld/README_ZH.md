# Hello World

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 Arduino GFX 在 RGB 屏上绘制文字。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`01_HelloWorld.ino`](01_HelloWorld.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

先显示红色的 `Hello World!`，五秒后每秒在随机位置以随机大小绘制新文字。

## 常见问题

若屏幕一直不亮，请在 115200 波特率的串口监视器中检查 CH32V003 或 GFX 初始化错误。
