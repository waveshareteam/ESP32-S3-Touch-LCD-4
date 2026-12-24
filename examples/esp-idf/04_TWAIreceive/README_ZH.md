# CAN 接收与回发

[English](README.md) | [简体中文](README_ZH.md)

## 功能

使用 TWAI 接收 CAN 帧并将收到的帧发回总线。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4，另接一个 500 kbit/s 的 CAN 节点。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在示例目录执行以下命令。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## 预期现象

从第二个节点发送一帧数据，观察回发的标识符和数据。

## 常见问题

对端请使用发送程序，两个回发节点会反复发送同一帧。
