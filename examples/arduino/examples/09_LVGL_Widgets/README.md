# LVGL widgets

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Runs the widgets demo from the bundled Arduino LVGL library.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`09_LVGL_Widgets.ino`](09_LVGL_Widgets.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The LCD shows the controls. On the Touch model, tap or drag them to interact.

## Troubleshooting

If GT911 is missing, the demo continues without pointer input. Keep the bundled `lv_conf.h` beside the LVGL library.
