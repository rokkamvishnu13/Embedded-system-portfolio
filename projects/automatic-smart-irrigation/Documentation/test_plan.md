# Test Plan — Automatic Smart Irrigation

**Status: Planned; no pump or soil measurements claimed.**

| Test | Procedure | Pass condition |
|---|---|---|
| Calibration | Log ADC values in dry and wet soil | Stable distinguishable ranges |
| Polarity | Confirm sensor output direction | Threshold comparisons correct |
| Hysteresis | Move reading across both thresholds | No rapid switching in dead band |
| Reset | Reset MCU | Pump output defaults off |
| Driver | Use LED/test load before pump | Driver switches safely |
| Pump | Use current-limited rated supply | Reliable switching; no MCU reset |
| Fault | Disconnect sensor | Defined safe response |

Record sensor model, soil type, ADC readings, pump voltage/current and test date.
