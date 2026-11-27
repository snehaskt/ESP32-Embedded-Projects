# ESP32 Embedded Projects

ESP32 development, ESP-IDF experiments, FreeRTOS, peripherals, Wi-Fi, IoT and embedded applications.

A collection of embedded development projects using ESP32 and ESP-IDF.

## Development Environment

- Controller: ESP32-WROOM-32
- Framework: ESP-IDF v5.2.2
- IDE: Visual Studio Code
- Operating System: Ubuntu 22.04 LTS
- Language: Embedded C

## Build

The repository root builds `05_wifi_application` by default:

```bash
idf.py build
```

To build a different project, run `idf.py build` from that project's directory.

## Projects

## Projects

| Project | Description | Status |
|---|---|---|
| 01_hello_world | First ESP-IDF application | Completed |
| 03_bme680 | BME680 sensor library integration | Completed |
| 04_rgb_status_led | RGB application status LED | Completed |
| 05_wifi_application | Wi-Fi access point and task-based app | Completed |

## Learning Topics

- ESP-IDF project structure
- GPIO and peripheral interfacing
- FreeRTOS
- I2C and SPI
- Wi-Fi and networking
- HTTP Server
- OTA firmware updates
- MQTT and AWS IoT

## Author

Snehas
