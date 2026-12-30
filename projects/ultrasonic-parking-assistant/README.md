# 04 — Ultrasonic Parking Assistant

**MCU:** ATmega328P on Arduino Uno R3 · **Language/toolchain:** AVR-GCC / avr-libc  
**Sensor:** HC-SR04 · **Feedback:** piezo buzzer

## Objective
Measure obstacle distance from the HC-SR04 ECHO pulse and increase the audible warning rate as an object approaches.

## Pin map
| Signal | Uno pin | MCU pin |
|---|---|---|
| TRIG | D9 | PB1 |
| ECHO | D8 | PB0 |
| Buzzer | D3 | PD3 |

HC-SR04 is typically powered from 5 V and returns a 5 V ECHO signal; verify the exact module. Use a transistor driver if the buzzer current exceeds GPIO limits.

## Measurement principle
Send a trigger pulse of at least 10 µs. Timer1 runs at 16 MHz / 8 = 2 MHz, so each timer tick is 0.5 µs. Approximate distance in cm is echo_time_us / 58, equivalent to timer_ticks / 116. The firmware bounds both ECHO-edge waits; a timeout is treated as no valid reading.

## Alert bands
- Under 10 cm: fastest beep interval.
- 10–24 cm: medium interval.
- 25–49 cm: slow interval.
- 50 cm or more / no echo: buzzer off.

## Build
Compile for ATmega328P at 16 MHz:
`avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -Wall -Wextra -o parking.elf Source_Code/main.c`
Check timer pulse timing with a scope/logic analyzer where available.

## Limitations
Target angle/material, acoustic reflections, temperature and the sensor dead zone affect distance. This is an educational proximity alert, not an automotive safety device.

See [design notes](Documentation/design_notes.md) and [test plan](Documentation/test_plan.md). **Hardware validation: not yet recorded.**
