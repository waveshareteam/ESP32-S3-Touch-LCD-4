# LVGL 9 电池电压显示

[English](README.md) | [简体中文](README_ZH.md)

## 功能

对 CH32V003 的八次 ADC 读数取平均值并换算为电压。

## 硬件需求

配有 GT911 触摸控制器的 ESP32-S3-Touch-LCD-4和一块配套电池。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在示例目录执行以下命令。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## 预期现象

屏幕与串口约每秒刷新一次电压和 ADC 原始值。

## 常见问题

若出现 `read failed`，请运行 [IO 扩展示例](../ioexpander/README_ZH.md) 检查 CH32V003。换算公式为 `raw × 3.3 ÷ 1023 × 3`。
