# CAN receive and echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives CAN frames through TWAI and retransmits each received frame.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and a second CAN node at 500 kbit/s.

## How to Run

With ESP-IDF v6.1.1 active, run these commands in this example directory.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

Send one data frame from the second node and observe the echoed identifier and payload.

## Troubleshooting

Use a transmitter as the peer. Two echo nodes can keep retransmitting the same frame.
