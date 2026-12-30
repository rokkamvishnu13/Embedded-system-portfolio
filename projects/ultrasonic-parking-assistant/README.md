# Ultrasonic Parking Assistant

**Controller:** ATmega328P on Arduino Uno R3  
**Sensor:** HC-SR04  
**Feedback:** piezo buzzer

## Objective
Measure the distance to an obstacle using ultrasonic echo time and provide an audible warning whose repetition rate increases as the object approaches.

## Pin map
| HC-SR04 / buzzer | Uno |
|---|---|
| TRIG | D9 / PB1 |
| ECHO | D8 / PB0 |
| Buzzer driver/signal | D3 / PD3 |

HC-SR04 is commonly powered from 5 V and its ECHO output is 5 V, which is compatible with a 5 V ATmega328P input. Check the exact module. Use a transistor for a buzzer that exceeds GPIO current limits.

## Measurement
Send a trigger pulse of at least 10 µs. Measure ECHO high duration with Timer1. Approximate distance in cm as echo_time_us / 58 at room temperature. Timeout the measurement if no echo arrives; do not let the firmware hang.

## Build and tests
Build using AVR-GCC for ATmega328P at 16 MHz. Verify pulse timing with an oscilloscope/logic analyzer if available. Test with a flat target at measured distances and record error. Check no-echo, near-field and out-of-range behavior.

## Test checklist
- [ ] Trigger pulse width meets module requirement
- [ ] Echo timeout returns safely
- [ ] Distance estimate compared against ruler
- [ ] Buzzer warning increases as distance decreases
- [ ] No false continuous alarm when no echo is received

**Validation status:** firmware entry point and test plan provided; distance accuracy must be measured on the assembled system.
