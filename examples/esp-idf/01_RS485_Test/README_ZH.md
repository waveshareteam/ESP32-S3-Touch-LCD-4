# RS485 回显

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 UART1 接收 RS485 数据并原样发回。

## 硬件需求

ESP32-S3-Touch-LCD-4 或 ESP32-S3-LCD-4，另接一个设置为 115200 波特率、8N1 的 RS485 设备。

## 怎么运行

激活 ESP-IDF v6.1.1 后，在示例目录执行以下命令。请选择 USB Serial/JTAG 端口查看日志，UART1 用于 RS485 通信。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## 预期现象

从对端发送一段短文本，对端收到相同数据，串口监视器显示 `Recv str`。

## 常见问题

开发板收到数据后才回显。请从对端主动发送，并使用板卡配置中的 115200 波特率。
