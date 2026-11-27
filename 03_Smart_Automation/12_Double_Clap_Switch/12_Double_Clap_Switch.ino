/*
  ============================================================
  PROJECT : Double Clap Switch (clap clap -> light on/off)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Clap twice to switch a light ON, twice again for OFF.
    Needing TWO claps within a short window stops false triggers
    from a single loud noise (door slam, cough).

  PARTS
    - Arduino UNO
    - Sound sensor module (KY-038 / LM393 with DO pin)
    - Relay module + lamp (low-voltage LED lamp for testing) or LED

  WIRING
    Sound DO  -> D2
    Sound VCC -> 5V,  GND -> GND
    Relay IN  -> D7
    LED       -> D13  (built-in, mirrors the relay)

  HOW IT WORKS
    1. A clap makes DO go HIGH for a moment.
    2. The first clap starts a timer. A second clap between 150 ms and
       800 ms later toggles the light.
    3. Claps too close together (one echo) are ignored.

  TIPS
    - Turn the module's potentiometer until its LED is just OFF in a quiet room,
      and flashes when you clap.
    - Some modules give LOW on sound: change SOUND_ACTIVE to LOW.
  ============================================================
*/

#define SOUND_PIN 2
#define RELAY_PIN 7
#define LED_PIN   13
#define SOUND_ACTIVE HIGH
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

#define MIN_GAP 150     // ms - ignore echoes faster than this
#define MAX_GAP 800     // ms - second clap must come before this

bool lightOn = false;
int clapCount = 0;
unsigned long firstClap = 0, lastClap = 0;

void setup() {
  Serial.begin(9600);
  pinMode(SOUND_PIN, INPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(SOUND_PIN) == SOUND_ACTIVE && now - lastClap > MIN_GAP) {
    lastClap = now;
    if (clapCount == 0) {
      clapCount = 1;
      firstClap = now;
    } else if (now - firstClap <= MAX_GAP) {
      lightOn = !lightOn;
      digitalWrite(RELAY_PIN, lightOn ? RELAY_ON : RELAY_OFF);
      digitalWrite(LED_PIN, lightOn);
      Serial.println(lightOn ? "Light ON" : "Light OFF");
      clapCount = 0;
      delay(500);          // ignore the room echo
    }
  }

  if (clapCount == 1 && now - firstClap > MAX_GAP) clapCount = 0;   // too slow, reset
}
