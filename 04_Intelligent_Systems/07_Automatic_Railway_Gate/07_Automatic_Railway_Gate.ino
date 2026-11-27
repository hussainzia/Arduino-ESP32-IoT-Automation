/*
  ============================================================
  PROJECT : Automatic Railway Crossing Gate (works in both directions)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Prevents accidents at unmanned railway crossings. Sensors on
    both sides detect an approaching train from EITHER direction:
    red lights flash, the bell rings, the gates close. When the
    train has passed the far sensor, the gates open again.

  PARTS
    - Arduino UNO
    - 2x IR obstacle sensor (one on each side of the crossing)
    - 2x SG90 servo (gates on both sides of the road)
    - 2x red LED + 220 ohm, buzzer
    - Toy train or a moving cardboard "train"

  WIRING
    Sensor A (left side)  -> D2
    Sensor B (right side) -> D3
    Gate servo 1          -> D9
    Gate servo 2          -> D10
    Red LED 1             -> D5
    Red LED 2             -> D6
    Buzzer +              -> D8

  LIBRARIES
    - Servo (built in)

  HOW IT WORKS
    State machine:
      OPEN    -> sensor A or B sees the train -> CLOSING (remember which side)
      CLOSED  -> wait for the OTHER sensor to see and then lose the train
      then wait CLEAR_TIME -> OPEN
    This works whichever way the train comes from.

  TIPS
    - Put the sensors far enough from the road that gates close before the train arrives.
  ============================================================
*/

#include <Servo.h>

#define SENSOR_A 2
#define SENSOR_B 3
#define LED1 5
#define LED2 6
#define BUZZER 8
#define GATE_OPEN 90
#define GATE_CLOSED 0
#define DETECTED LOW
#define CLEAR_TIME 2000UL

enum State { OPEN, CLOSED_WAIT_EXIT, EXIT_SEEN };
State state = OPEN;
int entrySensor = -1, exitSensor = -1;
unsigned long clearedAt = 0;

Servo gate1, gate2;

void setup() {
  pinMode(SENSOR_A, INPUT);
  pinMode(SENSOR_B, INPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  gate1.attach(9);
  gate2.attach(10);
  moveGates(GATE_OPEN);
}

void loop() {
  bool a = digitalRead(SENSOR_A) == DETECTED;
  bool b = digitalRead(SENSOR_B) == DETECTED;

  switch (state) {
    case OPEN:
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      noTone(BUZZER);
      if (a || b) {
        entrySensor = a ? SENSOR_A : SENSOR_B;
        exitSensor  = a ? SENSOR_B : SENSOR_A;
        warning(1500);                 // lights + bell before closing
        moveGates(GATE_CLOSED);
        state = CLOSED_WAIT_EXIT;
      }
      break;

    case CLOSED_WAIT_EXIT:
      warningTick();
      if (digitalRead(exitSensor) == DETECTED) {
        state = EXIT_SEEN;
        clearedAt = millis();
      }
      break;

    case EXIT_SEEN:
      warningTick();
      if (digitalRead(exitSensor) == DETECTED) clearedAt = millis();   // train still passing
      else if (millis() - clearedAt > CLEAR_TIME) {
        noTone(BUZZER);
        moveGates(GATE_OPEN);
        state = OPEN;
        delay(1000);
      }
      break;
  }
}

// alternate flashing lights + bell
void warningTick() {
  bool phase = (millis() / 400) % 2;
  digitalWrite(LED1, phase);
  digitalWrite(LED2, !phase);
  if ((millis() / 200) % 2) tone(BUZZER, 1200);
  else noTone(BUZZER);
}

void warning(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) warningTick();
}

void moveGates(int target) {
  int current = gate1.read();
  int step = target > current ? 1 : -1;
  for (int a = current; a != target; a += step) {   // slow, realistic movement
    gate1.write(a);
    gate2.write(a);
    warningTick();
    delay(15);
  }
  gate1.write(target);
  gate2.write(target);
}
