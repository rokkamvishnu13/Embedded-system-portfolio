# Digital Temperature Monitoring System using AT89C51

**Project category:** Embedded Systems  
**Controller:** AT89C51 (8051 family)  
**Language:** Embedded C  
**Development tools:** Keil µVision and Proteus  
**Status:** In development

## Objective
Develop a temperature monitoring system that reads an LM35 sensor, displays the temperature on a 16×2 LCD and activates an LED and buzzer when the temperature crosses a configured threshold.

## System blocks

```text
LM35 temperature sensor
        |
        v
ADC0804 analog-to-digital converter
        |
        v
AT89C51 microcontroller
        |
        +------> 16×2 LCD display
        |
        +------> LED and buzzer alert
```

## Components
| Component | Purpose |
|---|---|
| AT89C51 | Reads and processes digital temperature data |
| LM35 | Provides analog voltage proportional to temperature |
| ADC0804 | Converts the analog sensor output to digital data |
| 16×2 LCD | Displays the temperature reading |
| LED | Visual high-temperature indication |
| Buzzer | Audible high-temperature indication |

## Development plan
1. Understand the LM35 sensor output and ADC0804 operation.
2. Design and verify the sensor-to-ADC interface.
3. Connect the ADC0804 to the AT89C51.
4. Develop Embedded C routines for ADC reading and temperature conversion.
5. Interface and test the 16×2 LCD.
6. Add the temperature threshold and alert logic.
7. Simulate the complete circuit in Proteus.
8. Record test results and add verified screenshots and hardware details.

## Important design note
The AT89C51 does not include an internal ADC, so an external ADC0804 is used. The LM35 nominal output scale is 10 mV/°C. The final conversion formula depends on the ADC reference and circuit configuration; verify it against the actual design before relying on displayed readings.

## Current status
This project is in development. Firmware, simulation and hardware performance have not yet been validated. Add source files, circuit diagrams, simulation screenshots and test results here as they become available.

## Planned folder contents
- src/ — Embedded C source and header files
- circuit/ — circuit diagrams and Proteus files
- docs/ — design notes and references
- results/ — verified simulation screenshots and test records
