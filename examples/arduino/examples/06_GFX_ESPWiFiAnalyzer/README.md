# Wi-Fi analyzer

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Passively scans nearby 2.4 GHz Wi-Fi networks and plots channel use.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

Install Arduino-ESP32 3.3.11, set the sketchbook to `examples/arduino/` and open [`06_GFX_ESPWiFiAnalyzer.ino`](06_GFX_ESPWiFiAnalyzer.ino). Select **ESP32S3 Dev Module**, set the options below and upload.

| Tools | Value |
| --- | --- |
| USB CDC On Boot | Enabled |
| Flash Size | 16MB (128Mb) |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |

## Expected Result

The graph updates after each scan with signal strength by channel.

## Troubleshooting

The scan blocks while it checks each channel, then waits three seconds before scanning again.
