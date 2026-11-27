# Changing flash size and partition table (ESP-IDF 5.2.2, ESP32)

## Problem
Build failed after adding the HTTP server and embedded web files:

    Error: app partition is too small for binary 05_wifi_application.bin size 0x10e690
    Part 'factory' size 0x100000 (overflow 0xe690)

The binary (~1.06 MB) was larger than the 1 MB factory partition.
The boot log also warned: detected flash size 4096k, image header says 2048k.
The board has 4 MB flash, but the project was set to 2 MB.

## Cause
- Default partition table: nvs + phy_init + one 1 MB factory app.
- The course (ESP-IDF 5.x) removes the factory slot and uses two OTA slots.
- Two 1.5 MB slots plus nvs/otadata/phy_init need about 3 MB, so 2 MB flash is not enough.

## Fix
1. Created partitions.csv in the project root:

       # Name,   Type, SubType, Offset,   Size
       nvs,      data, nvs,     0x9000,   0x4000
       otadata,  data, ota,     0xd000,   0x2000
       phy_init, data, phy,     0xf000,   0x1000
       ota_0,    app,  ota_0,   0x10000,  0x180000
       ota_1,    app,  ota_1,   0x190000, 0x180000

2. idf.py menuconfig:
   - Serial flasher config -> Flash size -> 4 MB
   - Partition Table -> Custom partition table CSV
   - Custom partition CSV file -> partitions.csv
3. Verified with: grep -E "FLASHSIZE|PARTITION_TABLE_CUSTOM" sdkconfig
4. idf.py build, idf.py erase-flash, idf.py flash monitor

## Result
- Build: app slot 30% free.
- Boot log: SPI Flash Size 4MB, partitions nvs/otadata/phy_init/ota_0/ota_1, no flash-size warning.
- Harmless after erase-flash: RF calibration data missing (full calibration once).

## Lessons
- Read the size-check error: it names the partition and the overflow.
- Erase flash after changing the partition table.
- OTA needs two app slots so the running image stays intact while the update is written.
- A partition or flash-size change is software only and cannot damage the board.

## Side note
Browser showed "wrong password" at 192.168.0.1 because the laptop was not connected
to the ESP32's AP. Check which network the client is on before debugging the server.
