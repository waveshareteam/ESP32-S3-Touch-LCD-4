# ESP-Brookesia 手机界面

[English](README.md) | [简体中文](README_ZH.md)

## 功能

运行 480 × 480 深色手机界面，包含计算器、画板、Simple Conf 和 SquareLine。独立任务发送 CAN 和 RS485 消息。

## 硬件需求

配有 GT911 触摸控制器的 ESP32-S3-Touch-LCD-4。可选接 500 kbit/s CAN 和 115200 波特率 RS485 设备观察通信。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在本目录运行以下命令。

```bash
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

点击计算器按键或用手指绘制红线。开发板约每秒发送一次 CAN 帧 `0x123` 和串口消息 `RS485 OK!`。

## 常见问题

手机界面导航需要触摸输入。请搭配 ESP-Brookesia 0.5.0 和 LVGL 9.2.2，控制台波特率为 2000000。
