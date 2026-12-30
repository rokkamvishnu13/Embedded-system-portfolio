# Project 02 — Digital Password-Based Door Lock System

**Controller:** AT89C51 (8051 family)  
**Project status:** Planned — documentation and design proposal  
**Category:** Embedded Systems · Keypad Interfacing · GPIO · Actuator Control

> **Status honesty:** This repository currently documents the proposed design. Firmware, circuit, simulation screenshots and hardware results must be added only after they are implemented and tested.

## 1. Project overview

The Digital Password-Based Door Lock System is an educational access-control prototype. A user enters a PIN through a 4×4 matrix keypad. The AT89C51 scans the keypad and compares the entered PIN with a configured password. If the password matches, the controller commands a servo motor to move the model door latch to the unlocked position. If the password is incorrect, access is denied and an error indication is provided.

The prototype demonstrates how a microcontroller reads digital inputs, processes a sequence, makes a decision and controls an output device.

## 2. Objectives

- Interface a 4×4 matrix keypad with the AT89C51.
- Understand row-column keypad scanning and key debouncing.
- Display prompts and masked password characters on a 16×2 LCD.
- Compare the entered PIN with a configured password.
- Control a servo-based model latch after successful authentication.
- Add a limited retry count and temporary lockout after repeated failures.
- Organize firmware and test evidence in a reproducible project structure.

## 3. Proposed system block diagram

```text
       +------------------+
       |   4x4 Keypad     |
       +--------+---------+
                |
                v
       +------------------+       +------------------+
       |                  |------>| 16x2 LCD         |
       |     AT89C51      |       | Status / Prompt  |
       |                  |       +------------------+
       |                  |
       |                  |------> Buzzer / LED
       |                  |
       |                  |------> Servo motor
       +------------------+          |
                                     v
                              Model door latch
```

## 4. Proposed components

| Component | Purpose |
|---|---|
| AT89C51 development board or correctly wired AT89C51 circuit | Main controller |
| 4×4 matrix keypad | PIN input |
| 16×2 LCD (HD44780-compatible) | User prompts and status |
| Small servo motor | Demonstration latch movement |
| Buzzer and LEDs | Success / error feedback |
| 11.0592 MHz crystal and reset circuit | Clock and reset for a bare MCU circuit |
| Regulated 5 V logic supply | MCU, keypad and LCD supply |
| Separate suitable servo supply | Servo motor current |
| Common ground connection | Shared signal reference |

Check the voltage and current requirements of the exact modules before wiring them.

## 5. Proposed pin connections

The following is a **starting pin plan**, not a verified schematic. Confirm it against the exact AT89C51 package, board wiring and peripheral modules before building.

| AT89C51 pin/port | Connect to | Notes |
|---|---|---|
| P1.0–P1.3 | Keypad rows R1–R4 | Row scan outputs |
| P1.4–P1.7 | Keypad columns C1–C4 | Column reads |
| P2.0–P2.7 | LCD D0–D7 | 8-bit LCD data bus |
| P3.5 | LCD RS | Register select |
| P3.6 | LCD E | Enable; pulse as required |
| LCD RW | GND | Write-only operation |
| P3.7 | Servo signal | Timer-based pulse generation; ensure external-memory bus is not being used |
| P3.4 | Buzzer driver input | Use a suitable transistor driver if required |
| GND | Common ground | MCU, LCD and servo supply grounds must share a reference |

**Important electrical notes**

- Do not power a servo directly from an AT89C51 GPIO pin. Use a suitable external supply sized for the servo's stall current and connect grounds together.
- A bare AT89C51 circuit needs a correct clock and reset arrangement. A development board may already provide these.
- Port 0 on a classic 8051 is open-drain and generally needs external pull-ups when used as GPIO; this proposed mapping avoids Port 0.
- Verify LCD logic levels, contrast wiring and backlight current limiting for the module in use.
- The servo's mechanical linkage must not jam or create a pinch hazard.

## 6. Working principle

