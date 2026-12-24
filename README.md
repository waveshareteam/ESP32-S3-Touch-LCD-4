<div align="center">
  <h1>ESP32-S3-Touch-LCD-4</h1>
  <p><strong>4-inch 480 × 480 RGB LCD development boards with optional GT911 touch</strong></p>
  <p><strong>English</strong> | <a href="README_ZH.md">简体中文</a></p>
  <p>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml"><img alt="Build" src="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml/badge.svg"></a>
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/waveshareteam/ESP32-S3-Touch-LCD-4"></a>
    <a href="LICENSE"><img alt="License" src="https://img.shields.io/github/license/waveshareteam/ESP32-S3-Touch-LCD-4"></a>
  </p>
  <p>
    <a href="https://www.waveshare.com/product/esp32-s3-touch-lcd-4.htm">🛒 Product</a> &middot;
    <a href="https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml">📦 Firmware</a> &middot;
    <a href="examples/esp-idf/">🧩 ESP-IDF</a> &middot;
    <a href="examples/arduino/examples/">🔧 Arduino</a> &middot;
    <a href="https://docs.waveshare.com/ESP32-S3-Touch-LCD-4/">📖 Documentation</a>
  </p>
  <p><img src="docs/images/ESP32-S3-LCD-4-family.jpg" alt="ESP32-S3-Touch-LCD-4 / ESP32-S3-LCD-4" width="500"></p>
</div>

---

## ✨ Overview

The ESP32-S3-Touch-LCD-4 and ESP32-S3-LCD-4 share a 4-inch display and expansion interfaces. The Touch model adds a GT911 controller. Start with the IO expander test to check the backlight, or use the Arduino GFX sketches to draw on either model.

