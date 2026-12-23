# CAN transmission

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Sends a standard eight-byte CAN frame once a second through TWAI.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a second CAN node at 500 kbit/s.

## How to Run

In this directory with ESP-IDF v6.1.1 activated, run the following command.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The receiver sees identifier `0x123` with payload `11 22 33 44 55 66 77 88`.

## Troubleshooting

Normal mode needs another active node to acknowledge frames. Check the peer bitrate and bus termination if transmission fails.
