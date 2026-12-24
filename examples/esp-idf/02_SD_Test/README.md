# microSD read, format and write

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

**This example formats the card and erases its contents.** After the display releases its command pins, the example tests file creation, renaming and reading over 1-bit SDMMC.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4 and an empty, writable microSD card.

## How to Run

In this directory with ESP-IDF v6.1.1 active, select the board and build. Before running the firmware, insert only an empty test card.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build
```

To flash and monitor the test, run `idf.py flash monitor` only after confirming that all data on the card can be erased.

## Expected Result

The monitor shows the card information and the contents of `foo.txt`. After formatting, the board writes and reads `nihao.txt`.

## Troubleshooting

Disabling the format-on-mount-failure option still leaves the explicit format after a successful read. Insert only a backed-up test card before boot.
