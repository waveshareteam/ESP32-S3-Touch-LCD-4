# Wi-Fi 信道分析

[English](README.md) | [简体中文](README_ZH.md)

## 功能

被动扫描附近的 2.4 GHz Wi-Fi 网络并绘制信道占用情况。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`06_GFX_ESPWiFiAnalyzer.ino`](06_GFX_ESPWiFiAnalyzer.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

每轮扫描后图表按信道更新信号强度。

## 常见问题

扫描时程序会等待各信道检测完成，每轮结束后再等三秒。
