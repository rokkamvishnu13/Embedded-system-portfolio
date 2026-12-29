# 🌡️ Digital Temperature Monitoring System using AT89C51

<p align="center">
  <b>LM35 → ADC0804 → AT89C51 → LCD + Alert</b><br>
  A practical 8051 microcontroller learning project.
</p>

<p align="center">
  <img alt="Project status" src="https://img.shields.io/badge/Project-In%20Development-f59e0b?style=for-the-badge">
  <img alt="Controller" src="https://img.shields.io/badge/Controller-AT89C51-2563eb?style=for-the-badge">
  <img alt="Language" src="https://img.shields.io/badge/Language-Embedded%20C-0f766e?style=for-the-badge">
</p>

## 🎯 Project objective

Build a system that measures ambient temperature using an **LM35 temperature sensor**, converts its analog output using an **ADC0804**, and processes the digital reading with an **AT89C51 (8051-family) microcontroller**.

The intended output is:
- Temperature shown on a 16×2 LCD.
- LED and buzzer alert when the configured high-temperature threshold is crossed.

This project is intended to practise 8051 programming, external ADC interfacing, sensor signal acquisition, LCD interfacing and hardware–software integration.

## 🧩 System architecture

```text
       Ambient temperature
                │
                ▼
       ┌────────────────┐
       │      LM35      │
       │ Temperature    │
       │    sensor      │
       └───────┬────────┘
               │ Analog voltage
               ▼
       ┌────────────────┐
       │    ADC0804     │
       │   8-bit ADC    │
       └───────┬────────┘
               │ Digital data
               ▼
       ┌────────────────┐
       │    AT89C51     │
       │ Microcontroller│
       └───────┬────────┘
               │
        ┌──────┴───────────┐
        ▼                  ▼
  ┌────────────┐    ┌──────────────┐
  │  16×2 LCD  │    │ LED + Buzzer │
  │ Temperature│    │ High-temp    │
  │   display  │    │   alert      │
  └────────────┘    └──────────────┘
```

## 🔩 Components and tools

| Component / tool | Role |
|---|---|
| AT89C51 | Main 8051-family microcontroller |
| LM35 | Analog temperature sensor |
| ADC0804 | External 8-bit analog-to-digital converter |
| 16×2 LCD | Temperature display |
| LED | Visual alert |
| Buzzer | Audible alert |
| NPN transistor + base resistor | Buzzer driver, if required by its current |
| Crystal + suitable capacitors | Microcontroller clock |
| Reset components | Power-on / manual reset |
| Regulated 5 V supply | Circuit power |
| Keil µVision | Embedded C development and HEX generation |
| Proteus | Circuit simulation |

**Exact component values and MCU pin assignments are intentionally not fixed yet.** They will be recorded after we settle and verify the circuit.

## ⚙️ How the system is intended to work

1. LM35 senses the surrounding temperature and produces an analog voltage.
2. ADC0804 converts that voltage into an 8-bit digital value.
3. AT89C51 reads the ADC output and calculates the temperature using the selected ADC reference configuration and sensor scale.
4. The LCD displays the calculated temperature.
5. The firmware compares the temperature with a configurable threshold and controls the LED/buzzer alert.

## 📐 Important design notes

- **AT89C51 has no integrated ADC.** The external ADC0804 is used to read the analog LM35 output.
- **LM35 nominal scale:** 10 mV/°C.
- For an ADC0804 input span of 0–5 V, the nominal step is approximately 5 V / 256 = 19.53 mV/count. With an LM35 this is about 1.95°C/count.
- ADC reference configuration determines the actual input span and conversion scale. The final formula must match the circuit.
- Do not drive a buzzer directly from an MCU pin if its current exceeds the pin's safe capability; use a suitable transistor driver.
- Check supply decoupling, reset, oscillator wiring and LCD contrast during circuit validation.

## 📁 Project folders

| Folder | What we will keep here |
|---|---|
| [Source_Code](Source_Code/README.md) | Keil C51 Embedded C source and header files |
| [Circuit](Circuit/README.md) | Pin map, wiring notes and circuit diagram |
| [Simulation](Simulation/README.md) | Proteus project and genuine simulation screenshots |
| [Hardware_Images](Hardware_Images/README.md) | Photos of the actual assembled prototype |
| [Documentation](Documentation/design_notes.md) | Design decisions, learning notes and test records |

## 🧪 Development roadmap

- [ ] Confirm the complete component list and supply requirements.
- [ ] Decide and document AT89C51 pin mapping.
- [ ] Understand and wire the LM35–ADC0804 interface.
- [ ] Connect ADC0804 data and control lines to the AT89C51.
- [ ] Write and test the ADC read routine.
- [ ] Work out and verify the ADC-to-temperature conversion.
- [ ] Interface the 16×2 LCD.
- [ ] Add the temperature threshold and alert driver.
- [ ] Build and simulate the complete circuit in Proteus.
- [ ] Test with known inputs and record results.
- [ ] Assemble hardware, if available, and document actual observations.

## 📊 Validation checklist

| Test | Evidence to add after testing |
|---|---|
| Power-on and reset | Startup and reset behaviour |
| ADC reading | ADC output for known input voltages |
| Temperature display | LCD reading compared with a reference thermometer |
| Threshold alert | LED/buzzer response below and above threshold |
| Stability | Observation from an extended monitoring run |

**Current validation status:** Not yet validated. No accuracy, performance or hardware-success claims are being made.

## 📚 Learning outcomes we are targeting

- 8051 architecture and GPIO
- External ADC interfacing and conversion timing
- Analog sensor signal acquisition
- LCD interfacing
- Embedded C program structure
- Hardware debugging and Proteus simulation
- Testing and technical documentation

---

**Author:** Vishnu Rokkam  
**Program:** B.Tech — Electronics and Communication Engineering  
**Profiles:** [GitHub](https://github.com/rokkamvishnu13) · [LinkedIn](https://www.linkedin.com/in/rokkam-vishnu-96a496364/)
