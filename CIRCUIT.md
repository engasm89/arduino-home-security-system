# ESP32 Home Security — Circuit Schematic

- Course: Arduino Home Security System
- Author: Ashraf S A AlMadhoun
- Link: https://www.udemy.com/course/arduino-home-security-system/?couponCode=JULYMAXDICOUNT

## Connections

- PIR `OUT -> GPIO27`, `VCC -> 5V/3V3`, `GND -> GND`.
- Buzzer `+ -> GPIO14` (with driver/transistor if needed), `- -> GND`.
- Status LED `-> GPIO2` with 220Ω resistor to GND.

## Diagram (ASCII)

```
 PIR ---- GPIO27     ESP32 DevKit     GPIO14 ---- Buzzer (+)
 VCC --- 3V3/5V                      GND   ---- Buzzer (-)
 GND --- GND
 GPIO2 ->[220Ω]-> LED -> GND
```

## Notes

- Use a transistor driver for the buzzer if current exceeds GPIO limits.
- Mount PIR away from direct sunlight or vents to reduce false triggers.

