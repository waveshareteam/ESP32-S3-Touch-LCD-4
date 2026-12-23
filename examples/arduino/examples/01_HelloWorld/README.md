# Hello World

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Draws text on the RGB display with Arduino GFX.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`01_HelloWorld.ino`](01_HelloWorld.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

A red `Hello World!` appears first. After five seconds, another message appears every second at a random position and size.

## Troubleshooting

If the screen stays dark, check the 115200 baud monitor for CH32V003 or GFX initialization errors.
