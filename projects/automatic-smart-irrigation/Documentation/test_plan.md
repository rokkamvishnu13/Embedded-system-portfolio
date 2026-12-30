# Test Plan — Smart Irrigation

**Status: Planned; no measurements claimed.**

| Test | Procedure | Pass condition |
|---|---|---|
| Calibration | Log ADC in dry/wet soil | Distinguishable ranges |
| Polarity | Confirm sensor direction | Correct threshold comparisons |
| Hysteresis | Cross both thresholds | No rapid switching in dead band |
| Reset | Reset MCU | Pump output off |
| Driver | LED/test load first | Safe switching |
| Pump | Current-limited rated supply | Reliable switching |
| Fault | Disconnect sensor | Defined safe response |

Record sensor model, soil type, ADC values, pump voltage/current and date.
