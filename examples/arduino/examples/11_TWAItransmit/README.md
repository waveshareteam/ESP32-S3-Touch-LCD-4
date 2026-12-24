# CAN transmission

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Sends a standard eight-byte CAN frame once a second through TWAI.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a second CAN node at 500 kbit/s.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`11_TWAItransmit.ino`](11_TWAItransmit.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The receiver sees identifier `0x123` with payload `01 02 03 04 05 06 07 08`.

## Troubleshooting

Normal mode needs another active node to acknowledge frames. Check the peer bitrate and bus termination if transmission fails.
