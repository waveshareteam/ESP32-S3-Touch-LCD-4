# ASCII table

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draws a grid of characters with the built-in GFX font.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`02_AsciiTable.ino`](02_AsciiTable.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

White glyphs appear on black with green and blue index labels.

## Troubleshooting

The grid is drawn once in `setup()`. A static display is expected.
