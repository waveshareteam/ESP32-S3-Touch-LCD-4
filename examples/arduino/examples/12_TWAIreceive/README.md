# CAN receive and echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives CAN frames through TWAI and retransmits each received frame.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a second CAN node at 500 kbit/s.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`12_TWAIreceive.ino`](12_TWAIreceive.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

Send one data frame from the second node and observe the echoed identifier and payload.

## Troubleshooting

Use a transmitter as the peer. Two echo nodes can keep retransmitting the same frame.
