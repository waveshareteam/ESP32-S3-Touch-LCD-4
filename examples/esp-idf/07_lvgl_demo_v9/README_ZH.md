# LVGL 9 性能测试与控件

[English](README.md) | [简体中文](README_ZH.md)

## 功能

恢复共享 I²C 总线，通过板卡定义启动 RGB 显示屏并运行所选 LVGL 演示。

## 硬件需求

配有 GT911 触摸控制器的 ESP32-S3-Touch-LCD-4。

## 怎么运行

激活 ESP-IDF v6.1.1 后，执行以下命令运行性能测试。如需控件演示，请在选板后、构建前运行 `idf.py menuconfig`，启用 **LCD demo → Show interactive widgets instead of the benchmark**。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## 预期现象

默认循环显示多项绘制测试，控件模式下可触摸操作界面。

## 常见问题

Board Manager 启动显示时会初始化 GT911，无触摸版本需要调整输入设备初始化。
