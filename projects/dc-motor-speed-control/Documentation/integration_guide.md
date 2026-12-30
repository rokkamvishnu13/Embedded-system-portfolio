# STM32 DC Motor Control — Integration Guide

## Suggested pin map
STM32F103C8T6: TIM2_CH1 PWM=PA0; TIM3 encoder CH1/CH2=PA6/PA7 (default mapping, no TIM3 remap); direction=PB0/PB1; driver standby=PB10; emergency stop=PB12 active-low with pull-up. Verify alternate functions in CubeMX before wiring.

Use TB6612FNG or a driver rated above motor stall current. Separate motor supply from MCU supply and share ground appropriately. Never drive a motor from MCU GPIO or the 3.3 V rail.

## CubeMX baseline
Assuming 72 MHz timer clock: TIM2 prescaler 71 and period 999 gives 1 kHz PWM. TIM3 encoder interface uses TI1/TI2 and a suitable input filter. Use a 100 ms periodic control sample; avoid blocking delays in interrupts.

## RPM and controller
RPM = delta_counts × 60 / (CPR × sample_seconds). CPR means effective counts/revolution after chosen quadrature decoding; datasheets may specify pulses per channel, cycles or decoded counts. Handle 16-bit counter wrap. Start open-loop at low duty, then tune P before adding I. Clamp output and integral; reset integral when disabled. Stop on emergency input or invalid feedback.

## Validation
Verify PWM with a scope, encoder count with motor disconnected, RPM against a tachometer, and current at several loads. Record gains and setpoints only after measurement.
