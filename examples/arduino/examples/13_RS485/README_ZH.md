# RS485 通信

[English](README.md) | [简体中文](README_ZH.md)

## 功能

定期向 RS485 总线发送文本并读取回复。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4，另接一个设置为 115200 波特率、8N1 的 RS485 设备。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`13_RS485.ino`](13_RS485.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

对端反复收到 `Hello, UART!`，开发板通过信息级日志输出收到的文本。

## 常见问题

每轮接收等待时间为 20 毫秒，请使用能及时回复的对端。
