/*
  ============================================================
  PROJECT : Automatic Touch-free Hand Sanitizer Dispenser
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Put your hand under the nozzle and a small pump sprays one
    dose. It counts uses and blinks a "refill soon" LED after
    REFILL_AFTER doses. Holding your hand there won't empty the
    bottle - you must remove it before the next dose.

  PARTS
    - Arduino UNO
    - IR obstacle sensor (FC-51) facing down
    - 5V relay + small DC pump (or a servo pressing a pump bottle)
    - LED + 220 ohm, push button (reset counter)

  WIRING
    IR OUT       -> D2
    Relay IN     -> D7
    Refill LED   -> D13
    Reset button -> D4   (other leg to GND)

  HOW IT WORKS
    1. Hand detected -> pump ON for DOSE_TIME ms -> OFF.
    2. Waits until the hand is removed before the next dose.
    3. Press the button after refilling to reset the counter.

  TIPS
    - Adjust DOSE_TIME for your pump (200-600 ms is typical).
  ============================================================
*/

#define IR_PIN    2
#define RESET_BTN 4
#define PUMP_PIN  7
#define LED_PIN   13
#define PUMP_ON   LOW
#define PUMP_OFF  HIGH
#define DETECTED  LOW

#define DOSE_TIME    400
#define REFILL_AFTER 150

int uses = 0;

void setup() {
  Serial.begin(9600);
  digitalWrite(PUMP_PIN, PUMP_OFF);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(IR_PIN, INPUT);
  pinMode(RESET_BTN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (digitalRead(IR_PIN) == DETECTED) {
    digitalWrite(PUMP_PIN, PUMP_ON);
    delay(DOSE_TIME);
    digitalWrite(PUMP_PIN, PUMP_OFF);
    uses++;
    Serial.print("Doses: ");
    Serial.println(uses);
    while (digitalRead(IR_PIN) == DETECTED) delay(50);   // wait for hand to leave
    delay(300);
  }

  if (digitalRead(RESET_BTN) == LOW) {
    uses = 0;
    Serial.println("Refilled - counter reset");
    delay(500);
  }

  digitalWrite(LED_PIN, uses >= REFILL_AFTER ? (millis() / 500) % 2 : LOW);
}
