# Wiring — Pomodoro Timer (XIAO RP2040)

| Part | Part pin | XIAO RP2040 pin |
|---|---|---|
| OLED (I2C SSD1306) | VCC | 3V3 |
| OLED | GND | GND |
| OLED | SDA | D4 |
| OLED | SCL | D5 |
| Button START/PAUSE | one leg | D0 |
| Button START/PAUSE | other leg | GND |
| Button RESET | one leg | D1 |
| Button RESET | other leg | GND |
| Button MODE | one leg | D2 |
| Button MODE | other leg | GND |
| Buzzer | + | D3 |
| Buzzer | - | GND |
| LED | + (long leg) via 330 ohm resistor | D6 |
| LED | - (short leg) | GND |

Notes:
- Buttons use the internal pull-up resistors (INPUT_PULLUP in firmware), so no external resistors are needed for them.
- All GND pins must share one common ground.
