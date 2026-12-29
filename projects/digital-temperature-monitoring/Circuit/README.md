# Circuit Design

This folder will contain the verified circuit diagram and connection details.

## Blocks to connect
1. AT89C51 minimum system: regulated supply, oscillator and reset.
2. LM35 sensor output to ADC0804 analog input.
3. ADC0804 8-bit data bus and conversion control signals to AT89C51.
4. 16×2 LCD data/control interface.
5. LED indicator and suitable buzzer driver stage.

## Pin connection table

| Module | Signal | AT89C51 pin | Notes |
|---|---|---|---|
| ADC0804 | D0–D7 | To be decided | 8-bit data bus |
| ADC0804 | Control signals | To be decided | Confirm timing and active levels from datasheet |
| LCD | Data/control | To be decided | Select 4-bit or 8-bit mode |
| Alert | LED / driver input | To be decided | Include current limiting / driver as needed |

**Important:** These assignments are deliberately left open. We will choose pins together and update this table to match the actual Proteus circuit. Do not wire from assumptions.
