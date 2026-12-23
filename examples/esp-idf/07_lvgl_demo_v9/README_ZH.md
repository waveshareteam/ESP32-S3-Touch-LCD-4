# LVGL 9 性能测试与控件

[English](README.md) | [简体中文](README_ZH.md)

## 功能

恢复共享 I²C 总线，启动 BSP 显示服务并运行所选 LVGL 演示。

## 硬件需求

配有 GT911 触摸控制器的 ESP32-S3-Touch-LCD-4。

## 怎么运行

如需控件演示，请在 ESP-IDF v6.1.1 中先运行 `idf.py -D IDF_TARGET=esp32s3 menuconfig`，启用 **LCD demo → Show interactive widgets instead of the benchmark**。使用默认性能测试时只需执行以下命令。

```bash
idf.py -D IDF_TARGET=esp32s3 build flash monitor
```

## 预期现象

默认循环显示多项绘制测试，控件模式下可触摸操作界面。

## 常见问题

BSP 启动显示时会初始化 GT911，无触摸版本需要调整输入设备初始化。
