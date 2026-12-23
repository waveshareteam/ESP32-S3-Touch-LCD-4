# RS485 echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives bytes on UART1 and sends them back over RS485.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and an RS485 peer set to 115200 baud, 8N1.

## How to Run

In this directory with ESP-IDF v6.1.1 activated, run the following command.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

Send a short text message from the peer. The peer receives the same bytes and the monitor prints `Recv str`.

## Troubleshooting

The board waits for incoming bytes. Send data first and match the 115200 baud rate fixed in the source.
