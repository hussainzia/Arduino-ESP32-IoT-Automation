/*
  ============================================================
  PROJECT : Stepper Motor 28BYJ-48 with ULN2003 driver
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    A stepper motor moves in exact small steps, so you can turn
    it a precise angle without a sensor. 2048 steps = 1 full turn.
    Used in clocks, curtain openers, camera sliders, 3D printers.

  PARTS
    - Arduino UNO
    - 28BYJ-48 5V stepper motor
    - ULN2003 driver board

  WIRING
    ULN2003 IN1 -> D8
    ULN2003 IN2 -> D9
    ULN2003 IN3 -> D10
    ULN2003 IN4 -> D11
    ULN2003 +   -> 5V   (external 5 V is better)
    ULN2003 -   -> GND

  LIBRARIES
    - Stepper (built into Arduino IDE)

  HOW IT WORKS
    One full turn clockwise, pause, half turn back, pause.

  TIPS
    - The pin order in the code is 8, 10, 9, 11 on purpose (coil sequence).
    - Max useful speed is about 15 RPM for this motor.
  ============================================================
*/

#include <Stepper.h>

const int STEPS_PER_REV = 2048;
Stepper stepper(STEPS_PER_REV, 8, 10, 9, 11);

void setup() {
  Serial.begin(9600);
  stepper.setSpeed(12);    // RPM
}

void loop() {
  Serial.println("1 turn clockwise");
  stepper.step(STEPS_PER_REV);
  delay(1000);

  Serial.println("Half turn counter-clockwise");
  stepper.step(-STEPS_PER_REV / 2);
  delay(1000);
}
