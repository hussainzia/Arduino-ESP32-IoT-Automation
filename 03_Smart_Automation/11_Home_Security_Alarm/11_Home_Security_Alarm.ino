/*
  ============================================================
  PROJECT : Home Security Alarm with Exit & Entry Delay
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Works like a real burglar alarm panel:
      - Press ARM: you get 10 s (fast beeps) to leave the room.
      - Motion while armed: 10 s entry delay to disarm (slow beeps).
      - Not disarmed in time: full siren for 60 s.
    A door magnetic switch (reed) can be added as a second sensor.

  PARTS
    - Arduino UNO
    - PIR sensor HC-SR501
    - Magnetic door switch (reed switch, optional)
    - Buzzer (or 12 V siren through a relay)
    - Push button (arm/disarm), red LED + green LED

  WIRING
    PIR OUT        -> D2
    Door reed      -> D3   (other wire to GND; closed door = LOW)
    Arm button     -> D4   (other leg to GND)
    Buzzer +       -> D8
    Red LED        -> D12  (armed)
    Green LED      -> D11  (disarmed)

  HOW IT WORKS
    State machine: DISARMED -> EXIT_DELAY -> ARMED -> ENTRY_DELAY -> SIREN
    The same button arms and disarms.

  TIPS
    - In a real system, disarming uses a keypad/RFID - combine with project 04 (RFID) or 05 (keypad)!
    - No door switch? Set USE_DOOR_SENSOR to false.
  ============================================================
*/

#define PIR_PIN   2
#define DOOR_PIN  3
#define ARM_BTN   4
#define BUZZER    8
#define RED_LED   12
#define GREEN_LED 11
#define USE_DOOR_SENSOR true

#define EXIT_DELAY  10000UL
#define ENTRY_DELAY 10000UL
#define SIREN_TIME  60000UL

enum State { DISARMED, EXIT_WAIT, ARMED, ENTRY_WAIT, SIREN };
State state = DISARMED;
unsigned long stateStart = 0;

void setState(State s) {
  state = s;
  stateStart = millis();
  noTone(BUZZER);
  const char* names[] = {"DISARMED", "EXIT DELAY", "ARMED", "ENTRY DELAY", "SIREN!"};
  Serial.println(names[s]);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(DOOR_PIN, INPUT_PULLUP);
  pinMode(ARM_BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  setState(DISARMED);
}

bool intrusion() {
  bool motion = digitalRead(PIR_PIN) == HIGH;
  bool doorOpen = USE_DOOR_SENSOR && digitalRead(DOOR_PIN) == HIGH;
  return motion || doorOpen;
}

bool buttonPressed() {
  if (digitalRead(ARM_BTN) == LOW) {
    delay(40);
    while (digitalRead(ARM_BTN) == LOW);
    return true;
  }
  return false;
}

void loop() {
  unsigned long elapsed = millis() - stateStart;
  bool pressed = buttonPressed();

  switch (state) {
    case DISARMED:
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(RED_LED, LOW);
      if (pressed) setState(EXIT_WAIT);
      break;

    case EXIT_WAIT:
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, (elapsed / 250) % 2);
      if ((elapsed / 250) % 2) tone(BUZZER, 2000, 50);
      if (pressed) setState(DISARMED);
      else if (elapsed > EXIT_DELAY) setState(ARMED);
      break;

    case ARMED:
      digitalWrite(RED_LED, HIGH);
      if (pressed) setState(DISARMED);
      else if (intrusion()) setState(ENTRY_WAIT);
      break;

    case ENTRY_WAIT:
      digitalWrite(RED_LED, (elapsed / 500) % 2);
      if ((elapsed / 1000) % 2) tone(BUZZER, 1200, 100);
      if (pressed) setState(DISARMED);
      else if (elapsed > ENTRY_DELAY) setState(SIREN);
      break;

    case SIREN: {
      int f = 800 + (elapsed % 1000);          // rising siren
      tone(BUZZER, f);
      digitalWrite(RED_LED, (elapsed / 100) % 2);
      if (pressed) setState(DISARMED);
      else if (elapsed > SIREN_TIME) setState(ARMED);   // re-arm after siren
      break;
    }
  }
}
