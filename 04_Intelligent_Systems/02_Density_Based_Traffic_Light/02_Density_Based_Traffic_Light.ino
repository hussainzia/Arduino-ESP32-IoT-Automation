/*
  ============================================================
  PROJECT : Density-Based Smart Traffic Light (4-way junction)
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Normal traffic lights give every road the same green time,
    even when a road is empty. This junction measures traffic:
      - Heavy queue on a road -> longer green (12 s)
      - Light traffic         -> normal green (5 s)
      - No car waiting at all -> that road is skipped
    It also stops one busy road from blocking the others forever.

  PARTS
    - Arduino UNO
    - 12 LEDs (4x red, 4x yellow, 4x green) + 12x 220 ohm
      (or 4 ready-made traffic light modules)
    - 8 IR obstacle sensors (2 per road)
    - Cardboard junction model with toy cars

  WIRING
    Road 1 R / Y / G -> D2 / D3 / D4
    Road 2 R / Y / G -> D5 / D6 / D7
    Road 3 R / Y / G -> D8 / D9 / D10
    Road 4 R / Y / G -> D11 / D12 / D13
    Road 1 sensors: near stop line -> A0, far back (queue) -> A4
    Road 2 sensors: near -> A1, far -> A5
    Road 3 sensors: near -> D0*, far -> D1*
    Road 4 sensors: near -> A2, far -> A3
    (* see TIPS)

  HOW IT WORKS
    - "near" sensor = at least one car waiting.
    - "far" sensor  = long queue (heavy traffic).
    - Roads are served in turn (1-2-3-4) so nobody waits forever,
      but the green time depends on that road's density.

  TIPS
    - D0/D1 are the USB serial pins: unplug those two sensors while uploading.
      If you prefer, use only one sensor (near) on road 3 and set ROAD3_FAR_PIN to -1.
    - IR sensor output is LOW when a car is in front of it.
  ============================================================
*/

const int redPin[4]    = {2, 5, 8, 11};
const int yellowPin[4] = {3, 6, 9, 12};
const int greenPin[4]  = {4, 7, 10, 13};
const int nearPin[4]   = {A0, A1, 0, A2};
const int farPin[4]    = {A4, A5, 1, A3};   // set an entry to -1 to disable

#define CAR LOW
#define GREEN_NORMAL 5000UL
#define GREEN_HEAVY  12000UL
#define YELLOW_TIME  2000UL

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(redPin[i], OUTPUT);
    pinMode(yellowPin[i], OUTPUT);
    pinMode(greenPin[i], OUTPUT);
    pinMode(nearPin[i], INPUT);
    if (farPin[i] >= 0) pinMode(farPin[i], INPUT);
    setLight(i, 'R');
  }
}

void loop() {
  bool anyCar = false;
  for (int road = 0; road < 4; road++) {
    bool waiting = digitalRead(nearPin[road]) == CAR;
    bool heavy   = farPin[road] >= 0 && digitalRead(farPin[road]) == CAR;
    if (!waiting && !heavy) continue;          // empty road: skip
    anyCar = true;

    setLight(road, 'G');
    unsigned long greenTime = heavy ? GREEN_HEAVY : GREEN_NORMAL;
    unsigned long start = millis();
    while (millis() - start < greenTime) {
      // end green early if the road empties (after a 3 s minimum)
      bool stillCars = digitalRead(nearPin[road]) == CAR ||
                       (farPin[road] >= 0 && digitalRead(farPin[road]) == CAR);
      if (!stillCars && millis() - start > 3000) break;
      delay(100);
    }
    setLight(road, 'Y');
    delay(YELLOW_TIME);
    setLight(road, 'R');
    delay(500);                                // all-red safety gap
  }

  if (!anyCar) {                               // night mode: blink all yellow
    for (int i = 0; i < 4; i++) { digitalWrite(redPin[i], LOW); digitalWrite(yellowPin[i], HIGH); }
    delay(500);
    for (int i = 0; i < 4; i++) setLight(i, 'R');
    delay(500);
  }
}

void setLight(int road, char color) {
  digitalWrite(redPin[road],    color == 'R');
  digitalWrite(yellowPin[road], color == 'Y');
  digitalWrite(greenPin[road],  color == 'G');
}
