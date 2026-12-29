# Embedded Systems Projects — Vishnu Rokkam

This repository is dedicated to the Embedded Systems projects I showcase in my portfolio. It contains project source code, circuit diagrams, simulation files, documentation and development notes.

## Projects

### 1. Digital Temperature Monitoring System using AT89C51
**Status:** In development

A temperature monitoring project using an AT89C51 (8051-family) microcontroller.

**Main components:** LM35 temperature sensor, ADC0804 analog-to-digital converter, AT89C51, 16×2 LCD, LED and buzzer alert.

**Tools and language:** Embedded C, Keil µVision and Proteus.

**Working concept:** The LM35 produces an analog voltage corresponding to temperature. Since the AT89C51 does not have a built-in ADC, the external ADC0804 converts the sensor output into digital data. The microcontroller processes the reading and is intended to display the temperature on the LCD. An LED and buzzer provide an alert when the configured threshold is exceeded.

Project documentation: [Digital Temperature Monitoring System](projects/digital-temperature-monitoring/README.md).

> Development note: This project is not yet validated. Simulation screenshots, tested firmware and hardware results will be added after completion.

## Repository structure

- projects/digital-temperature-monitoring/ — project documentation and, as development progresses, source code, circuit files and results.

More projects will be added as they are developed.

## Profiles
- GitHub: https://github.com/rokkamvishnu13
- LinkedIn: https://www.linkedin.com/in/rokkam-vishnu-96a496364/
