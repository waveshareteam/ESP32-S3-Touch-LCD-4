# 触摸绘点

[English](README.md) | [简体中文](README_ZH.md)

## 功能

读取 GT911 触点并绘制对应位置。

## 硬件需求

配有 GT911 触摸控制器的 ESP32-S3-Touch-LCD-4。

## 怎么运行

安装 Arduino-ESP32 3.3.11，将项目文件夹设为 `examples/arduino/`，打开 [`03_Drawing_points.ino`](03_Drawing_points.ino)。选择 **ESP32S3 Dev Module**，按下表设置后上传。

| 工具菜单 | 选项 |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## 预期现象

拖动手指留下蓝色点迹，串口输出触摸坐标。

## 常见问题

未检测到 GT911 时屏幕显示提示，程序跳过触摸绘点。
