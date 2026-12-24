# ESP-Brookesia Phone

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Runs the 480 × 480 dark phone interface with a calculator, drawing pad, Simple Conf and SquareLine. Separate tasks send CAN and RS485 messages.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch. Optional peers can monitor CAN at 500 kbit/s and RS485 at 115200 baud.

## How to Run

With ESP-IDF v6.1.1 active, run these commands in this example directory. Select the USB Serial/JTAG port for console logs so UART1 can carry RS485 traffic.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

Tap the calculator keys or draw red lines with a finger. The board sends CAN frame `0x123` and `RS485 OK!` about once a second.

## Troubleshooting

Phone navigation needs touch input. Keep ESP-Brookesia 0.5.0 with LVGL 9.2.2.
