# CAN receive and echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives CAN frames through TWAI and retransmits each received frame.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a second CAN node at 500 kbit/s.

## How to Run

In this directory with ESP-IDF v6.1.1 activated, run the following command.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

Send one data frame from the second node and observe the echoed identifier and payload.

## Troubleshooting

Use a transmitter as the peer. Two echo nodes can keep retransmitting the same frame.
