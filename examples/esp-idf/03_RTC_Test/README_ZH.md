# PCF85063A 闹钟

[English](README.md) | [简体中文](README_ZH.md)

## 功能

设置实时时钟并读取闹钟标志和 CH32V003 中断寄存器。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在本目录运行以下命令。

```bash
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

串口每秒输出一次时间，闹钟设为初始时间两秒后的 09:00:02。

## 常见问题

每次启动都会写入测试日期和时间。更改时请同时调整 `s_set_time` 和 `s_set_alarm_time`。
