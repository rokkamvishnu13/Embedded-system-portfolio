# 06 — DC Motor Speed Control

**MCU:** STM32F103C8T6 Blue Pill · **IDE:** STM32CubeIDE / HAL  
**Driver:** TB6612FNG or correctly rated H-bridge · **Feedback:** quadrature/Hall encoder

## Objective
Regulate a DC motor's speed using hardware PWM and encoder feedback. The controller compares target RPM with measured RPM and adjusts motor-driver duty cycle.

## Architecture
Target RPM → PI controller → PWM → H-bridge → DC motor  
                     ↑                     ↓  
                     └──── encoder feedback ┘

## Suggested pin assignment
| Function | Blue Pill pin |
|---|---|
| PWM TIM2_CH1 | PA0 |
| Encoder TIM3_CH1/CH2 | PA6 / PA7 |
| Driver direction A/B | PB0 / PB1 |
| Driver standby | PB10 |
| Emergency stop (active low) | PB12 |

Keep TIM3 on its default pin mapping (no remap) if using PA6/PA7. Verify CubeMX alternate-function mapping before wiring. Use a separate motor supply, common ground and a driver rated above stall current. Never connect a motor directly to an MCU pin.

## Control principle
Measure encoder count over a fixed sample interval. RPM = delta_counts × 60 / (effective counts per revolution × sample_seconds). Determine whether the encoder datasheet gives pulses per channel, cycles or decoded counts. Start with open-loop low duty, tune proportional control, then add bounded integral action. Stop on emergency input or invalid feedback.

## Build and integration
Create a CubeIDE project for STM32F103C8Tx. Configure TIM2 PWM, TIM3 encoder mode, GPIO direction/standby and emergency-stop input. See [integration guide](Documentation/integration_guide.md) for a baseline timer configuration and validation steps. Current main.c is a peripheral integration scaffold; CubeMX-generated initialization and verified encoder CPR are required before a complete build/test.

## Validation
Verify PWM frequency/duty with a scope, encoder count with motor disconnected, RPM against a tachometer and current at several loads. **Hardware validation: not yet recorded.**
