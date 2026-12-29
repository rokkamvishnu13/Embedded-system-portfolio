# Source Code

This folder is reserved for the Keil C51 Embedded C firmware.

Planned files:
- `main.c` — application entry point and monitoring loop
- `adc0804.c / adc0804.h` — ADC conversion and data-read functions
- `lcd.c / lcd.h` — 16×2 LCD routines
- `temperature.c / temperature.h` — ADC-to-temperature calculation and threshold logic

We will add and explain the code as each hardware connection is confirmed. No unverified pin mapping or pretend-working firmware is included yet.

**Build target:** AT89C51 using Keil C51. **Current status:** firmware not yet implemented.
