<div align="center">
  <h1>ESP32-S3-Touch-LCD-4</h1>
  <p><strong>4 英寸 480 × 480 RGB 液晶开发板，提供 GT911 触摸版和无触摸版</strong></p>
  <p><a href="README.md">English</a> | <strong>简体中文</strong></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml"><img alt="构建" src="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/releases/latest"><img alt="最新版本" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-LCD-4"></a>
    <a href="LICENSE"><img alt="许可证" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-LCD-4"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/product/esp32-s3-touch-lcd-4.htm">🛒 产品</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml">📦 固件</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.net/ESP32-S3-Touch-LCD-4/">📖 文档</a>
  </p>
  <p><img src="docs/images/ESP32-S3-LCD-4-family.jpg" alt="ESP32-S3-Touch-LCD-4 / ESP32-S3-LCD-4" width="500"></p>
</div>

---

## ✨ 概述

ESP32-S3-Touch-LCD-4 和 ESP32-S3-LCD-4 共用 4 英寸显示屏和扩展接口，触摸版另配 GT911 控制器。首次使用可先运行 IO 扩展自检，检查背光和蜂鸣器。两款板都可以使用 Arduino GFX 示例测试显示。

| 功能 | 器件或接口 |
| --- | --- |
| 主控 | ESP32-S3-WROOM-1-N16R8，支持 Wi-Fi 和低功耗蓝牙 |
| 存储 | 16 MB Flash，8 MB 八线 PSRAM |
| 显示 | 480 × 480 RGB 液晶屏，串行控制 |
| 触摸 | I²C 接口 GT911，仅 ESP32-S3-Touch-LCD-4 配备 |
| 辅助控制 | CH32V003 控制供电、复位、背光和蜂鸣器，采集电池电压 |
| 时钟与存储卡 | PCF85063A 实时时钟，单线 SDMMC 接口 microSD 卡槽 |
| 通信 | TWAI/CAN、RS485 |
| ESP-IDF 板卡 | [waveshare/waveshare_boards 0.4.1](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1) · `esp32_s3_touch_lcd_4` |

## 📦 快速开始

1. 打开一次成功的 [Build 构建](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml)，下载目标示例的产物。若已有[发布版本](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/releases/latest)，也可直接下载对应的 `*-combined.zip`。
2. 逐层解压至看到 `flash_combined.sh` 和 `flash_combined.bat`，运行 `python -m pip install esptool` 安装烧录工具。
3. 通过 USB 连接开发板，将 `<PORT>` 换成实际串口。
4. 进入解压目录，在 Windows 中运行 `flash_combined.bat <PORT>`，在 Linux 中运行 `./flash_combined.sh <PORT>`。

如需恢复出厂演示，请在 [firmware 目录](firmware/)下载对应型号且文件名含 `FactoryOnly` 的固件。触摸版和无触摸版分别使用各自的镜像。

## 🧪 示例

**ESP-IDF 的 SD 测试会格式化存储卡，请使用空卡。** ESP-IDF 显示示例会通过 Board Manager 初始化 GT911，无触摸版需要调整启动流程。

### ESP-IDF

| 示例 | 功能 |
| --- | --- |
| [01_RS485_Test](examples/esp-idf/01_RS485_Test/README_ZH.md) | RS485 回显 |
| [02_SD_Test](examples/esp-idf/02_SD_Test/README_ZH.md) | microSD 读写与格式化 |
| [03_RTC_Test](examples/esp-idf/03_RTC_Test/README_ZH.md) | PCF85063A 闹钟 |
| [04_TWAIreceive](examples/esp-idf/04_TWAIreceive/README_ZH.md) | CAN 接收与回发 |
| [05_TWAItransmit](examples/esp-idf/05_TWAItransmit/README_ZH.md) | CAN 发送 |
| [07_lvgl_demo_v9](examples/esp-idf/07_lvgl_demo_v9/README_ZH.md) | LVGL 9 性能测试与控件 |
| [08_ESP32-S3-Touch-LCD-4-esp-brookesia](examples/esp-idf/08_ESP32-S3-Touch-LCD-4-esp-brookesia/README_ZH.md) | ESP-Brookesia 手机界面 |
| [09_BatteryVoltage_LVGL](examples/esp-idf/09_BatteryVoltage_LVGL/README_ZH.md) | LVGL 9 电池电压显示 |
| [ioexpander](examples/esp-idf/ioexpander/README_ZH.md) | CH32V003 自检 |

