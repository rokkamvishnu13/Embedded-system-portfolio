# Design Notes — Smart Irrigation

ATmega328P ADC0 (PC0/A0) reads capacitive soil sensor. PB0/D8 drives an external pump driver; PB5/D13 is status LED. Pump needs a separate supply rated for startup/stall current.

Hysteresis: dry threshold requests watering; wet threshold stops it; readings between thresholds preserve previous state. Sensor polarity varies; measure ADC values in dry and wet soil before setting thresholds.

Before unattended use add maximum pump-on timer, low-water cutoff, manual override, sensor-disconnect detection and watchdog recovery. Current code is a bench prototype baseline.
