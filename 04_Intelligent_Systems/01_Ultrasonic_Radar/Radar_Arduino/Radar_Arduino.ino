/*
  ============================================================
  PROJECT : Ultrasonic Radar System (Arduino + Processing display)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    A servo sweeps an ultrasonic sensor from 15 to 165 degrees
    like a real radar. The data goes to the PC, where the
    Processing sketch (Radar_Display) draws a green radar screen
    with detected objects in red. A crowd favourite at exhibitions.

  PARTS
    - Arduino UNO
    - HC-SR04 ultrasonic sensor
    - SG90 servo (glue the sensor on top)
    - PC with Processing installed (free: processing.org)

  WIRING
    HC-SR04 TRIG -> D10
    HC-SR04 ECHO -> D11
    Servo signal -> D9
    HC-SR04 and servo VCC / GND -> 5V / GND

  LIBRARIES
    - Servo (built in)

  HOW IT WORKS
    1. For every angle, the Arduino sends "angle,distance." over USB serial.
    2. Processing reads these values and draws the radar.

  SETUP
    1. Upload this sketch. Close the Arduino Serial Monitor (only one program can use the port).
    2. Open Radar_Display/Radar_Display.pde in Processing.
    3. Set the correct port name in the Processing sketch (COM3, /dev/ttyUSB0...) and press Run.

  TIPS
    - The radar shows objects up to 40 cm; change MAX_RANGE in both sketches to see farther.
  ============================================================
*/

#include <Servo.h>

#define TRIG 10
#define ECHO 11
#define SERVO_PIN 9

Servo radarServo;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  radarServo.attach(SERVO_PIN);
}

void loop() {
  for (int angle = 15; angle <= 165; angle++) scan(angle);
  for (int angle = 165; angle >= 15; angle--) scan(angle);
}

void scan(int angle) {
  radarServo.write(angle);
  delay(30);
  int distance = readDistanceCM();
  Serial.print(angle);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(".");
}

int readDistanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000UL);
  if (duration == 0) return 999;
  return duration / 58;
}
