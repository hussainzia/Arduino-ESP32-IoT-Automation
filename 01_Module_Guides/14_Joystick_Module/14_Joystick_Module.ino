/*
  ============================================================
  PROJECT : Analog Joystick Module (KY-023)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Two potentiometers (X and Y) plus a push button.
    Prints position and direction - the base for joystick-
    controlled cars and robotic arms.

  PARTS
    - Arduino UNO
    - KY-023 joystick module

  WIRING
    Joystick GND -> GND
    Joystick +5V -> 5V
    Joystick VRx -> A0
    Joystick VRy -> A1
    Joystick SW  -> D2

  HOW IT WORKS
    1. Center position reads about 512 on both axes.
    2. A dead zone around the center ignores small shakes.
    3. SW is LOW when the stick is pressed (internal pull-up).

  TIPS
    - If directions are swapped, exchange the X/Y pins or the UP/DOWN labels.
  ============================================================
*/

#define JOY_X  A0
#define JOY_Y  A1
#define JOY_SW 2
#define DEAD_ZONE 100

void setup() {
  Serial.begin(9600);
  pinMode(JOY_SW, INPUT_PULLUP);
}

void loop() {
  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);
  bool pressed = (digitalRead(JOY_SW) == LOW);

  String dir = "CENTER";
  if (y < 512 - DEAD_ZONE)      dir = "UP";
  else if (y > 512 + DEAD_ZONE) dir = "DOWN";
  else if (x < 512 - DEAD_ZONE) dir = "LEFT";
  else if (x > 512 + DEAD_ZONE) dir = "RIGHT";

  Serial.print("X: "); Serial.print(x);
  Serial.print("  Y: "); Serial.print(y);
  Serial.print("  Dir: "); Serial.print(dir);
  Serial.println(pressed ? "  [BUTTON]" : "");
  delay(150);
}
