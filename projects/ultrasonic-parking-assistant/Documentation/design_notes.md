# Design Notes — Ultrasonic Parking Assistant

HC-SR04 needs a trigger pulse of at least 10 µs. ECHO high duration is acoustic round-trip time. Approximate distance_cm=echo_time_us/58. Timer1 at 16 MHz/8 gives 0.5 µs/tick, therefore distance_cm≈timer_ticks/116.

Firmware bounds waits for both ECHO edges. No echo is treated as out-of-range/fault and buzzer stays off. Accuracy depends on temperature, target angle/material, reflections and sensor dead zone. Not an automotive safety device.
