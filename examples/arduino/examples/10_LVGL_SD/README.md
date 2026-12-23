# microSD information

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Mounts a microSD card in 1-bit mode and lists the root directory in LVGL.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a microSD card.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`10_LVGL_SD.ino`](10_LVGL_SD.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The screen shows the card type, capacity and a list of entries.

## Troubleshooting

The text buffer is limited to 256 bytes, so a long listing can be truncated. Insert the card before startup.
