# LVGL 9 benchmark and widgets

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Recovers the shared I²C bus, starts the managed RGB display and runs the selected LVGL demo.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch.

## How to Run

With ESP-IDF v6.1.1 active, run the commands below for the benchmark. For widgets, run `idf.py menuconfig` after board selection and enable **LCD demo → Show interactive widgets instead of the benchmark** before building.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

The benchmark cycles through rendering tests by default. In widgets mode you can operate the controls by touch.

## Troubleshooting

Board Manager initializes GT911 during display startup. The LCD-only model requires a different input setup.
