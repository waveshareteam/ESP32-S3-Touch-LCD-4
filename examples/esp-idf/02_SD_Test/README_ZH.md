# microSD 读写与格式化

[English](README.md) | [简体中文](README_ZH.md)

## 功能

**本示例会格式化存储卡并清空卡中数据。** 程序通过单线 SDMMC 测试文件创建、重命名和读取。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4 和一张可写的空白 microSD 卡。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在本目录运行以下命令。

```bash
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

串口显示卡信息和 `foo.txt` 的内容，格式化后程序写入并读回 `nihao.txt`。

## 常见问题

即使关闭挂载失败时自动格式化的选项，读取成功后仍会执行格式化。启动前请仅插入已备份的测试卡。
