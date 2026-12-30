# Design Notes — Digital Password Door Lock

The 4×4 keypad uses P1.0–P1.3 as active-low row outputs and P1.4–P1.7 as column inputs. LCD uses P2 in 4-bit mode. P3.0 drives an external lock-driver input and P3.1 drives a buzzer-driver input.

User flow: locked → collect four digits → '*' clears → '#' submits → compare → grant/deny → locked. Digits are masked. Three failed attempts cause a 10-second demonstration delay.

Never drive a relay coil or solenoid directly from an MCU pin. Use a properly rated transistor/MOSFET, external supply and flyback diode. AT89C51 does not provide general-purpose user EEPROM. The public demo PIN is extractable from firmware; this is not production security and must not protect real property.
