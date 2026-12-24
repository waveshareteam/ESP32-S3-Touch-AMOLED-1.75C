# 固件

[English](README.md) | [简体中文](README_ZH.md)

在 ESP32-S3-Touch-AMOLED-1.75C 开发板上实测过、可直接烧录的固件。每个文件都是从 `0x0` 烧录的合并镜像，文件名中的日期即版本。

| 文件 | 用途 |
| --- | --- |
| `ESP32-S3-Touch-AMOLED-1.75C_FactoryOnly_20261031.bin` | 出厂固件，适用于 ESP32-S3-Touch-AMOLED-1.75C，烧录地址 0x0 |
| `ESP32-S3-Touch-AMOLED-1.75C_FactoryOnly_20260114.bin` | 出厂固件，恢复开箱演示 |

用 esptool 烧录：

```bash
python -m pip install esptool
esptool.py --chip esp32s3 --port <PORT> erase_flash
esptool.py --chip esp32s3 --port <PORT> write_flash 0x0 ESP32-S3-Touch-AMOLED-1.75C_FactoryOnly_20261031.bin
```

[`brookesia/`](brookesia/) 目录存放带息屏功能的 Brookesia 固件源码。它不是可直接烧录的镜像，请按 [`brookesia/README_ZH.md`](brookesia/README_ZH.md) 中的步骤编译。
