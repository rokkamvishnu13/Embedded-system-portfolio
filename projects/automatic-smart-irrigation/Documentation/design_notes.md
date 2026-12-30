# Design Notes — Automatic Smart Irrigation

ATmega328P ADC0 (PC0/A0) samples a capacitive soil-moisture sensor. PB0/D8 controls an external pump driver and PB5/D13 is a status LED. Pump supply must be separate and sized for startup/stall current.

The firmware uses hysteresis: a dry-side threshold requests watering, a wet-side threshold stops it, and readings between thresholds preserve the prior state. Many capacitive sensors read higher when dry, but polarity is not universal. Record real dry and wet ADC values before setting thresholds.

Before unattended use, add maximum pump-on time, low-water cutoff, manual override, sensor-disconnect detection and watchdog recovery. The current firmware is a bench prototype baseline.
