# RS485 communication

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Periodically sends text on the RS485 bus and reads replies.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and an RS485 peer set to 115200 baud, 8N1.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`13_RS485.ino`](13_RS485.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The peer receives `Hello, UART!` repeatedly. Received text is logged at the info level.

## Troubleshooting

The receive window is 20 ms per cycle. Use a peer that replies promptly.