| Feature | Device or interface |
| --- | --- |
| MCU | ESP32-S3-WROOM-1-N16R8, Wi-Fi and Bluetooth LE |
| Memory | 16 MB Flash, 8 MB octal PSRAM |
| Display | 480 × 480 RGB LCD with serial control |
| Touch | GT911 over I²C on ESP32-S3-Touch-LCD-4 only |
| Peripherals | CH32V003 for power, resets, backlight, buzzer and battery ADC |
| Time and storage | PCF85063A RTC and 1-bit SDMMC microSD slot |
| Communication | TWAI/CAN and RS485 |
| ESP-IDF board | [waveshare/waveshare_boards 0.4.1](https://components.espressif.com/components/waveshare/waveshare_boards/versions/0.4.1) · `esp32_s3_touch_lcd_4` |

## 📦 Quick Start

1. Open a successful [Build](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/actions/workflows/build.yml) run and download the artifact for your example. If a [release](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/releases/latest) is available, you can download the corresponding `*-combined.zip` directly.
2. Extract the archives until you see `flash_combined.sh` and `flash_combined.bat`. Install esptool with `python -m pip install esptool`.
3. Connect the board by USB and replace `<PORT>` with its serial port.
4. From the extracted folder run `flash_combined.bat <PORT>` on Windows or `./flash_combined.sh <PORT>` on Linux.

To restore the factory demo, select the `FactoryOnly` file for the exact model in [firmware](firmware/). The two images are model-specific.

## 🧪 Examples

**Use an empty microSD card for the ESP-IDF SD test. It formats the card.** The ESP-IDF display examples initialize GT911 through Board Manager, so LCD-only boards need an adapted startup sequence.

### ESP-IDF

| Example | Function |
| --- | --- |
| [01_RS485_Test](examples/esp-idf/01_RS485_Test/) | RS485 echo |
| [02_SD_Test](examples/esp-idf/02_SD_Test/) | microSD read, format and write |
| [03_RTC_Test](examples/esp-idf/03_RTC_Test/) | PCF85063A alarm |
| [04_TWAIreceive](examples/esp-idf/04_TWAIreceive/) | CAN receive and echo |
| [05_TWAItransmit](examples/esp-idf/05_TWAItransmit/) | CAN transmission |
| [07_lvgl_demo_v9](examples/esp-idf/07_lvgl_demo_v9/) | LVGL 9 benchmark and widgets |
| [08_ESP32-S3-Touch-LCD-4-esp-brookesia](examples/esp-idf/08_ESP32-S3-Touch-LCD-4-esp-brookesia/) | ESP-Brookesia Phone |
| [09_BatteryVoltage_LVGL](examples/esp-idf/09_BatteryVoltage_LVGL/) | Battery voltage in LVGL 9 |
| [ioexpander](examples/esp-idf/ioexpander/) | CH32V003 diagnostics |

### Arduino

| Example | Function |
| --- | --- |
| [01_HelloWorld](examples/arduino/examples/01_HelloWorld/) | Draw text with Arduino GFX |
| [02_AsciiTable](examples/arduino/examples/02_AsciiTable/) | ASCII table |
| [03_Drawing_points](examples/arduino/examples/03_Drawing_points/) | Touch drawing |
| [05_GFX_PCF85063_simpleTime](examples/arduino/examples/05_GFX_PCF85063_simpleTime/) | PCF85063 clock with Arduino GFX |
| [06_GFX_ESPWiFiAnalyzer](examples/arduino/examples/06_GFX_ESPWiFiAnalyzer/) | Wi-Fi analyzer |
| [07_GFX_Clock](examples/arduino/examples/07_GFX_Clock/) | Analog clock |
| [08_LVGL_PCF85063_simpleTime](examples/arduino/examples/08_LVGL_PCF85063_simpleTime/) | PCF85063 clock with LVGL |
| [09_LVGL_Widgets](examples/arduino/examples/09_LVGL_Widgets/) | LVGL widgets |
| [10_LVGL_SD](examples/arduino/examples/10_LVGL_SD/) | microSD information |
| [11_TWAItransmit](examples/arduino/examples/11_TWAItransmit/) | CAN transmission |
| [12_TWAIreceive](examples/arduino/examples/12_TWAIreceive/) | CAN receive and echo |
| [13_RS485](examples/arduino/examples/13_RS485/) | RS485 communication |
| [14_LVGL_BatteryVoltage](examples/arduino/examples/14_LVGL_BatteryVoltage/) | Battery voltage display |

Use the bundled [Arduino libraries](examples/arduino/libraries/) with the supplied `lv_conf.h`. The Arduino sketches use LVGL 8.4.0.

## 🛠️ Development Environment

| Framework | Version | Examples |
| --- | --- | ---: |
| ESP-IDF | `v6.1.1` | 9 |
| Arduino-ESP32 | `3.3.11` | 13 |

Keep the ESP-IDF example directories together with `examples/esp-idf/common/`. From the example directory, install `esp-bmgr-assist`, run `idf.py bmgr -b esp32_s3_touch_lcd_4` and follow the example guide. Use this [board definition](https://github.com/waveshareteam/waveshare_boards/blob/v0.4.1/docs/BOARDS.md) for the CH32V003 model. The 4B uses different hardware.

The RS485 and Brookesia examples send console logs over USB Serial/JTAG to leave UART1 available for RS485. The [board options](.github/product.json) also list the Arduino settings.

## 📚 Resources

- [Touch V4.0 schematic and hardware notes](hardware/schematic/)
- [Product page](https://www.waveshare.com/product/esp32-s3-touch-lcd-4.htm)
- [Wiki](https://docs.waveshare.com/ESP32-S3-Touch-LCD-4/)

## 🤝 Support

- [Report an issue](https://github.com/waveshareteam/ESP32-S3-Touch-LCD-4/issues/new/choose) with your model, board revision and example path. For firmware issues include the recovery filename or build URL and manifest Git SHA.
- [Waveshare support](https://service.waveshare.com/)

## 📄 License

[Apache License 2.0](LICENSE).
