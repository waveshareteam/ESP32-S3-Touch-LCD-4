# Touch drawing

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Reads GT911 contacts and draws the corresponding positions.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`03_Drawing_points.ino`](03_Drawing_points.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

Drag a finger to leave a trail of blue dots. The monitor prints touch coordinates.

## Troubleshooting

If GT911 is absent the sketch displays a message and skips drawing.
