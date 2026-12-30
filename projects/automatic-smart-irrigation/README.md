# Automatic Smart Irrigation System

**Controller:** ATmega328P on Arduino Uno R3  
**Sensor:** capacitive soil-moisture sensor (analog output)  
**Actuator:** low-voltage DC pump through logic-level MOSFET/relay driver

## Objective
Monitor soil moisture and automatically switch a small pump when the soil becomes dry. Use two thresholds (hysteresis) to prevent rapid on/off switching near one threshold.

## Block diagram
```text
Capacitive moisture sensor -> ADC0 / ATmega328P -> MOSFET driver -> DC pump
                                                   -> status LED
```

## Pin map
| Signal | Uno pin / MCU |
|---|---|
| Sensor analog output | A0 / PC0 |
| Pump driver input | D8 / PB0 |
| Status LED | D13 / PB5 |

Power the sensor according to its datasheet. The pump must use an external supply rated for its startup current. Use a logic-level MOSFET, gate resistor and gate pulldown; add a flyback diode for a brushed DC pump. Do not connect a pump directly to an MCU pin.

## Control strategy
Calibrate the sensor in dry and wet soil. ADC readings vary by sensor and module; do not assume a universal percentage formula. Define `DRY_THRESHOLD` and `WET_THRESHOLD` from measured readings. Pump turns on below the dry threshold and remains on until the wet threshold is reached.

## Build
Compile with AVR-GCC/avr-libc for ATmega328P at 16 MHz, or import the C file into a compatible AVR project. This is register-level C, not an Arduino sketch. Set fuses/clock assumptions to match the Uno bootloader or use ISP programming.

## Test checklist
- [ ] Record ADC values in air, dry soil and wet soil
- [ ] Confirm threshold direction for the chosen sensor
- [ ] Pump starts only at dry threshold
- [ ] Pump stops at wet threshold
- [ ] Reset/power loss leaves pump output off
- [ ] Test pump current and driver temperature safely

**Validation status:** firmware entry point and calibration procedure provided; no physical soil or pump measurements are claimed.