### Arduino

| 示例 | 功能 |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/README_ZH.md) | 使用 Arduino GFX 绘制文字 |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/README_ZH.md) | ASCII 字符表 |
| [03_Drawing_points](examples/arduino/examples/03_Drawing_points/README_ZH.md) | 触摸绘点 |
| [05_GFX_PCF85063_simpleTime](examples/arduino/examples/05_GFX_PCF85063_simpleTime/README_ZH.md) | Arduino GFX 实时时钟 |
| [06_GFX_ESPWiFiAnalyzer](examples/arduino/examples/06_GFX_ESPWiFiAnalyzer/README_ZH.md) | Wi-Fi 信道分析 |
| [07_GFX_Clock](examples/arduino/examples/07_GFX_Clock/README_ZH.md) | 模拟时钟 |
| [08_LVGL_PCF85063_simpleTime](examples/arduino/examples/08_LVGL_PCF85063_simpleTime/README_ZH.md) | LVGL 实时时钟 |
| [09_LVGL_Widgets](examples/arduino/examples/09_LVGL_Widgets/README_ZH.md) | LVGL 控件 |
| [10_LVGL_SD](examples/arduino/examples/10_LVGL_SD/README_ZH.md) | microSD 信息 |
| [11_TWAItransmit](examples/arduino/examples/11_TWAItransmit/README_ZH.md) | CAN 发送 |
| [12_TWAIreceive](examples/arduino/examples/12_TWAIreceive/README_ZH.md) | CAN 接收与回发 |
| [13_RS485](examples/arduino/examples/13_RS485/README_ZH.md) | RS485 通信 |
| [14_LVGL_BatteryVoltage](examples/arduino/examples/14_LVGL_BatteryVoltage/README_ZH.md) | 电池电压显示 |

请使用随附的 [Arduino 库](examples/arduino/libraries/)和 `lv_conf.h`。Arduino 草图使用 LVGL 8.4.0。

## 🛠️ 开发环境

| 框架 | 版本 | 示例数 |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 9 |
| Arduino-ESP32 | `3.3.11` | 13 |

请将 ESP-IDF 示例和 `examples/esp-idf/common/` 保持在原目录结构内。安装 `esp-bmgr-assist` 后，在示例目录执行 `idf.py bmgr -b esp32_s3_touch_lcd_4`，再按示例说明操作。此[板卡定义](https://github.com/waveshareteam/waveshare_boards/blob/v0.4.1/docs/BOARDS_ZH.md)适用于使用 CH32V003 的型号，4B 的硬件不同。

RS485 和 Brookesia 示例使用 USB Serial/JTAG 输出控制台日志，UART1 专用于 RS485。[开发板配置](.github/product.json)中还列有 Arduino 参数。

## 📚 资料

- [触摸版 V4.0 原理图与硬件说明](hardware/schematic/README_ZH.md)
- [产品页](https://www.waveshare.com/product/esp32-s3-touch-lcd-4.htm)
- [中文文档](https://docs.waveshare.net/ESP32-S3-Touch-LCD-4/)

## 🤝 支持

联系[微雪技术支持](https://docs.waveshare.net/ESP32-S3-Touch-LCD-4/Technical-Support/)时，请注明型号、硬件版本和示例路径。若涉及固件，请附上出厂文件名或构建链接及清单中的 Git SHA。

## 📄 许可证

[Apache License 2.0](LICENSE)。
