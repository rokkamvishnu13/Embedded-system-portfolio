# Design Notes — Digital Temperature Monitoring

## Design decisions
AT89C51 has no built-in ADC, so the LM35 analog output is digitized by an external ADC0804. A 16×2 HD44780 LCD is driven in 4-bit mode to reduce GPIO use.

## Conversion
LM35 nominal sensitivity is 10 mV/°C. Configure ADC0804 Vref/2 = 1.28 V for an approximate 0–2.56 V full-scale range. One 8-bit count is then nominally 10 mV, so the simplified estimate is temperature_C ≈ ADC_count. General conversion: Vin = count × Vfull_scale / 255; temperature_C ≈ Vin / 0.010. Use the actual reference and calibration in measured results.

## Pin map
- ADC D0–D7: P1.0–P1.7; /WR=P3.6; /RD=P3.7; /INTR=P3.2.
- LCD D4–D7: P2.4–P2.7; RS=P2.0; E=P2.1; RW=GND.
- LM35 OUT to ADC VIN+; ADC VIN− to GND.
- Verify ADC0804 clock network, control polarity and timing against its datasheet.

## Limitations
Delay loops depend on oscillator frequency and compiler settings. ADC reference error, sensor tolerance, noise and wiring affect accuracy. Add filtering, sensor-fault detection and calibrated offset/gain only after the baseline is measured.
