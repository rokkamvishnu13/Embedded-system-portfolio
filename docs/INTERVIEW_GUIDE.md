# Interview Guide — Six Embedded Projects

Explain each project in this order: problem → MCU/peripherals → design choice → firmware behavior → test evidence → limitation → next improvement.

## 1. Temperature Monitor — 8051
Concepts: external ADC, sensor scaling, GPIO, LCD 4-bit interface, polling and timeout. AT89C51 has no integrated ADC. LM35 nominal output is 10 mV/°C. Resolution depends on ADC full-scale and bit count; error comes from reference tolerance, sensor tolerance, noise and calibration.

## 2. Password Door Lock — 8051
Concepts: matrix keypad scanning, debounce, LCD, state logic and output-driver safety. Matrix scanning reduces GPIO count. Solenoids need external drivers and flyback protection. A firmware PIN is extractable; public demo code is not production authentication.

## 3. Smart Irrigation — AVR
Concepts: ADC, calibration, hysteresis and load switching. Hysteresis avoids rapid toggling near one threshold. Sensor ADC values vary with soil, probe and supply; pump startup current needs an external supply and driver.

## 4. Parking Assistant — AVR
Concepts: timer-based pulse measurement, timeout and unit conversion. Timer measurement is more repeatable than long software delays. No echo must not hang firmware; it can mean out-of-range, poor reflection or fault.

## 5. Environmental Logger — STM32
Concepts: Cortex-M3, I2C, SPI, RTC, FatFs and error handling. BME280 compensation converts raw readings to physical units. Logger should detect absent SD card and report storage failure without an infinite blocking loop.

## 6. Motor Speed Control — STM32
Concepts: PWM, quadrature encoder, RPM calculation, feedback and PI control. Duty alone does not guarantee speed under load. Know the encoder's effective CPR and why output/integral clamping prevents invalid duty and integral windup.

Be candid about which parts you personally built, compiled, simulated and measured. A real bug found and fixed is more credible than exaggerated claims.
