# Test Plan — Password Door Lock

**Status: Planned; no hardware results claimed.**

| Test | Procedure | Pass condition |
|---|---|---|
| Key mapping | Press every key | Correct symbol |
| Debounce | Repeated taps | One event per tap |
| Clear | Partial PIN then '*' | Buffer clears |
| Correct PIN | Demo PIN then '#' | Bounded lock pulse |
| Wrong PIN | Incorrect four digits | Lock stays inactive |
| Attempt limit | Three wrong PINs | Delay; lock inactive |
| Reset | Reset during idle/pulse | Output returns inactive |
| Driver | LED before actuator | Driver stage safe |

Record actuator supply/current, driver part number and measured pulse duration after testing.
