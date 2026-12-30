# Test Plan — Ultrasonic Parking Assistant

**Status: Planned; no accuracy claims.**

| Test | Procedure | Pass condition |
|---|---|---|
| Trigger | Probe TRIG | Pulse ≥10 µs |
| Echo | Probe at known distances | Pulse width changes |
| Calibration | Compare to ruler | Error recorded |
| Alert bands | Move target across thresholds | Faster beep nearer target |
| No echo | Point away/disconnect | No hang; buzzer off |
| Near field | Move inside minimum range | Limitation documented |

Record target material/angle, temperature, ruler distance and repeated samples.
