# RS485 echo

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Receives bytes on UART1 and sends them back over RS485.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and an RS485 peer set to 115200 baud, 8N1.

## How to Run

With ESP-IDF v6.1.1 active, run these commands in this example directory. Select the USB Serial/JTAG port for console logs so UART1 can carry RS485 traffic.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

Send a short text message from the peer. The peer receives the same bytes and the monitor prints `Recv str`.

## Troubleshooting

The board waits for incoming bytes. Send data first and match the 115200 baud rate in the board configuration.
