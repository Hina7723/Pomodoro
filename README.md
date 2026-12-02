# Pomodoro Timer

（一文で：何を作るか、自分の言葉で）

## What it does
（何ができるか：25分集中／5分休憩、ボタン操作、サイレントモードなど。自分の言葉で）

## Why I made it
（なぜ作ったか：勉強のリズム、スマホを使いたくない理由など。自分の言葉で）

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
