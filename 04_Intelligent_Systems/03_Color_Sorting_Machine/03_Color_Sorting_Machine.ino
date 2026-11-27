/*
  ============================================================
  PROJECT : Color Sorting Machine (with a simple "learning" step)
  LEVEL   : Advanced
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Sorts colored balls/candies into different cups automatically.
    Instead of fixed if-else rules, it LEARNS your colors: show it
    each color once in teach mode, and it then classifies objects
    by finding the closest learned color (nearest-neighbour - a
    basic machine-learning idea). Counts each color.

  PARTS
    - Arduino UNO
    - TCS3200 color sensor
    - 2x SG90 servo (top = feeder, bottom = chute)
    - Cardboard / 3D-printed frame, tube for the balls
    - Push button (teach mode)

  WIRING
    TCS3200 S0 / S1 / S2 / S3 -> D4 / D5 / D6 / D7
    TCS3200 OUT               -> D8
    TCS3200 OE                -> GND
    Top servo (feeder)        -> D9
    Bottom servo (chute)      -> D10
    Teach button              -> D2   (other leg to GND)

  LIBRARIES
    - Servo, EEPROM (built in)

  HOW IT WORKS
    1. Feeder servo takes a ball from the tube to the sensor, then to the drop hole.
    2. Sensor reads R, G, B; the closest learned color wins.
    3. Chute servo turns to that color's cup; feeder drops the ball.

    TEACH MODE (hold button at power-on):
      For each color 1..NUM_COLORS: put a ball of that color in the tube,
      press the button - the feeder brings it under the sensor and stores its RGB.
      Values are saved in EEPROM, so teach only once.

  TIPS
    - Feeder angles (LOAD, SENSE, DROP) must match your frame. Test them first.
    - Readings drift with room light: cover the sensor area.
  ============================================================
*/

#include <Servo.h>
#include <EEPROM.h>

#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define OUT_PIN 8
#define FEEDER_PIN 9
#define CHUTE_PIN 10
#define TEACH_BTN 2

#define NUM_COLORS 5
#define FEED_LOAD  160   // feeder under the tube
#define FEED_SENSE 95    // feeder under the sensor
#define FEED_DROP  35    // feeder over the drop hole

const char* colorNames[NUM_COLORS] = {"Red", "Orange", "Green", "Yellow", "Blue"};
const int   chuteAngle[NUM_COLORS] = {30, 60, 90, 120, 150};

int ref[NUM_COLORS][3];          // learned R, G, B for each color
int counts[NUM_COLORS] = {0};
Servo feeder, chute;

void setup() {
  Serial.begin(9600);
  pinMode(S0, OUTPUT); pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT); pinMode(S3, OUTPUT);
  pinMode(OUT_PIN, INPUT);
  pinMode(TEACH_BTN, INPUT_PULLUP);
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);
  feeder.attach(FEEDER_PIN);
  chute.attach(CHUTE_PIN);
  feeder.write(FEED_LOAD);

  if (digitalRead(TEACH_BTN) == LOW || EEPROM.read(0) != 0x5A) teachMode();
  else EEPROM.get(1, ref);
  Serial.println("Sorting started");
}

void loop() {
  feeder.write(FEED_LOAD);  delay(600);
  feeder.write(FEED_SENSE); delay(500);

  int r, g, b;
  readRGB(r, g, b);
  int c = classify(r, g, b);

  Serial.print("RGB "); Serial.print(r); Serial.print(" ");
  Serial.print(g); Serial.print(" "); Serial.print(b);

  if (c < 0) {
    Serial.println(" -> empty, waiting");
    delay(1000);
    return;
  }
  counts[c]++;
  Serial.print(" -> "); Serial.print(colorNames[c]);
  Serial.print("  (total "); Serial.print(counts[c]); Serial.println(")");

  chute.write(chuteAngle[c]);
  delay(400);
  feeder.write(FEED_DROP);
  delay(500);
}

void readRGB(int &r, int &g, int &b) {
  long sr = 0, sg = 0, sb = 0;
  for (int i = 0; i < 5; i++) {                 // average 5 readings
    sr += readFilter(LOW, LOW);
    sg += readFilter(HIGH, HIGH);
    sb += readFilter(LOW, HIGH);
  }
  r = sr / 5; g = sg / 5; b = sb / 5;
}

int readFilter(int s2, int s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(10);
  return pulseIn(OUT_PIN, LOW, 50000UL);
}

// Nearest neighbour: the learned color with the smallest distance wins
int classify(int r, int g, int b) {
  long best = 2147483647L;
  int bestIndex = -1;
  for (int i = 0; i < NUM_COLORS; i++) {
    long dr = r - ref[i][0], dg = g - ref[i][1], db = b - ref[i][2];
    long dist = dr * dr + dg * dg + db * db;
    if (dist < best) { best = dist; bestIndex = i; }
  }
  if (best > 4000L) return -1;                   // too far from every color = empty / unknown
  return bestIndex;
}

void teachMode() {
  Serial.println("TEACH MODE");
  while (digitalRead(TEACH_BTN) == LOW);         // wait for release
  for (int i = 0; i < NUM_COLORS; i++) {
    Serial.print("Load a "); Serial.print(colorNames[i]); Serial.println(" ball and press the button");
    while (digitalRead(TEACH_BTN) == HIGH);
    delay(50);
    while (digitalRead(TEACH_BTN) == LOW);
    feeder.write(FEED_LOAD);  delay(600);
    feeder.write(FEED_SENSE); delay(500);
    readRGB(ref[i][0], ref[i][1], ref[i][2]);
    Serial.print("Learned "); Serial.print(colorNames[i]); Serial.print(": ");
    Serial.print(ref[i][0]); Serial.print(" "); Serial.print(ref[i][1]); Serial.print(" "); Serial.println(ref[i][2]);
    chute.write(chuteAngle[i]); delay(400);
    feeder.write(FEED_DROP);    delay(500);
  }
  EEPROM.write(0, 0x5A);
  EEPROM.put(1, ref);
  Serial.println("Saved!");
}
