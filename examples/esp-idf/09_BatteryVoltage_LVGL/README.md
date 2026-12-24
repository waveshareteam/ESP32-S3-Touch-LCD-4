# Battery voltage in LVGL 9

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Averages eight CH32V003 ADC readings and converts the result to volts.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch and a compatible battery.

## How to Run

With ESP-IDF v6.1.1 active, run these commands in this example directory.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_lcd_4
idf.py build flash monitor
```

## Expected Result

The display and monitor show voltage and raw ADC counts about once a second.

## Troubleshooting

If the label shows `read failed`, check CH32V003 with the [IO expander example](../ioexpander/). The calculation uses `raw × 3.3 ÷ 1023 × 3`.
