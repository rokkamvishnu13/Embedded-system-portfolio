# 01 — Digital Temperature Monitoring System

**MCU:** AT89C51 (8051) · **Language/toolchain:** C / Keil C51  
**Sensor:** LM35 · **ADC:** ADC0804 · **Display:** 16×2 HD44780 LCD

## Objective
Measure temperature from an LM35, convert the analog signal using an external ADC0804, and display the result. This project demonstrates why classic 8051 systems need external analog peripherals and how firmware coordinates sensor conversion and display updates.

## Architecture
LM35 → ADC0804 → AT89C51 → 16×2 LCD

## Electrical connections
| Signal | AT89C51 connection |
|---|---|
| ADC D0–D7 | P1.0–P1.7 |
| ADC /WR, /RD, /INTR | P3.6, P3.7, P3.2 |
| LCD D4–D7 | P2.4–P2.7 |
| LCD RS, E, RW | P2.0, P2.1, GND |
| LM35 OUT | ADC VIN+ |
| ADC VIN− | GND |

Set ADC0804 Vref/2 to 1.28 V for nominal 0–2.56 V full scale. Confirm the ADC clock network and control timing from its datasheet. Use a regulated supply and common ground.

## Firmware and calculation
Source: [Source_Code/main.c](Source_Code/main.c). The 8051 firmware initializes the LCD in 4-bit mode, starts ADC conversion, waits for completion with a bounded timeout, reads the ADC byte and updates the display. LM35 sensitivity is nominally 10 mV/°C. With the stated ADC reference, one count is approximately 10 mV, so the nominal count is approximately °C; use the general scaling equation if the reference differs.

## Build
1. Create an AT89C51 project in Keil µVision and add main.c.
2. Set the oscillator to match the target board.
3. Build and inspect compiler warnings.
4. Verify ADC timing and LCD wiring before connecting the sensor.
5. Recalibrate software delays for the actual oscillator/compiler.

## Engineering considerations
ADC reference tolerance, sensor tolerance, noise and wiring affect accuracy. ADC0804 has a conversion handshake and requires a valid clock. Software delays are oscillator-dependent. Do not treat the displayed value as a calibrated measurement until compared with a reference thermometer.

## Validation
See [design notes](Documentation/design_notes.md) and [test record](Documentation/test_results.md). **Hardware validation: not yet recorded.** Add actual ADC counts, reference readings, error and dated photos after testing.
