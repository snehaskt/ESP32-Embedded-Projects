# 05_wifi_application: ESP32 WiFi + HTTP server + OTA

ESP32 firmware (ESP-IDF 5.2.2, FreeRTOS) that runs a soft AP, serves a web page,
and updates its own firmware over WiFi (OTA). Built while following the Udemy course
"IoT Application Development with the ESP32 using the ESP-IDF"; the extensions and
debugging notes are my own.

## Features
- Soft AP (AP+STA mode) with static IP 192.168.0.1 and DHCP server
- WiFi application task with a FreeRTOS message queue and event handler
- RGB status LED (LEDC PWM)
- HTTP server (port 80) serving embedded web files: index.html, app.css, app.js, jQuery, favicon
- OTA firmware update through the web page, with status polling and automatic reboot

## Hardware
ESP32 DevKit (4 MB flash), RGB LED with resistors.

## Partition table (partitions.csv)
| Name | Type | Offset | Size |
|------|------|--------|------|
| nvs | data | 0x9000 | 16 KB |
| otadata | data | 0xd000 | 8 KB |
| phy_init | data | 0xf000 | 4 KB |
| ota_0 | app | 0x10000 | 1.5 MB |
| ota_1 | app | 0x190000 | 1.5 MB |

No factory slot. The update is written to the inactive OTA slot, `otadata` records
which slot boots next, so a failed update leaves the old firmware intact.

## HTTP endpoints
| URI | Method | Purpose |
|-----|--------|---------|
| / | GET | index.html |
| /app.css, /app.js, /jquery-3.3.1.min.js, /favicon.ico | GET | web assets |
| /OTAupdate | POST | receives the .bin and writes it to the inactive slot |
| /OTAstatus | POST | returns update status and firmware compile time |

## Build and flash (first time, over USB)
    idf.py menuconfig      # Flash size 4 MB, custom partition table: partitions.csv
    idf.py build
    idf.py erase-flash
    idf.py flash monitor

## How to do an OTA update
1. Build the new firmware: `idf.py build`
2. Connect your laptop or phone to the ESP32's WiFi
3. Open http://192.168.0.1
4. Select build/05_wifi_application.bin and click Update Firmware
5. Wait for the reboot countdown, then reconnect

## Verification
Built a second version with a different AP SSID and page background colour, uploaded it
through the web page, and confirmed the new SSID and colour appeared after reboot, with
the app loading from the other OTA slot.

## Debugging notes
1. Build failed: "app partition is too small" (binary 0x10e690 vs 1 MB factory).
   Fix: custom partition table with two 1.5 MB OTA slots and 4 MB flash size.
2. OTA page stuck on "loading". The device log showed 404 and 405 errors:
   - URI registered as "/ OTAupdate" (stray space) instead of "/OTAupdate"
   - /OTAstatus registered as GET while app.js sends POST
   Fix: matched the C registrations to app.js. HTTP URIs are case- and space-sensitive.
3. "Wrong password" in the browser: the laptop was not connected to the ESP32's AP.

## Status
- [x] WiFi soft AP
- [x] HTTP server
- [x] OTA update
- [ ] Sensor readings on the page (BME680)
- [ ] Station mode, NVS, SNTP
- [ ] AWS IoT MQTT
