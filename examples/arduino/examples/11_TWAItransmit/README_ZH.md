# CAN 发送

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 TWAI 每秒发送一个含八字节数据的标准 CAN 帧。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4，另接一个 500 kbit/s 的 CAN 节点。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`11_TWAItransmit.ino`](11_TWAItransmit.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

接收端可见标识符为 `0x123`、数据为 `01 02 03 04 05 06 07 08` 的报文。

## 常见问题

正常模式需要另一个活动节点应答。发送失败时请检查对端速率和总线终端电阻。
