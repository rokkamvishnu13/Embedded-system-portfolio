# Digital Temperature Monitoring System

**Controller:** AT89C51 (8051)  
**Sensor:** LM35  
**ADC:** ADC0804  
**Display:** 16×2 LCD (HD44780-compatible)

## 1. Objective
Measure ambient temperature using an LM35, convert its analog output through an ADC0804 and display the temperature in °C on a character LCD. The project demonstrates sensor conditioning, external ADC interfacing and parallel LCD control.

## 2. Block diagram
```text
LM35 -> ADC0804 -> AT89C51 -> 16x2 LCD
                         -> optional over-temperature buzzer
```

## 3. Operating principle
The LM35 produces approximately 10 mV/°C. ADC0804 converts the analog voltage to an 8-bit value. With Vref/2 configured for a 0–2.56 V range, one ADC count represents 10 mV, making the nominal conversion approximately 1 count per °C. Calibrate the actual system and document ADC reference and sensor tolerances.

## 4. Suggested connections
| Signal | AT89C51 / module |
|---|---|
| ADC D0–D7 | P1.0–P1.7 |
| ADC /WR | P3.6 |
| ADC /RD | P3.7 |
| ADC INTR | P3.2 |
| ADC CS | GND (if permanently selected) |
| LCD D4–D7 | P2.4–P2.7 |
| LCD RS, E | P2.0, P2.1 |
| LCD RW | GND |
| LM35 OUT | ADC0804 VIN+ |
| LM35 GND / VS | GND / regulated supply per datasheet |

Connect ADC VIN− to GND for a unipolar measurement. Set Vref/2 to 1.28 V for the 0–2.56 V range. Confirm the ADC0804 clock circuit and control-signal polarity against its datasheet. Use a regulated supply and common ground.

## 5. Firmware
The `Source_Code/main.c` file is a Keil C51-oriented starter implementation for ADC readout and display. Confirm the oscillator frequency and delay constants for your board before use. The 8051 has no built-in ADC, so ADC0804 is an external peripheral.

## 6. Build and test
1. Create a Keil C51 project for AT89C51 and add `Source_Code/main.c`.
2. Configure the correct oscillator and generate the HEX file.
3. Wire the ADC, LM35 and LCD using the table above.
4. Test with a known voltage at ADC VIN+ before connecting the sensor.
5. Apply several stable temperatures and compare the display against a reference thermometer.
6. Record raw ADC count, calculated temperature, reference reading and error.

## 7. Test checklist
- [ ] LCD initialization and stable text
- [ ] ADC conversion changes with input voltage
- [ ] Zero/low-voltage input produces plausible reading
- [ ] LM35 readings respond to temperature changes
- [ ] Calibration error recorded across multiple points
- [ ] Power-up and sensor-disconnect behavior checked

## 8. Limitations and improvements
ADC resolution and reference accuracy limit measurement precision. Add averaging, sensor fault detection, calibration offset/gain, alarm threshold with hysteresis and non-blocking timing in a later revision.

**Validation status:** firmware/design documentation provided; hardware measurements must be performed and recorded by the builder.
