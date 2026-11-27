/*
  ============================================================
  PROJECT : Dual-Axis Solar Tracker (panel follows the sun)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Four light sensors find where the light is strongest and two
    servos turn the solar panel to face it - left/right AND
    up/down. A tracking panel can produce 30-40 % more energy than
    a fixed one. At night it returns to face east (sunrise).

  PARTS
    - Arduino UNO
    - 4x LDR + 4x 10k resistor
    - 2x servo (MG90S recommended)
    - Small solar panel (5-6 V) + pan-tilt bracket
    - A cross-shaped cardboard divider between the 4 LDRs

  WIRING
    LDR top-left     -> A0
    LDR top-right    -> A1
    LDR bottom-left  -> A2
    LDR bottom-right -> A3
    (each: 5V - LDR - pin - 10k - GND)
    Horizontal servo -> D9
    Vertical servo   -> D10
    Solar panel +    -> A4 through 10k/10k divider (optional: measures panel voltage)

  LIBRARIES
    - Servo (built in)

  HOW IT WORKS
    1. Average top vs bottom -> tilt up/down.
    2. Average left vs right -> turn left/right.
    3. Moves only if the difference is bigger than TOLERANCE (no shaking).
    4. If all sensors are dark for NIGHT_TIME, it parks facing east.

  TIPS
    - The cross divider is essential - it creates the shadows that guide the tracker.
    - If it turns AWAY from the light, swap the + and - for that axis.
  ============================================================
*/

#include <Servo.h>

#define LDR_TL A0
#define LDR_TR A1
#define LDR_BL A2
#define LDR_BR A3
#define PANEL_PIN A4

#define TOLERANCE 40
#define DARK_LEVEL 100
#define NIGHT_TIME 60000UL
#define EAST_ANGLE 30

Servo horizontal, vertical;
int hAngle = 90, vAngle = 45;
unsigned long darkSince = 0;

void setup() {
  Serial.begin(9600);
  horizontal.attach(9);
  vertical.attach(10);
  horizontal.write(hAngle);
  vertical.write(vAngle);
}

void loop() {
  int tl = analogRead(LDR_TL), tr = analogRead(LDR_TR);
  int bl = analogRead(LDR_BL), br = analogRead(LDR_BR);

  int top = (tl + tr) / 2, bottom = (bl + br) / 2;
  int left = (tl + bl) / 2, right = (tr + br) / 2;
  int avg = (tl + tr + bl + br) / 4;

  // night detection
  if (avg < DARK_LEVEL) {
    if (darkSince == 0) darkSince = millis();
    if (millis() - darkSince > NIGHT_TIME) {
      hAngle = EAST_ANGLE; vAngle = 45;      // park facing sunrise
      horizontal.write(hAngle);
      vertical.write(vAngle);
    }
    delay(500);
    return;
  }
  darkSince = 0;

  if (abs(top - bottom) > TOLERANCE) {
    vAngle += (top > bottom) ? 1 : -1;
    vAngle = constrain(vAngle, 0, 90);
    vertical.write(vAngle);
  }
  if (abs(left - right) > TOLERANCE) {
    hAngle += (left > right) ? 1 : -1;
    hAngle = constrain(hAngle, 0, 180);
    horizontal.write(hAngle);
  }

  float panelVolts = analogRead(PANEL_PIN) * 5.0 / 1023.0 * 2.0;   // x2 for the divider
  Serial.print("H: "); Serial.print(hAngle);
  Serial.print("  V: "); Serial.print(vAngle);
  Serial.print("  Panel: "); Serial.print(panelVolts); Serial.println(" V");
  delay(30);
}
