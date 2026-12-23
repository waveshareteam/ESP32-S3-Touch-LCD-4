# PCF85063 clock with LVGL

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Sets the PCF85063 clock and shows the date and time with LVGL.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`08_LVGL_PCF85063_simpleTime.ino`](08_LVGL_PCF85063_simpleTime.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The LCD updates the displayed time once a second.

## Troubleshooting

Booting resets the clock to the values in `setup()`. If the RTC probe fails, the sketch waits indefinitely.
