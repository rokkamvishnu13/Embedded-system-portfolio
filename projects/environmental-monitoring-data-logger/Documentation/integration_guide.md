# STM32 Environmental Logger — Integration Guide

## CubeMX pin plan
STM32F103C8T6, 3.3 V logic. I2C1 PB6=SCL/PB7=SDA; SPI1 PA5=SCK/PA6=MISO/PA7=MOSI; SD CS=PA4; USART1 PA9/PA10 for diagnostics. Enable RTC with LSE; add a backup cell if time must survive main power loss.

## Dependencies
Create a CubeIDE project for STM32F103C8Tx with generated HAL initialization. Add Bosch Sensortec BME280 SensorAPI (bme280.c/.h), STM32Cube FatFs middleware and an SPI SD-card disk I/O driver compatible with the selected breakout. Format the card FAT32. The main source is an integration entry point and depends on these generated/vendor files.

## Sensor and storage
Check BME280 chip ID 0x60 and address 0x76/0x77. Use Bosch compensation API for physical units; raw ADC registers are not temperature/humidity/pressure values. CSV columns: timestamp,temp_c,humidity_rh,pressure_hpa. Check every mount/open/write/sync result. If the card is absent, report the storage fault over UART without blocking sensor acquisition indefinitely.

## Validation
Check RTC after cold boot, compare sensor values with a reference instrument, remove/reinsert SD, inspect CSV on PC, and test power interruption. Do not claim data integrity until tested.
