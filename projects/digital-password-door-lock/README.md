# Digital Password-Based Door Lock

**Controller:** AT89C51  
**Input:** 4×4 matrix keypad  
**Feedback:** 16×2 LCD and buzzer  
**Actuator:** relay module or solenoid lock through a transistor/MOSFET driver

## 1. Objective
Accept a fixed-length PIN from a matrix keypad, compare it with the configured demo PIN and control a lock output. Display prompts and access status on the LCD.

## 2. Block diagram
```text
4x4 Keypad -> AT89C51 -> LCD
                    -> buzzer
                    -> transistor/relay driver -> electric latch
```

## 3. Suggested pin map
| Signal | AT89C51 pin |
|---|---|
| Keypad rows R0–R3 | P1.0–P1.3 |
| Keypad columns C0–C3 | P1.4–P1.7 |
| LCD D4–D7 | P2.4–P2.7 |
| LCD RS, E | P2.0, P2.1 |
| Lock driver input | P3.0 |
| Buzzer driver input | P3.1 |

LCD RW is tied to GND. The lock is driven through a suitable transistor/MOSFET and relay/solenoid driver, never directly from the MCU pin. Add a flyback diode across a DC inductive coil. Provide a separate correctly rated supply for the actuator and connect grounds appropriately.

## 4. Logic
1. Display a PIN prompt.
2. Scan keypad with row/column drive and debounce each key.
3. Collect the configured number of digits; allow clear and enter keys.
4. Compare the entered PIN with the demo PIN.
5. On match, pulse the lock output for a short configured interval and show access granted.
6. On mismatch, keep the lock de-energized and sound an alert.
7. Return to the locked state after every attempt.

## 5. Security note
This is an educational access-control prototype, not a production security device. A PIN stored in firmware is extractable and can be discovered from public source. Change the demo PIN before local testing, never publish a real credential, add rate limiting and tamper handling, and use a certified lock/controller for real premises. AT89C51 does not provide general-purpose data EEPROM for user-editable persistent PIN storage.

## 6. Build and test
Create a Keil C51 project, compile the source and test first with LEDs or a logic probe on the lock-driver output. Verify that wrong PINs never energize the actuator. Then test keypad debounce, clear/enter behavior, lock pulse duration and power-loss default state. Record results only after running tests.

## 7. Test checklist
- [ ] Every keypad key maps to the intended symbol
- [ ] Key bounce does not create duplicate digits
- [ ] Correct PIN activates output for bounded duration
- [ ] Incorrect PIN leaves lock output inactive
- [ ] Clear and enter keys work
- [ ] Power-up defaults to locked
- [ ] Driver and actuator supply remain within ratings

**Validation status:** design and firmware entry point provided; hardware security and actuator behavior require physical validation.
