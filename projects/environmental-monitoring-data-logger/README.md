# Environmental Monitoring & Data Logger

**Controller:** STM32F103C8T6 Blue Pill (Cortex-M3, 3.3 V)  
**Sensor:** BME280 (temperature, relative humidity, pressure) over I²C  
**Storage:** microSD module over SPI  
**IDE:** STM32CubeIDE / STM32 HAL

## Objective
Acquire environmental measurements at a fixed interval and append timestamped CSV records to a microSD card. This demonstrates I²C sensor communication, SPI storage, periodic scheduling and data integrity.

## Block diagram
```text
BME280 --I2C--> STM32F103C8T6 --SPI--> microSD
                         |
                         +--> UART debug output (optional)
```

## Suggested pin assignment
| Function | Blue Pill pin |
|---|---|
| I2C1 SCL / SDA | PB6 / PB7 |
| SPI1 SCK / MISO / MOSI | PA5 / PA6 / PA7 |
| SD chip select | PA4 |
| UART1 TX / RX (optional) | PA9 / PA10 |

Use 3.3 V-compatible modules. Some microSD breakout boards include regulators and level shifters; others do not. Verify the board schematic. BME280 I²C address is commonly 0x76 or 0x77 depending on SDO. Add pull-ups if the breakout does not include them.

## Firmware architecture
Generate the STM32CubeIDE project for STM32F103C8Tx. Enable I2C1 and SPI1, configure a periodic tick/timer, and add a FAT filesystem middleware (FatFs) for SD card file handling. The provided source file is an integration outline; CubeMX-generated handles and FatFs files must be present in the project. Use the Bosch BME280 driver or a verified HAL-compatible driver; do not treat raw sensor registers as already compensated physical units.

## Data format
CSV header: `timestamp,temp_c,humidity_rh,pressure_hpa`. Check card mount and file-open/write return codes. Flush periodically, not on every byte. Handle missing sensor/card without blocking forever.

## Test checklist
- [ ] Confirm I²C address and read sensor chip ID
- [ ] Compare temperature/humidity/pressure with a reference instrument
- [ ] Mount and write to SD card
- [ ] Open CSV on a PC and verify rows and units
- [ ] Test missing card and sensor disconnect
- [ ] Verify sampling interval and behavior after reset

**Validation status:** system architecture and integration entry point provided. Sensor driver, CubeMX configuration and FatFs integration must be completed and validated in the target project; no logging results are claimed.
