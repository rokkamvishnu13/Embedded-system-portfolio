# Design Notes and Learning Log

Use this file to record the reasoning behind the circuit and firmware.

## 1. Sensor and ADC
- Sensor: LM35
- Nominal output scale: 10 mV/°C
- ADC: ADC0804, 8-bit
- ADC input span/reference: **to be selected and verified**
- Final temperature conversion equation: **to be derived after the ADC reference and wiring are fixed**

For a 0–5 V ADC input span, the ideal step is approximately 5/256 = 19.53 mV per count. With the LM35 nominal scale, that is approximately 1.95°C per count. This is a design estimate, not a measured accuracy figure.

## 2. Microcontroller setup
- MCU: AT89C51
- Oscillator: proposed 11.0592 MHz; confirm component and timing choices against the design.
- Supply: regulated 5 V; confirm requirements for every component.
- Reset and decoupling: to be designed and checked.

## 3. Pin mapping
Pending. Record the selected port and pin for every ADC, LCD and alert signal in Circuit/pin_connections.md.

## 4. Firmware modules
- Initialization
- ADC0804 conversion/read
- Temperature calculation
- LCD initialization and display
- Threshold comparison
- Alert output

## 5. Engineering decisions and changes
Add dated notes here as decisions are made and tested.
