# Pomodoro Timer
The Pomodoro timer is time which can measure the 25 minutes and 5 minutes, then it is useful to use time efficiently. For example, I can study during it is measuring the 25 minutes. And after that measure the 5 minutes to take break. By cycling this steps, I can study or do somethings efficiently.

## What it does
The Pomodoro timer can measure the 25 minutes and 5 minutes. It can repeat those measuring process 25 minutes I can focus on something tasl todo and 5 minutes I can take break. If I want to know the time to break or task silently, It can switch the mode  silent mode and active mode. Silent mode can teach the time by only light.

## Why I will make it
I want to make rhythm of study and task. During study I don't want to disturb the study by smart phone.
## Parts
| Part | Qty | Notes |
|---|---|---|
| Seeed Studio XIAO RP2040 | 1 | owned |
| OLED display 0.96" I2C SSD1306 | 1 | |
| Tactile button 6x6mm | 3 | start/pause, reset, mode |
| Active buzzer | 1 | |
| LED 5mm + 330 ohm resistor | 1 | silent mode indicator |
| Breadboard + jumper wires | 1 | |
| Resistor 10k ohm assorted | 1 | |
| USB-C data cable | 1 | |
| 3D-printed case | 1 | see cad/ |

Full BOM with prices and links: [bom.csv](bom.csv)

## Wiring
![Wiring diagram](wiring/wiring.svg)

Connection table: [wiring/wiring.md](wiring/wiring.md)

## How it works
（仕組み：状態の説明、ファームの動き。自分の言葉で）
Firmware: [firmware/pomodoro_timer/pomodoro_timer.ino](firmware/pomodoro_timer/pomodoro_timer.ino)

## Case / CAD
FreeCAD Python script: [cad/pomodoro_case_freecad.py](cad/pomodoro_case_freecad.py)
Run it in FreeCAD to generate `pomodoro_case.FCStd` and `pomodoro_case.step`.

## What I learned
（学んだこと・苦労したこと。自分の言葉で）
