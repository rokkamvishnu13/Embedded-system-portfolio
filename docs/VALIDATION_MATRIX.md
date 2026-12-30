# Portfolio Validation Matrix

Code in a repository is not proof of successful hardware operation.

| # | Project | Current repository evidence | Still required |
|---:|---|---|---|
| 1 | Temperature Monitor | 8051 firmware, pin map, conversion notes, test template | Compile, ADC timing, calibration, photos |
| 2 | Password Door Lock | Keypad/LCD logic, rate-limit demo, driver safety, test plan | Compile, keypad tests, driver and reset tests |
| 3 | Smart Irrigation | AVR ADC/hysteresis firmware, calibration and test plan | Build, sensor calibration, pump driver and timeout protection |
| 4 | Parking Assistant | AVR timer echo measurement, timeout and alert logic | Build, scope timing, ruler comparison |
| 5 | Environmental Logger | STM32 pin plan, sensor/storage integration guide | Add Bosch API, FatFs SD driver, RTC setup, compile and logging tests |
| 6 | Motor Speed Control | STM32 timer/encoder plan, RPM equation and safety notes | Configure timers, determine encoder CPR, compile, tune and measure |

## Before marking a project complete
- [ ] Firmware compiles with named toolchain/version and warnings reviewed.
- [ ] Wiring matches published pin map.
- [ ] Timing is checked with scope/logic analyzer where relevant.
- [ ] Functional and fault tests are run and recorded.
- [ ] Photos/video are genuine and dated.
- [ ] README validation status reflects actual evidence.

Never change “Not run” to “Passed” without performing the test.
