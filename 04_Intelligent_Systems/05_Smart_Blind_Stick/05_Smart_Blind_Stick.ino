/*
  ============================================================
  PROJECT : Smart Stick for the Visually Impaired
  LEVEL   : Intermediate
  BOARD   : Arduino Nano (small enough to fit on a stick)
  ============================================================
  ABOUT
    An assistive stick that "sees" for the user:
      - Obstacle ahead: beeps + vibrates FASTER as it gets closer
      - Water / puddle on the ground: different double-beep warning
      - Dark surroundings: a bright LED turns on so others can see the user
      - Panic button: loud siren to call for help
    A meaningful project for science fairs.

  PARTS
    - Arduino Nano
    - HC-SR04 ultrasonic sensor
    - Water / rain sensor (placed at the stick's bottom)
    - LDR + 10k resistor
    - Coin vibration motor + 2N2222 transistor + 1k resistor + 1N4148 diode
    - Buzzer, push button, bright white LED + 100 ohm
    - 9 V battery or 2x 18650 with switch

  WIRING
    HC-SR04 TRIG  -> D9
    HC-SR04 ECHO  -> D10
    Water sensor AO -> A0
    LDR divider   -> A1   (5V - LDR - A1 - 10k - GND)
    Vibration motor (via transistor base, 1k) -> D6
    Buzzer +      -> D8
    Panic button  -> D2   (other leg to GND)
    White LED     -> D12  (through 100 ohm)

  HOW IT WORKS
    Pause between beeps = distance x 10 ms (closer = faster).
    Below 15 cm the alarm is continuous.

  TIPS
    - Mount the ultrasonic sensor at knee height, pointing slightly downward.
    - Test WATER_LEVEL by dipping the water sensor in a glass.
  ============================================================
*/

#define TRIG 9
#define ECHO 10
#define WATER_PIN A0
#define LDR_PIN A1
#define VIBRATOR 6
#define BUZZER 8
#define PANIC_BTN 2
#define LIGHT_LED 12

#define WARN_DISTANCE 100   // cm - start warning
#define DANGER_DISTANCE 15  // cm - continuous alarm
#define WATER_LEVEL 300     // analog value - above = water
#define DARK_LEVEL 250      // analog value - below = dark

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(VIBRATOR, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LIGHT_LED, OUTPUT);
  pinMode(PANIC_BTN, INPUT_PULLUP);
}

void loop() {
  // 1. Panic button has top priority
  if (digitalRead(PANIC_BTN) == LOW) {
    for (int f = 800; f < 2000; f += 20) { tone(BUZZER, f); delay(4); }
    return;
  }
  noTone(BUZZER);

  // 2. Light for visibility in the dark
  digitalWrite(LIGHT_LED, analogRead(LDR_PIN) < DARK_LEVEL);

  // 3. Water warning
  if (analogRead(WATER_PIN) > WATER_LEVEL) {
    tone(BUZZER, 3000, 80); delay(150);
    tone(BUZZER, 3000, 80); delay(400);
    return;
  }

  // 4. Obstacle warning
  long d = readDistanceCM();
  Serial.println(d);
  if (d < DANGER_DISTANCE) {
    digitalWrite(VIBRATOR, HIGH);
    tone(BUZZER, 1500);
    delay(100);
  } else if (d < WARN_DISTANCE) {
    digitalWrite(VIBRATOR, HIGH);
    tone(BUZZER, 1000, 60);
    delay(60);
    digitalWrite(VIBRATOR, LOW);
    delay(d * 10);                // closer = shorter pause = faster beeps
  } else {
    digitalWrite(VIBRATOR, LOW);
    noTone(BUZZER);
    delay(60);
  }
}

long readDistanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 20000UL);
  if (duration == 0) return 999;
  return duration / 58;
}
