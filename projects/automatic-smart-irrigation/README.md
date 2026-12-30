# 03 — Automatic Smart Irrigation System

**MCU:** ATmega328P on Arduino Uno R3 · **Language/toolchain:** AVR-GCC / avr-libc  
**Sensor:** capacitive soil-moisture sensor · **Actuator:** low-voltage DC pump through MOSFET/relay driver

## Objective
Sample soil moisture using the ATmega328P ADC and switch a pump using a two-threshold hysteresis controller. Hysteresis reduces rapid switching when the sensor reading fluctuates near a boundary.

## Architecture
Moisture sensor → ADC0 → ATmega328P → pump driver → DC pump

## Pin map
| Signal | Uno pin | MCU pin |
|---|---|---|
| Sensor analog output | A0 | PC0 / ADC0 |
| Pump driver input | D8 | PB0 |
| Status LED | D13 | PB5 |

The pump requires a separate supply rated for startup/stall current. Use a logic-level MOSFET with gate resistor and pulldown, or a suitable relay driver. Add flyback protection for a brushed DC pump. Do not power the pump from the MCU pin or board regulator.

## Control logic
Source: [Source_Code/main.c](Source_Code/main.c). ADC0 is sampled; when the reading crosses the dry threshold the pump turns on, and it remains on until the wet threshold is reached. Between thresholds, the previous state is retained.

The current code assumes higher ADC readings indicate drier soil. This varies by sensor. Calibrate with the selected sensor and soil before changing thresholds. Firmware is register-level C, not an Arduino sketch.

## Build
Compile for ATmega328P at 16 MHz using AVR-GCC and avr-libc. Confirm clock/fuse settings match the Uno board. Build command example:
`avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -Wall -Wextra -o irrigation.elf Source_Code/main.c`
Convert ELF to HEX with avr-objcopy or use the IDE/Makefile flow of your choice.

## Improvements before unattended operation
Add maximum pump-on duration, low-water detection, sensor-disconnect handling, manual override and watchdog recovery. The current code is a basic control baseline.

See [design notes](Documentation/design_notes.md) and [test plan](Documentation/test_plan.md). **Hardware validation: not yet recorded.**
