# Factory firmware

[English](README.md) | [简体中文](README_ZH.md)

These tested images restore the factory demo. Check the printed model before choosing a file. Each image starts at `0x0`.

| File | Purpose |
| --- | --- |
| [ESP32-S3-LCD-4_FactoryOnly_20251218.bin](ESP32-S3-LCD-4_FactoryOnly_20251218.bin) | LCD-only model |
| [ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin](ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin) | GT911 touch model |

Back up your data before erasing Flash. Install esptool with `python -m pip install esptool`. From this folder, replace `<PORT>` with your serial port and run only the block for your model.

## ESP32-S3-LCD-4

```bash
esptool --chip esp32s3 --port <PORT> erase-flash
esptool --chip esp32s3 --port <PORT> write-flash 0x0 ESP32-S3-LCD-4_FactoryOnly_20251218.bin
```

## ESP32-S3-Touch-LCD-4

```bash
esptool --chip esp32s3 --port <PORT> erase-flash
esptool --chip esp32s3 --port <PORT> write-flash 0x0 ESP32-S3-Touch-LCD-4_FactoryOnly_20251122.bin
```

Check the image size and SHA-256 against [the recorded values](artifacts.json). Factory source code is currently absent from this repository.
