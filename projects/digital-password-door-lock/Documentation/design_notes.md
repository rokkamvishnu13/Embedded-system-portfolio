# Design Notes — Password Door Lock

Keypad rows P1.0-P1.3 are active-low outputs; columns P1.4-P1.7 are inputs. LCD uses P2 in 4-bit mode. P3.0 drives an external lock-driver input; P3.1 drives buzzer-driver input.

Flow: collect four digits; '*' clears; '#' submits; digits are masked. Correct PIN pulses lock output for two seconds. Three incorrect attempts cause a ten-second demonstration delay.

Never drive a relay/solenoid directly from GPIO. Use a rated transistor/MOSFET, external supply and flyback diode. AT89C51 has no general-purpose user EEPROM. Public firmware PIN is extractable; this prototype is not production security.
