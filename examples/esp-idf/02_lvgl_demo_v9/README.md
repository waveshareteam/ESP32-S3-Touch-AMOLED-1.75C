# 02_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## What It Does

Runs the LVGL 9 benchmark demo on the display using ESP Board Manager.

## Hardware Required

- ESP32-S3-Touch-AMOLED-1.75C development board

## How to Run

Run these commands from this example directory in an activated ESP-IDF environment. Keep the adjacent [common](../common/) directory in place.

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75c
idf.py set-target esp32s3 build flash monitor
```

## Expected Result

The display plays the benchmark scenes in sequence and then shows a frame-rate summary.

## Troubleshooting

- To run another demo, enable `lv_demo_music()` or `lv_demo_widgets()` in `main/main.c`.
