# Design Notes — Temperature Monitor

AT89C51 has no built-in ADC, so LM35 analog output is digitized by ADC0804. The LCD is HD44780-compatible in 4-bit mode.

LM35 nominal sensitivity is 10 mV/°C. With ADC0804 Vref/2=1.28 V, nominal full scale is 2.56 V and one 8-bit count is approximately 10 mV. Thus count ≈ °C only under this reference configuration. General conversion: Vin=count×Vfull_scale/255; temperature_C≈Vin/0.010. Calibrate actual reference and sensor.

Pin map: ADC D0-D7=P1.0-P1.7; /WR=P3.6; /RD=P3.7; /INTR=P3.2. LCD D4-D7=P2.4-P2.7; RS=P2.0; E=P2.1; RW=GND. Verify ADC0804 clock/control timing and LM35 supply from datasheets. Delay loops depend on oscillator/compiler. Reference tolerance, sensor tolerance, noise and wiring affect accuracy.
