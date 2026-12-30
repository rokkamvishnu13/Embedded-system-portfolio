# DC Motor Speed Control

**Controller:** STM32F103C8T6 Blue Pill  
**Drive:** H-bridge module such as TB6612FNG (preferred) or a correctly rated alternative  
**Feedback:** quadrature/Hall encoder motor  
**Control:** timer PWM with periodic speed measurement

## Objective
Set a target motor speed and regulate motor drive using PWM. Encoder feedback allows measured RPM to be compared with the setpoint. A proportional controller is a suitable first implementation; add integral action only after stable measurement and tuning.

## Block diagram
```text
Target RPM -> controller -> PWM -> H-bridge -> DC motor
                 ^                         |
                 +------ encoder feedback -+
```

## Suggested pin assignment
| Function | Blue Pill pin |
|---|---|
| PWM output (TIM2_CH1) | PA0 |
| Encoder input A | PA6 / timer input (configure appropriate timer) |
| Encoder input B | PA7 / timer input |
| Driver direction A/B | PB0 / PB1 |
| Driver standby | PB10 |

Pin mapping depends on timer remap and selected encoder. Verify alternate-function mapping in the STM32F103 reference manual and CubeMX. Do not connect a motor directly to MCU pins. Use a separate motor supply, common logic ground and a driver rated for motor stall current. Add decoupling and suppression.

## Control concept
Generate PWM using a hardware timer. Count encoder pulses during a fixed sampling window and calculate RPM using the encoder pulses per revolution (PPR) and any gearbox ratio. Compare measured RPM with target RPM and adjust duty cycle with a bounded controller. Define safe duty limits and stop the motor on invalid feedback or emergency stop.

## Build and test
Create a CubeIDE project for STM32F103C8Tx. Configure PWM timer, encoder/timer input and GPIO. Begin with motor disconnected and verify PWM with an oscilloscope/logic analyzer. Then test at low duty with a current-limited supply. Determine encoder PPR experimentally or from the motor datasheet before reporting RPM.

## Test checklist
- [ ] PWM frequency and duty cycle verified
- [ ] Direction control verified with motor unloaded
- [ ] Encoder count changes with shaft rotation
- [ ] RPM calculation checked against tachometer
- [ ] Duty output remains within safe limits
- [ ] Motor stops on emergency input or invalid feedback
- [ ] Controller response tested at several setpoints

**Validation status:** control architecture and CubeIDE integration outline provided; timer mapping, encoder calibration and controller tuning require board-level validation.
