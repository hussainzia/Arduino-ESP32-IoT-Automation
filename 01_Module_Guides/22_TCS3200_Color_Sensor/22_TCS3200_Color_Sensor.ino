/*
  ============================================================
  PROJECT : Color Sensor (TCS3200 / TCS230)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Detects the color of an object placed in front of it.
    Prints raw R/G/B values and a color name. Base for color
    sorting machines.

  PARTS
    - Arduino UNO
    - TCS3200 color sensor module

  WIRING
    TCS3200 S0  -> D4
    TCS3200 S1  -> D5
    TCS3200 S2  -> D6
    TCS3200 S3  -> D7
    TCS3200 OUT -> D8
    TCS3200 VCC -> 5V
    TCS3200 GND -> GND
    TCS3200 OE  -> GND

  HOW IT WORKS
    1. S2/S3 choose which color filter (red, green, blue) is active.
    2. OUT gives a square wave. pulseIn measures it:
       SMALLER number = MORE of that color.
    3. The smallest of R, G, B decides the color.

  TIPS
    - Keep the object 1-2 cm away and block outside light (a black tube helps a lot).
    - Note the values for your real objects and adjust detectColor().
  ============================================================
*/

#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define OUT_PIN 8

void setup() {
  Serial.begin(9600);
  pinMode(S0, OUTPUT); pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT); pinMode(S3, OUTPUT);
  pinMode(OUT_PIN, INPUT);
  digitalWrite(S0, HIGH);   // output frequency scaling 20%
  digitalWrite(S1, LOW);
}

void loop() {
  int r = readColor(LOW, LOW);     // red filter
  int g = readColor(HIGH, HIGH);   // green filter
  int b = readColor(LOW, HIGH);    // blue filter

  Serial.print("R: "); Serial.print(r);
  Serial.print("  G: "); Serial.print(g);
  Serial.print("  B: "); Serial.print(b);
  Serial.print("  -> "); Serial.println(detectColor(r, g, b));
  delay(500);
}

int readColor(int s2, int s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(20);
  return pulseIn(OUT_PIN, LOW, 50000UL);
}

String detectColor(int r, int g, int b) {
  if (r > 300 && g > 300 && b > 300) return "Nothing / dark";
  if (r < 60 && g < 60 && b < 60)    return "WHITE";
  if (r < g && r < b)                return "RED";
  if (g < r && g < b)                return "GREEN";
  if (b < r && b < g)                return "BLUE";
  return "Unknown";
}
