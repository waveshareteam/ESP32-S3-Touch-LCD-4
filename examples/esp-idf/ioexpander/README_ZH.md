# CH32V003 自检

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 I²C 测试蜂鸣器、屏幕与触摸复位、背光 PWM 和电池 ADC。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在示例目录执行以下命令。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## 预期现象

蜂鸣器短鸣，背光依次切换七档亮度，随后串口每两秒输出一次状态和电压。

## 常见问题

此测试只控制屏幕背光和复位信号，屏幕上没有图案。
