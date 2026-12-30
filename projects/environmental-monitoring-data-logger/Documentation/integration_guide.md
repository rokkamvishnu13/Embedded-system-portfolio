# STM32 Environmental Logger — Integration Guide

Target STM32F103C8T6, 3.3 V. I2C1 PB6=SCL/PB7=SDA; SPI1 PA5=SCK/PA6=MISO/PA7=MOSI; SD CS=PA4; USART1 PA9/PA10. Enable RTC with LSE; use backup cell if time must survive main power loss.

Dependencies: CubeIDE project with CubeMX-generated HAL; Bosch Sensortec BME280 SensorAPI (bme280.c/.h); STM32Cube FatFs and compatible SPI SD disk I/O driver; FAT32 card. Main source is an integration entry point requiring these files.

Check BME280 chip ID 0x60 and address 0x76/0x77. Use Bosch compensation API for physical units. CSV: timestamp,temp_c,humidity_rh,pressure_hpa. Check mount/open/write/sync status; report absent SD without blocking acquisition indefinitely.

Validate RTC cold boot, sensor readings against reference, card removal/reinsert, CSV contents and power interruption. No data-integrity claim until tested.
