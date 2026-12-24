# 02_lvgl_demo_v9

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ESP Board Manager 在屏幕上运行 LVGL 9 的 benchmark 演示。

## 硬件需求

- ESP32-S3-Touch-AMOLED-1.75C 开发板

## 怎么运行

在已激活的 ESP-IDF 环境中，从本示例目录运行以下命令。请保留同级的 [common](../common/) 目录。

```bash
python -m pip install --upgrade esp-bmgr-assist
idf.py bmgr -b esp32_s3_touch_amoled_1_75c
idf.py set-target esp32s3 build flash monitor
```

## 预期现象

屏幕依次播放 benchmark 各个场景，结束后显示帧率汇总。

## 常见问题

- 想运行其他演示，在 `main/main.c` 中启用 `lv_demo_music()` 或 `lv_demo_widgets()`。
