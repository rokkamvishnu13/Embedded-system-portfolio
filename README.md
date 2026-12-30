# Embedded Systems Portfolio | Vishnu Rokkam

<p align="center"><b>Microcontroller projects focused on embedded C, peripheral interfacing, control logic and engineering documentation.</b></p>

Six projects across three MCU families, ordered by controller and increasing peripheral complexity.

| # | Project | MCU | Core skills |
|---:|---|---|---|
| 1 | [Digital Temperature Monitoring](projects/digital-temperature-monitoring/README.md) | AT89C51 | LM35, ADC0804, LCD |
| 2 | [Digital Password Door Lock](projects/digital-password-door-lock/README.md) | AT89C51 | Keypad, debounce, LCD, driver |
| 3 | [Automatic Smart Irrigation](projects/automatic-smart-irrigation/README.md) | ATmega328P | ADC, calibration, hysteresis |
| 4 | [Ultrasonic Parking Assistant](projects/ultrasonic-parking-assistant/README.md) | ATmega328P | Timer, HC-SR04, timeout |
| 5 | [Environmental Monitoring & Data Logger](projects/environmental-monitoring-data-logger/README.md) | STM32F103C8T6 | I2C, BME280, SPI, FatFs, RTC |
| 6 | [DC Motor Speed Control](projects/dc-motor-speed-control/README.md) | STM32F103C8T6 | PWM, encoder, RPM, PI control |

## Toolchains
- AT89C51: Keil C51 / µVision.
- ATmega328P: AVR-GCC + avr-libc, 16 MHz Uno-compatible clock; register-level C.
- STM32F103C8T6: STM32CubeIDE, CubeMX-generated initialization and HAL. Logger also needs Bosch BME280 SensorAPI and FatFs/SD disk I/O. Motor project needs timer configuration described in its integration guide.

## Repository guides
- [Interview preparation](docs/INTERVIEW_GUIDE.md)
- [Validation matrix](docs/VALIDATION_MATRIX.md)

## Safety and validation
Never drive pumps, relays, solenoids or motors directly from MCU GPIO. Use correctly rated drivers and external supplies. STM32F103 is 3.3 V logic; verify module compatibility. Calibrate analog sensors and encoder CPR rather than assuming universal values.

**Honest status:** these are portfolio implementations and engineering plans, not a claim that all six have been built or hardware-tested. The STM32 projects require the documented generated configuration and vendor/middleware dependencies before they form a complete IDE build. Add only genuine test results, photos and demo videos.

## About
B.Tech Electronics and Communication Engineering student developing embedded C, microcontroller, peripheral interfacing and firmware-debugging skills.

- GitHub: [@rokkamvishnu13](https://github.com/rokkamvishnu13)
- LinkedIn: [Vishnu Rokkam](https://www.linkedin.com/in/rokkam-vishnu-96a496364/)
