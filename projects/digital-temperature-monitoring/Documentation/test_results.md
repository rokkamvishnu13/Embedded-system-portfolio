# Validation Record

**Status: Not yet hardware-validated.** This is an evidence template, not a report of completed tests.

| Test | Procedure | Expected result | Actual |
|---|---|---|---|
| LCD startup | Power-cycle | Stable readable text | Not run |
| ADC handshake | Probe /WR, /RD, /INTR | Conversion follows datasheet timing | Not run |
| ADC sweep | Apply known DC input | Count increases monotonically | Not run |
| Temperature | Compare LM35 with reference thermometer | Error recorded at stable points | Not run |
| Fault handling | Disconnect sensor / ADC signal | Firmware remains responsive | Not run |

| Test point | ADC count | Calculated °C | Reference °C | Error °C |
|---|---:|---:|---:|---:|
| 1 | — | — | — | — |
| 2 | — | — | — | — |
| 3 | — | — | — | — |

Add genuine dated photos, simulation captures and raw measurements only after testing.
