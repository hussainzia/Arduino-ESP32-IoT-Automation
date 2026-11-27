/*
  ============================================================
  PROJECT : Smart Dustbin (touch-free lid + "bin full" alert)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Wave your hand and the lid opens by itself, then closes after
    3 seconds. A second sensor inside the lid measures how full
    the bin is: green LED = OK, red LED + beep = FULL, empty me!
    While full, the lid stays closed.

  PARTS
    - Arduino UNO
    - 2x HC-SR04 ultrasonic sensor
    - SG90 / MG90S servo (lid)
    - Green LED, red LED, 2x 220 ohm, buzzer

  WIRING
    Hand sensor TRIG  -> D2   (on the outside, facing up/forward)
    Hand sensor ECHO  -> D3
    Level sensor TRIG -> D4   (under the lid, facing down into the bin)
    Level sensor ECHO -> D5
    Servo signal      -> D9
    Green LED         -> D7
    Red LED           -> D8
    Buzzer +          -> D6

  LIBRARIES
    - Servo (built in)

  HOW IT WORKS
    1. Hand closer than HAND_DISTANCE -> open lid for OPEN_TIME.
    2. Fill % = (BIN_DEPTH - distance to trash) / BIN_DEPTH.
    3. Above FULL_PERCENT the red LED blinks and the lid won't open.

  TIPS
    - Set LID_CLOSED / LID_OPEN for your servo mounting.
    - Measure BIN_DEPTH (from level sensor to bin bottom) in cm.
  ============================================================
*/

#include <Servo.h>

#define HAND_TRIG 2
#define HAND_ECHO 3
#define LEVEL_TRIG 4
#define LEVEL_ECHO 5
#define SERVO_PIN 9
#define GREEN_LED 7
#define RED_LED 8
#define BUZZER 6

#define HAND_DISTANCE 20    // cm
#define BIN_DEPTH     30    // cm
#define FULL_PERCENT  85
#define OPEN_TIME     3000
#define LID_CLOSED    0
#define LID_OPEN      100

Servo lid;
bool fullAlertDone = false;

void setup() {
  Serial.begin(9600);
  pinMode(HAND_TRIG, OUTPUT);  pinMode(HAND_ECHO, INPUT);
  pinMode(LEVEL_TRIG, OUTPUT); pinMode(LEVEL_ECHO, INPUT);
  pinMode(GREEN_LED, OUTPUT);  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lid.attach(SERVO_PIN);
  lid.write(LID_CLOSED);
}

void loop() {
  long trash = readDistanceCM(LEVEL_TRIG, LEVEL_ECHO);
  int fill = constrain((int)((BIN_DEPTH - trash) * 100 / BIN_DEPTH), 0, 100);
  bool full = fill >= FULL_PERCENT;

  digitalWrite(GREEN_LED, !full);
  digitalWrite(RED_LED, full ? (millis() / 400) % 2 : LOW);

  if (full && !fullAlertDone) {             // beep 3 times once
    for (int i = 0; i < 3; i++) { tone(BUZZER, 2000, 200); delay(300); }
    fullAlertDone = true;
  }
  if (!full) fullAlertDone = false;

  delay(30);
  long hand = readDistanceCM(HAND_TRIG, HAND_ECHO);
  if (hand < HAND_DISTANCE && !full) {
    lid.write(LID_OPEN);
    delay(OPEN_TIME);
    lid.write(LID_CLOSED);
    delay(800);                              // let the lid settle before measuring
  }

  Serial.print("Fill: "); Serial.print(fill);
  Serial.print("%  Hand: "); Serial.println(hand);
  delay(100);
}

long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return 999;
  return duration / 58;
}
