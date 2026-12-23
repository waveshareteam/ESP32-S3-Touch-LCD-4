# Battery voltage display

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Reads the battery ADC through WS_CH32_IO and updates an LVGL label.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a compatible battery.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`14_LVGL_BatteryVoltage.ino`](14_LVGL_BatteryVoltage.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The LCD and USB serial monitor report voltage and ADC counts once a second.

## Troubleshooting

If `read failed` appears, check the serial log for CH32V003 initialization errors.
