# Pomodoro Timer case - FreeCAD Python script
# How to use:
#   1. Install FreeCAD (free): https://www.freecad.org/
#   2. Open FreeCAD -> Macro -> Macros... -> create a macro, paste this file, Run
#      (or: FreeCAD's Python console -> exec(open("pomodoro_case_freecad.py").read()))
#   3. It builds the case and exports pomodoro_case.step next to this script's output
#      (check the Report view / your Documents folder) and saves pomodoro_case.FCStd.
#
# Design (mm):
#   Outer box 70 (W) x 50 (D) x 24 (H), wall 2.5, open top (lid not included yet)
#   OLED window on the front face: 23 x 12 (visible area of 0.96" SSD1306)
#   3 button holes (diameter 6.4) on the top rim face... placed on front-top edge area
#   USB-C slot on the back face: 9.5 x 3.6
# Adjust the numbers at the top and re-run to change the size.

import FreeCAD as App
import Part
import os

# ---------- parameters (mm) ----------
W, D, H = 70.0, 50.0, 24.0      # outer width, depth, height
T = 2.5                          # wall thickness
OLED_WIN_W, OLED_WIN_H = 23.0, 12.0
BTN_D = 6.4                      # button hole diameter
USBC_W, USBC_H = 9.5, 3.6

doc = App.newDocument("PomodoroCase")

# outer box minus inner box = hollow case (open at top: inner box pokes out)
outer = Part.makeBox(W, D, H, App.Vector(0, 0, 0))
inner = Part.makeBox(W - 2 * T, D - 2 * T, H, App.Vector(T, T, T))
case = outer.cut(inner)

# OLED window on the front face (y = 0), upper area
win = Part.makeBox(OLED_WIN_W, T + 2, OLED_WIN_H,
                   App.Vector(W / 2 - OLED_WIN_W / 2, -1, H - 5 - OLED_WIN_H))
case = case.cut(win)

# 3 button holes on the top face (z = H), along the back half
for i, x in enumerate([W * 0.28, W * 0.5, W * 0.72]):
    hole = Part.makeCylinder(BTN_D / 2, T + 4, App.Vector(x, D * 0.68, H - T - 2))
    case = case.cut(hole)

# USB-C slot on the back face (y = D), low center
slot = Part.makeBox(USBC_W, T + 2, USBC_H,
                    App.Vector(W / 2 - USBC_W / 2, D - T - 1, 3.0))
case = case.cut(slot)

obj = doc.addObject("Part::Feature", "Case")
obj.Shape = case
doc.recompute()

out_dir = os.path.expanduser("~/Documents")
step_path = os.path.join(out_dir, "pomodoro_case.step")
fcstd_path = os.path.join(out_dir, "pomodoro_case.FCStd")
case.exportStep(step_path)
doc.saveAs(fcstd_path)
print("Exported:", step_path)
print("Saved:", fcstd_path)
