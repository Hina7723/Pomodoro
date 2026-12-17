// Pomodoro Timer - Seeed Studio XIAO RP2040
// OLED (I2C SSD1306) + buttons x3 + buzzer + LED
// Starter firmware: countdown, start/pause, reset, focus<->break, silent mode
//
// Wiring:
//   OLED SDA -> D4, SCL -> D5, VCC -> 3V3, GND -> GND
//   Button START -> D0 - GND, RESET -> D1 - GND, MODE -> D2 - GND
//   Buzzer + -> D3, - -> GND
//   LED -> D6 - 330ohm - LED(+), LED(-) -> GND
//
// Libraries needed (Arduino IDE Library Manager):
//   Adafruit SSD1306, Adafruit GFX Library
// Board: "Seeed XIAO RP2040" (Raspberry Pi Pico/RP2040 board package)

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int PIN_BTN_START = D0;  // start / pause
const int PIN_BTN_RESET = D1;  // reset to idle
const int PIN_BTN_MODE  = D2;  // silent mode on/off
const int PIN_BUZZER    = D3;
const int PIN_LED       = D6;

const unsigned long FOCUS_SEC = 25UL * 60UL;
const unsigned long BREAK_SEC = 5UL * 60UL;

enum State { IDLE, FOCUS, BREAK, PAUSED };
State state = IDLE;
State pausedFrom = FOCUS;
unsigned long remainSec = FOCUS_SEC;
unsigned long lastTickMs = 0;
int cycles = 0;
bool silent = false;

// ---- button helper: returns true once when pressed (edge + simple debounce)
bool pressed(int pin) {
  static int prev[3] = {HIGH, HIGH, HIGH};
  static unsigned long lastMs[3] = {0, 0, 0};
  int idx = (pin == PIN_BTN_START) ? 0 : (pin == PIN_BTN_RESET) ? 1 : 2;
  int now = digitalRead(pin);
  bool hit = false;
  if (prev[idx] == HIGH && now == LOW && millis() - lastMs[idx] > 200) {
    hit = true;
    lastMs[idx] = millis();
  }
  prev[idx] = now;
  return hit;
}

void beepOrBlink() {
  if (silent) {
    for (int i = 0; i < 6; i++) {
      digitalWrite(PIN_LED, HIGH); delay(150);
      digitalWrite(PIN_LED, LOW);  delay(150);
    }
  } else {
    for (int i = 0; i < 3; i++) {
      digitalWrite(PIN_BUZZER, HIGH); delay(150);
      digitalWrite(PIN_BUZZER, LOW);  delay(150);
    }
  }
}

void drawScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // state label
  display.setTextSize(1);
  display.setCursor(0, 0);
  if (state == FOCUS) display.print("FOCUS");
  else if (state == BREAK) display.print("BREAK");
  else if (state == PAUSED) display.print("PAUSED");
  else display.print("READY");
  display.setCursor(80, 0);
  display.print("CYCLE ");
  display.print(cycles);
  if (silent) { display.setCursor(104, 0); display.print("S"); }

  // remaining time mm:ss
  char buf[6];
  snprintf(buf, sizeof(buf), "%02lu:%02lu", remainSec / 60, remainSec % 60);
  display.setTextSize(3);
  display.setCursor(28, 20);
  display.print(buf);

  // progress bar
  unsigned long total = (state == BREAK || (state == PAUSED && pausedFrom == BREAK)) ? BREAK_SEC : FOCUS_SEC;
  int w = 120 - (int)(120UL * remainSec / total);
  if (state == IDLE) w = 0;
  display.drawRect(4, 52, 120, 8, SSD1306_WHITE);
  if (w > 0) display.fillRect(4, 52, w, 8, SSD1306_WHITE);

  display.display();
}

void setup() {
  pinMode(PIN_BTN_START, INPUT_PULLUP);
  pinMode(PIN_BTN_RESET, INPUT_PULLUP);
  pinMode(PIN_BTN_MODE, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_LED, LOW);

  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    // OLED not found: blink LED forever
    while (true) { digitalWrite(PIN_LED, HIGH); delay(300); digitalWrite(PIN_LED, LOW); delay(300); }
  }
  drawScreen();
}

void loop() {
  // --- buttons
  if (pressed(PIN_BTN_START)) {
    if (state == IDLE) { state = FOCUS; remainSec = FOCUS_SEC; lastTickMs = millis(); }
    else if (state == FOCUS || state == BREAK) { pausedFrom = state; state = PAUSED; }
    else if (state == PAUSED) { state = pausedFrom; lastTickMs = millis(); }
    drawScreen();
  }
  if (pressed(PIN_BTN_RESET)) {
    state = IDLE; remainSec = FOCUS_SEC; cycles = 0;
    drawScreen();
  }
  if (pressed(PIN_BTN_MODE)) {
    silent = !silent;
    drawScreen();
  }

  // --- countdown (1 second tick)
  if ((state == FOCUS || state == BREAK) && millis() - lastTickMs >= 1000) {
    lastTickMs += 1000;
    if (remainSec > 0) remainSec--;
    if (remainSec == 0) {
      beepOrBlink();
      if (state == FOCUS) { cycles++; state = BREAK; remainSec = BREAK_SEC; }
      else { state = FOCUS; remainSec = FOCUS_SEC; }
      lastTickMs = millis();
    }
    drawScreen();
  }
}