1. On reset, initialize the LCD, keypad interface and actuator output.
2. Display a prompt asking the user to enter the PIN.
3. Scan the keypad by driving one row at a time and reading the column inputs.
4. Debounce each detected key and wait for key release to avoid duplicate entries.
5. Display a masked character instead of revealing the entered PIN.
6. When the user presses the confirmation key, compare the entered sequence with the configured PIN.
7. If it matches, display an access-granted message, sound the success indication and command the servo to the unlocked position.
8. After a configured unlock interval, return the servo to the locked position.
9. If it does not match, display access denied, provide an error indication and increment the failed-attempt counter.
10. After (for example) three consecutive failures, temporarily reject new attempts for a defined lockout interval. Reset the failure counter after a successful entry.

The PIN, unlock duration, lockout duration and servo pulse limits must be selected and validated during implementation.

## 7. Firmware design

Suggested modules:

- `keypad.c / keypad.h` — row-column scanning, key mapping and debouncing.
- `lcd.c / lcd.h` — LCD initialization and display functions.
- `password.c / password.h` — PIN entry buffer and comparison.
- `servo.c / servo.h` — timer-based servo pulse generation and position control.
- `main.c` — state machine, access decision, retry count and lockout.
- `config.h` — pin assignments and configurable timings.

### Suggested state machine

```text
          +------+
          | INIT |
          +--+---+
             |
             v
       +-----------+
       | ENTER PIN |
       +-----+-----+
             |
       Confirm key
             |
             v
       +-------------+
       | CHECK PIN   |
       +------+------+
          /       \
      Match      No match
        |            |
        v            v
 +-------------+  +-------------+
 | UNLOCK DOOR |  | DENY ACCESS |
 +------+------+  +------+------+
        |                |
        v          Retry limit?
 +-------------+     /       \
 | AUTO-LOCK   |   No         Yes
 +------+------+    |          |
        |            +----> LOCKOUT
        +-----> ENTER PIN
```

### Security and implementation notes

- A PIN stored as a constant in program memory is suitable only for a basic learning prototype. It is not secure credential storage.
- On a classic AT89C51, do not assume there is user EEPROM available for changing and retaining a PIN. A persistent changeable PIN would need an appropriate external non-volatile memory device and a defined write-protection strategy.
- A software lockout counter that resets on power loss is not tamper-resistant.
- This prototype is not suitable for protecting a real home or commercial door. Real access-control systems require stronger credential protection, fail-safe mechanical design, power-failure handling and security review.

## 8. Testing plan

Record actual observations only after testing. Use this checklist:

- [ ] Each keypad key is detected correctly.
- [ ] Key bounce does not create duplicate characters.
- [ ] LCD prompts and masked PIN display work.
- [ ] Correct PIN produces the unlock command.
- [ ] Incorrect PIN is rejected.
- [ ] Repeated wrong PIN entries trigger the configured lockout.
- [ ] Servo reaches both positions reliably under the mechanical load.
- [ ] Servo operation does not reset or disturb the MCU.
- [ ] Power cycling behaviour is documented.
- [ ] Long-duration repeated-entry test is completed.

### Results

**Not tested yet.** Add measured observations, photographs and simulation evidence here after completing the build. Do not report expected behaviour as measured results.

## 9. Repository structure

```text
digital-password-door-lock/
├── README.md
├── Source_Code/
│   └── (add tested C source and header files)
├── Circuit/
│   └── (add schematic and pin-connection image)
├── Simulation/
│   └── (add Proteus project and screenshots, if used)
├── Hardware_Images/
│   └── (add real prototype photographs)
└── Documentation/
    └── (add design notes and test report)
```

## 10. Tools

Add only the tools actually used during implementation, for example:

- Keil µVision — 8051 C development
- Proteus — circuit simulation
- Programmer / development board — device programming
- Git and GitHub — version control and documentation

## 11. Future improvements

- Add a dedicated change-PIN flow with external non-volatile memory.
- Add a door-position sensor to verify physical lock state.
- Add a tamper switch and event logging.
- Add a backup power strategy and safe recovery after power failure.
- Replace the demo servo latch with a properly engineered actuator and driver for a supervised prototype.

## 12. Learning outcomes

This project is intended to strengthen understanding of:

- 8051 GPIO and port behaviour
- Matrix keypad scanning
- LCD interfacing
- Timer-based timing and actuator control
- Debouncing and finite-state-machine design
- Input validation and basic access-control logic
- Hardware power integrity and systematic testing

---

**Author:** Vishnu Rokkam  
**Portfolio:** [Embedded Systems Portfolio](https://github.com/rokkamvishnu13/Embedded-system-portfolio)
