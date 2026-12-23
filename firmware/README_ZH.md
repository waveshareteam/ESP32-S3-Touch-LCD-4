# 出厂固件

[English](README.md) | [简体中文](README_ZH.md)

以下实测合并镜像用于恢复出厂演示，烧录起始地址为 `0x0`。请先核对板上型号，再选择对应文件。

| 文件 | 用途 |
| --- | --- |
| [ESP32-S3-LCD-4_FactoryOnly_20251218.bin](ESP32-S3-LCD-4_FactoryOnly_20251218.bin) | 无触摸版 |
| [ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin](ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin) | GT911 触摸版 |

擦除 Flash 会清空用户数据，请先备份。运行 `python -m pip install esptool` 安装工具，在本目录将 `<PORT>` 替换成实际串口，只执行对应型号的一组命令。

## ESP32-S3-LCD-4

```bash
esptool --chip esp32s3 --port <PORT> erase-flash
esptool --chip esp32s3 --port <PORT> write-flash 0x0 ESP32-S3-LCD-4_FactoryOnly_20251218.bin
```

## ESP32-S3-Touch-LCD-4

```bash
esptool --chip esp32s3 --port <PORT> erase-flash
esptool --chip esp32s3 --port <PORT> write-flash 0x0 ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin
```

可对照[校验清单](artifacts.json)核实文件大小和 SHA-256。出厂固件源码暂未包含在本仓库中。
