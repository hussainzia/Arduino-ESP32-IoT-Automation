/*
  ============================================================
  PROJECT : IR Obstacle / Line Sensor (FC-51, TCRT5000)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    An IR LED shines light and a photodiode checks if it bounces
    back. Used for line following (facing down) and obstacle
    detection (facing forward, range 2-30 cm).

  PARTS
    - Arduino UNO
    - IR sensor module (FC-51 or TCRT5000)

  WIRING
    IR VCC -> 5V
    IR GND -> GND
    IR OUT -> D2
    LED    -> D13   (built-in LED, nothing to connect)

  HOW IT WORKS
    1. Object / white surface reflects IR -> OUT = LOW.
    2. Nothing / black surface            -> OUT = HIGH.
    3. The built-in LED turns on when something is detected.

  TIPS
    - Turn the blue potentiometer to change the detection distance.
    - Sunlight contains IR and can confuse the sensor; test indoors.
  ============================================================
*/

#define IR_PIN  2
#define LED_PIN 13

void setup() {
  Serial.begin(9600);
  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int value = digitalRead(IR_PIN);
  if (value == LOW) {
    Serial.println("Object / white detected");
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.println("Nothing / black");
    digitalWrite(LED_PIN, LOW);
  }
  delay(200);
}
