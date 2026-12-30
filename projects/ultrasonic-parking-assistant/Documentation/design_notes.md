# Design Notes — Ultrasonic Parking Assistant

HC-SR04 receives a trigger pulse of at least 10 µs and returns an ECHO pulse proportional to acoustic round-trip time. Approximate distance_cm = echo_time_us / 58. Timer1 at 16 MHz / 8 gives 0.5 µs/tick, so distance_cm ≈ timer_ticks / 116.

The firmware times out while waiting for either ECHO edge. Alert intervals shorten below 50 cm, with faster beeps at shorter distances. No echo is treated as out-of-range/fault and the buzzer remains off.

Accuracy depends on temperature, target angle/material, acoustic reflections and the sensor's dead zone. This is a learning prototype, not an automotive safety system.
