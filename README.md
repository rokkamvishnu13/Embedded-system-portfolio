# Embedded Systems Portfolio | Vishnu Rokkam

<p align="center"><b>Learning by designing, programming, testing and documenting microcontroller systems.</b></p>

This repository contains six embedded-systems projects across three MCU families. Each project is organized around its controller, peripheral interfaces, firmware and reproducible test procedure.

## Project index

| MCU | Project | Core concepts |
|---|---|---|
| AT89C51 (8051) | [Digital Temperature Monitoring](projects/digital-temperature-monitoring/README.md) | LM35, ADC0804, LCD, polling |
| AT89C51 (8051) | [Digital Password Door Lock](projects/digital-password-door-lock/README.md) | Matrix keypad, LCD, password logic, relay driver |
| ATmega328P (AVR) | [Automatic Smart Irrigation](projects/automatic-smart-irrigation/README.md) | ADC, soil sensor, pump switching, hysteresis |
| ATmega328P (AVR) | [Ultrasonic Parking Assistant](projects/ultrasonic-parking-assistant/README.md) | HC-SR04, timer measurement, distance, buzzer |
| STM32F103C8T6 (Cortex-M3) | [Environmental Monitoring & Data Logger](projects/environmental-monitoring-data-logger/README.md) | I2C, BME280, SPI microSD, timestamped logging |
| STM32F103C8T6 (Cortex-M3) | [DC Motor Speed Control](projects/dc-motor-speed-control/README.md) | PWM, H-bridge, encoder feedback, timer |

## Repository structure

```text
Embedded-system-portfolio/
├── README.md
└── projects/
    ├── digital-temperature-monitoring/
    ├── digital-password-door-lock/
    ├── automatic-smart-irrigation/
    ├── ultrasonic-parking-assistant/
    ├── environmental-monitoring-data-logger/
    └── dc-motor-speed-control/
```

Each project includes a design brief, component selection, connection plan, firmware entry point and test checklist. See its README before wiring or compiling.

## Toolchains

- **AT89C51:** Keil C51 / µVision; Proteus may be used for simulation.
- **ATmega328P:** AVR-GCC / avr-libc; Arduino Uno R3 is the development board, but firmware is written in C using AVR registers.
- **STM32:** STM32CubeIDE, STM32CubeMX-generated initialization and STM32 HAL for STM32F103C8T6 Blue Pill.

## Important implementation notes

- Pin maps and peripheral configuration are project-specific; do not assume every module uses 5 V logic.
- Use a transistor/MOSFET or suitable driver for pumps, relays and motors. Never power these loads directly from an MCU GPIO.
- Use a flyback diode across DC relay coils and suitable motor-driver protection.
- The STM32F103C8T6 is a 3.3 V MCU. Check module logic levels before connecting peripherals.
- The firmware and test plans are engineering starting points. Only add measured results, hardware photographs or simulation screenshots after performing those tests. This repository does not claim unperformed hardware validation.

## About

B.Tech Electronics and Communication Engineering student building practical foundations in C, microcontrollers, peripheral interfacing and embedded firmware.

- GitHub: [@rokkamvishnu13](https://github.com/rokkamvishnu13)
- LinkedIn: [Vishnu Rokkam](https://www.linkedin.com/in/rokkam-vishnu-96a496364/)
