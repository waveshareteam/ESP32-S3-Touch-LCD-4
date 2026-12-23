# CH32V003 diagnostics

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Exercises the buzzer, display and touch resets, backlight PWM and battery ADC over I²C.

## Hardware Required

ESP32-S3-Touch-LCD-4 or ESP32-S3-LCD-4.

## How to Run

In this directory with ESP-IDF v6.1.1 activated, run the following command.

```bash
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The buzzer sounds briefly and the backlight cycles through seven levels. The monitor then reports status and voltage every two seconds.

## Troubleshooting

The test only drives the backlight and reset lines for the panel. It leaves the LCD without a rendered image.
