/*
  ============================================================
  PROJECT : Servo Motor (SG90 / MG996R) - sweep and knob control
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    A servo turns to an exact angle (0-180 degrees). This sketch
    has two modes: automatic sweep, or follow a potentiometer.

  PARTS
    - Arduino UNO
    - SG90 servo
    - 10k potentiometer (optional, for knob mode)

  WIRING
    Servo orange (signal) -> D9
    Servo red (+)         -> 5V   (use external 5 V for big servos)
    Servo brown (-)       -> GND
    Pot middle pin        -> A0   (outer pins to 5V and GND)

  LIBRARIES
    - Servo (built into Arduino IDE)

  HOW IT WORKS
    1. Set KNOB_MODE to false for sweep, true for knob control.
    2. servo.write(angle) moves the servo to that angle.

  TIPS
    - Shaking servo = weak power. Add a 470uF capacitor across 5V/GND.
    - MG996R draws up to 2 A: never power it from the Arduino 5V pin.
  ============================================================
*/

#include <Servo.h>

#define SERVO_PIN 9
#define POT_PIN   A0
#define KNOB_MODE false

Servo myServo;

void setup() {
  myServo.attach(SERVO_PIN);
}

void loop() {
  if (KNOB_MODE) {
    int angle = map(analogRead(POT_PIN), 0, 1023, 0, 180);
    myServo.write(angle);
    delay(15);
  } else {
    for (int a = 0; a <= 180; a++) { myServo.write(a); delay(10); }
    for (int a = 180; a >= 0; a--) { myServo.write(a); delay(10); }
  }
}
