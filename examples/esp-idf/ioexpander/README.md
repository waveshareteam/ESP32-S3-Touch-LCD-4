# CH32V003 diagnostics

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Exercises the buzzer, display and touch resets, backlight PWM and battery ADC over I²C.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

With ESP-IDF v6.1.1 active, run these commands in this example directory.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

The buzzer sounds briefly and the backlight cycles through seven levels. The monitor then reports status and voltage every two seconds.

## Troubleshooting

The test only drives the backlight and reset lines for the panel. It leaves the LCD without a rendered image.
