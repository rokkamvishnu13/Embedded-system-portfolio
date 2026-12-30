# Test Plan — Ultrasonic Parking Assistant

**Status: Planned; no measured accuracy claimed.**

| Test | Procedure | Pass condition |
|---|---|---|
| Trigger | Probe TRIG | Pulse ≥10 µs |
| Echo | Probe ECHO at known distances | Pulse width changes with distance |
| Calibration | Compare to ruler at multiple distances | Error recorded |
| Alert bands | Move target across thresholds | Beep interval rises as target approaches |
| No echo | Point away / disconnect sensor | No hang; buzzer off |
| Near field | Move target within minimum range | Limitation documented |

Record target material/angle, ambient temperature, ruler distance and repeated samples.
