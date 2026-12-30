# Test Plan — Digital Password Door Lock

**Status: Planned; no hardware results claimed.**

| Test | Procedure | Pass condition |
|---|---|---|
| Key mapping | Press every keypad key | Correct symbol detected |
| Debounce | Repeated taps/holds | One logical event per tap |
| Clear | Partial entry then '*' | Buffer clears |
| Correct PIN | Enter demo PIN then '#' | Driver pulses for bounded time |
| Wrong PIN | Enter wrong digits | Lock stays inactive; buzzer feedback |
| Attempt limit | Three wrong attempts | Delay occurs; lock stays inactive |
| Reset | Reset during idle and pulse | Output returns inactive after reset |
| Driver | Test LED before actuator | GPIO drives stage within ratings |

Record actuator voltage/current, driver part number and measured pulse duration after bench testing.
