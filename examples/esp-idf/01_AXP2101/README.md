# 01_AXP2101

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Reads the AXP2101 power management unit over I2C and logs power rail, battery and charging data.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.75C development board
- Lithium battery (optional)

## How to Run

Run these commands from this example directory in an activated ESP-IDF environment. Keep the adjacent [common](../common/) directory in place.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75c
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The serial monitor prints the state and voltage of every power rail once, then the charging state and the battery, VBUS and system voltages every second. The display stays off.

## Troubleshooting

- `PMU READ FAILED!`: check the I2C pins under **AXP2101 PMU Configuration** in `idf.py menuconfig` (SDA GPIO15, SCL GPIO14).
