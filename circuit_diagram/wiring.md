# Circuit Diagram & Wiring

This project is fully wired automatically when you load `simulation/diagram.json` into Wokwi.
Below is the human-readable reference (same connections).

## Connection Summary

| Arduino UNO pin | Wokwi component pin | Wire color |
|-----------------|---------------------|------------|
| D9, D8, D7, D6 | Keypad R1, R2, R3, R4 | green |
| D5, D4, D3, D2 | Keypad C1, C2, C3, C4 | blue |
| 5V | LCD VCC / Servo V+ | red |
| GND.1 | LCD GND / Servo GND / Buzzer 1 / LED cathodes | black |
| A4 | LCD SDA | green |
| A5 | LCD SCL | green |
| D10 | Servo PWM (signal) | orange |
| D11 | Buzzer 2 (positive) | orange |
| D12 → 220Ω → Green LED A | | green |
| D13 → 220Ω → Red LED A | | green |

> Wokwi part pin names: **Servo** = `PWM` (signal) / `V+` / `GND`.
> **Buzzer** = `2` (positive, red) / `1` (negative, black).
> **LCD (I2C)** = `SDA` / `SCL` / `VCC` / `GND`.
> **LED** = `A` (anode) / `C` (cathode). **Resistor** = `1` / `2`.

## Notes
- Use **220 Ω** resistors in series with each LED.
- Servo and LCD share the 5V rail (fine for simulation; on real hardware use external 5V for the servo).
- LCD is I²C at address **0x27**.
- Keypad keys: `*` = clear, `#` = submit, digits 0-9 = password.
