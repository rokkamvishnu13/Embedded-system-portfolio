# 05 — Environmental Monitoring & Data Logger

**MCU:** STM32F103C8T6 Blue Pill (Cortex-M3, 3.3 V) · **IDE:** STM32CubeIDE / HAL  
**Sensor:** BME280 over I²C · **Storage:** microSD over SPI · **Time:** STM32 RTC with LSE/backup supply

## Objective
Acquire temperature, relative humidity and pressure at a fixed interval and append timestamped CSV records to a microSD card. The project demonstrates I²C sensor communication, SPI storage, RTC use and robust file handling.

## Architecture
BME280 --I²C--> STM32F103C8T6 --SPI--> microSD  
                         └── USART1 diagnostics

## Suggested pin assignment
| Function | Blue Pill pin |
|---|---|
| I2C1 SCL / SDA | PB6 / PB7 |
| SPI1 SCK / MISO / MOSI | PA5 / PA6 / PA7 |
| SD chip select | PA4 |
| USART1 TX / RX | PA9 / PA10 |

All peripherals must be 3.3 V compatible. Verify whether the SD breakout includes level shifting/regulation. BME280 address is typically 0x76 or 0x77 depending on SDO. Confirm pull-ups.

## Firmware dependencies and build
The source entry point uses CubeMX-generated HAL handles and requires:
1. STM32CubeIDE project for STM32F103C8Tx.
2. Bosch Sensortec BME280 SensorAPI (bme280.c/.h).
3. STM32Cube FatFs middleware plus an SPI SD-card disk I/O driver.
4. RTC configured with LSE; a backup cell is required to retain time without main power.

Follow [integration guide](Documentation/integration_guide.md) for pin/peripheral setup and dependencies. The current main.c is an integration scaffold, not a standalone buildable firmware package until those components are added and configured.

## Data format and error handling
CSV columns: timestamp,temp_c,humidity_rh,pressure_hpa. Use the Bosch compensation API rather than interpreting raw registers as physical units. Check mount/open/write/sync results. Missing SD media should be reported without blocking sensor acquisition indefinitely.

## Validation
Compare sensor readings with a reference instrument, verify RTC after cold boot, inspect CSV on a PC and test card removal/power interruption. **Hardware validation: not yet recorded.**
