# PCF85063A alarm

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Sets the RTC and checks its alarm flag alongside the CH32V003 interrupt register.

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

The monitor prints the time once a second. The alarm is set for 09:00:02, two seconds after the initial time.

## Troubleshooting

Each boot writes the test date and time to the RTC. Change `s_set_time` and `s_set_alarm_time` together to test a different time.
