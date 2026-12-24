# Analog clock

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Uses Arduino GFX to draw a clock face and update its hands.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`07_GFX_Clock.ino`](07_GFX_Clock.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The red second hand moves around the dial alongside the blue minute and white hour hands.

## Troubleshooting

The initial time comes from `__TIME__` at compilation. Each reset starts from that time.
