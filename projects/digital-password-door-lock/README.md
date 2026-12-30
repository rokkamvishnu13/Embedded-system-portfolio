# 02 — Digital Password-Based Door Lock

**MCU:** AT89C51 (8051) · **Language/toolchain:** C / Keil C51  
**Input:** 4×4 matrix keypad · **Feedback:** 16×2 LCD and buzzer  
**Actuator:** relay/solenoid through external transistor or MOSFET driver

## Objective
Collect a four-digit PIN, mask the entered digits, allow clear/submit actions and control a lock-driver output for a bounded interval after a correct PIN. Wrong attempts trigger audible feedback and a basic delay after repeated failures.

## Architecture
4×4 keypad → AT89C51 → LCD / buzzer / lock-driver stage

## Pin assignment
| Signal | MCU pin |
|---|---|
| Keypad rows R0–R3 | P1.0–P1.3 |
| Keypad columns C0–C3 | P1.4–P1.7 |
| LCD D4–D7 | P2.4–P2.7 |
| LCD RS, E | P2.0, P2.1 |
| Lock driver input | P3.0 |
| Buzzer driver input | P3.1 |

LCD RW is tied to GND. Never connect a relay coil or solenoid directly to an MCU pin. Use a rated driver, external actuator supply and flyback diode for a DC inductive coil.

## Firmware behavior
Source: [Source_Code/main.c](Source_Code/main.c).
- Rows are driven one at a time and columns are sampled.
- A short delay is used for basic debounce.
- Numeric keys are collected; '*' clears and '#' submits.
- Entered digits are shown as asterisks.
- Correct PIN pulses the lock output for two seconds.
- Three incorrect attempts trigger a ten-second demonstration delay.

The public demo PIN is 2580. Change it only in a private local test copy; do not publish a real credential.

## Build and test
Create an AT89C51 Keil C51 project, add main.c, set the oscillator, compile and review warnings. Test first with LEDs/logic probe on the driver outputs. Verify key mapping, debounce, clear/submit, wrong-PIN behavior, reset state and pulse duration before connecting an actuator.

## Security boundary
This is an educational access-control prototype, not a production lock. The PIN is stored in firmware and can be extracted. AT89C51 does not provide general-purpose user EEPROM. Production access control requires secure credential storage, stronger authentication, tamper handling and a certified controller.

See [design notes](Documentation/design_notes.md) and [test plan](Documentation/test_plan.md). **Hardware validation: not yet recorded.**
