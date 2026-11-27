/*
  ============================================================
  PROJECT : Smart Energy-Saving Street Light (LDR + PIR)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Smarter than a normal automatic light:
      - Daytime            -> OFF
      - Night, empty road  -> DIM (30 %) to save energy
      - Night + movement   -> FULL brightness for 10 seconds
    This is how modern smart cities save up to 60 % street-light energy.

  PARTS
    - Arduino UNO
    - LDR + 10k resistor
    - PIR sensor (HC-SR501)
    - White LEDs (3-5) with 220 ohm resistors, or LED strip + MOSFET (IRLZ44N)

  WIRING
    LDR        -> 5V and A0   (10k from A0 to GND)
    PIR OUT    -> D2
    LED(s) +   -> D9   (PWM, through 220 ohm each)
    LED(s) -   -> GND

  HOW IT WORKS
    1. analogRead(LDR) below DARK_LEVEL = night.
    2. At night the LED runs at DIM_LEVEL using PWM.
    3. Motion sets full brightness and restarts a 10 s timer.
    4. Brightness changes are faded smoothly.

  TIPS
    - Watch the LDR value in Serial Monitor at dusk and set DARK_LEVEL.
    - Make a model road with several poles: each pole gets its own PIR for a "light follows the car" effect.
  ============================================================
*/

#define LDR_PIN    A0
#define PIR_PIN    2
#define LIGHT_PIN  9

#define DARK_LEVEL  300     // below this = night
#define DIM_LEVEL   75      // PWM 0-255 (about 30 %)
#define FULL_LEVEL  255
#define HOLD_TIME   10000UL // ms full brightness after motion

int brightness = 0;
unsigned long lastMotion = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_PIN, OUTPUT);
}

void loop() {
  int light = analogRead(LDR_PIN);
  bool night = light < DARK_LEVEL;
  if (digitalRead(PIR_PIN) == HIGH) lastMotion = millis();
  bool recentMotion = millis() - lastMotion < HOLD_TIME;

  int target;
  if (!night)            target = 0;
  else if (recentMotion) target = FULL_LEVEL;
  else                   target = DIM_LEVEL;

  // fade 5 steps at a time
  if (brightness < target) brightness = min(brightness + 5, target);
  if (brightness > target) brightness = max(brightness - 5, target);
  analogWrite(LIGHT_PIN, brightness);

  Serial.print("LDR: "); Serial.print(light);
  Serial.print(night ? "  NIGHT" : "  DAY");
  Serial.print(recentMotion ? "  motion" : "");
  Serial.print("  brightness: "); Serial.println(brightness);
  delay(20);
}
