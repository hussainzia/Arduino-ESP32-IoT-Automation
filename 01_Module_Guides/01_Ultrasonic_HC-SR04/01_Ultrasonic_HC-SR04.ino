/*
  ============================================================
  PROJECT : Ultrasonic Distance Sensor (HC-SR04)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    The HC-SR04 sends a 40 kHz sound pulse and listens for the
    echo. The time until the echo returns tells us the distance.
    Range: 2 cm to about 400 cm.

  PARTS
    - Arduino UNO
    - HC-SR04 ultrasonic sensor

  WIRING
    HC-SR04 VCC  -> 5V
    HC-SR04 TRIG -> D9
    HC-SR04 ECHO -> D10
    HC-SR04 GND  -> GND

  HOW IT WORKS
    1. TRIG goes HIGH for 10 microseconds to send the pulse.
    2. pulseIn() measures how long ECHO stays HIGH.
    3. distance (cm) = time (us) / 58   (sound travels there and back)

  TIPS
    - Readings of 0 or 999 mean no echo: object too far or too soft (cloth absorbs sound).
    - With ESP32 (3.3 V) put a voltage divider on ECHO (1k + 2k).
  ============================================================
*/

#define TRIG 9
#define ECHO 10

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  long cm = readDistanceCM();
  Serial.print("Distance: ");
  Serial.print(cm);
  Serial.println(" cm");
  delay(200);
}

long readDistanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 30000UL);   // 30 ms timeout
  if (duration == 0) return 999;                  // no echo
  return duration / 58;
}
