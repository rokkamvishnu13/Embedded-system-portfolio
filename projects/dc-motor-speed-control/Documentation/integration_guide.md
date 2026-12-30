# STM32 DC Motor Control — Integration Guide

Suggested STM32F103C8T6 mapping: TIM2_CH1 PWM=PA0; TIM3 encoder CH1/CH2=PA6/PA7 (default mapping, no remap); direction=PB0/PB1; driver standby=PB10; emergency stop=PB12 active-low pull-up. Confirm CubeMX alternate functions before wiring.

Use TB6612FNG or driver rated above motor stall current. Separate motor supply and MCU supply; share ground appropriately. Never drive motor from GPIO/3.3 V rail.

Assuming 72 MHz timer clock, TIM2 prescaler 71 and period 999 gives 1 kHz PWM. TIM3 encoder mode uses TI1/TI2. Sample every 100 ms. RPM=delta_counts×60/(effective_CPR×sample_seconds). CPR means decoded counts/revolution; verify datasheet definition. Handle 16-bit wrap.

Start open-loop at low duty, tune P then I, clamp output/integral, reset integral when disabled, and stop on emergency/invalid feedback. Validate PWM with scope, RPM with tachometer and current under load.
