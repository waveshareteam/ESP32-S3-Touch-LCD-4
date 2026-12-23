# LVGL 9 benchmark and widgets

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Recovers the shared I²C bus, starts the BSP display and runs the selected LVGL demo.

## Hardware Required

ESP32-S3-Touch-LCD-4 with GT911 touch.

## How to Run

For widgets, first run `idf.py -D IDF_TARGET=esp32s3 menuconfig` in ESP-IDF v6.1.1 and enable **LCD demo → Show interactive widgets instead of the benchmark**. For the default benchmark, run only the commands below.

```bash
idf.py -D IDF_TARGET=esp32s3 build flash monitor
```

## Expected Result

The benchmark cycles through rendering tests by default. In widgets mode you can operate the controls by touch.

## Troubleshooting

The BSP initializes GT911 during display startup. The LCD-only model requires a different input setup.
