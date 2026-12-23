# Battery voltage in LVGL 9

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Averages eight CH32V003 ADC readings and converts the result to volts.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch and a compatible battery.

## How to Run

In this directory with ESP-IDF v6.1.1 activated, run the following command.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The display and monitor show voltage and raw ADC counts about once a second.

## Troubleshooting

If the label shows `read failed`, check CH32V003 with the [IO expander example](../ioexpander/). The calculation uses `raw × 3.3 ÷ 1023 × 3`.
