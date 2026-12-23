# CAN 接收与回发

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 TWAI 接收 CAN 帧并将收到的帧发回总线。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4，另接一个 500 kbit/s 的 CAN 节点。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`12_TWAIreceive.ino`](12_TWAIreceive.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

从第二个节点发送一帧数据，观察回发的标识符和数据。

## 常见问题

对端请使用发送程序，两个回发节点会反复发送同一帧。
