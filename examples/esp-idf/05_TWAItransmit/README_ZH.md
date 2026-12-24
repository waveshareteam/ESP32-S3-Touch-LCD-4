# CAN 发送

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 TWAI 每秒发送一个含八字节数据的标准 CAN 帧。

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

接收端可见标识符为 `0x123`、数据为 `11 22 33 44 55 66 77 88` 的报文。

## 常见问题

正常模式需要另一个活动节点应答。发送失败时请检查对端速率和总线终端电阻。
