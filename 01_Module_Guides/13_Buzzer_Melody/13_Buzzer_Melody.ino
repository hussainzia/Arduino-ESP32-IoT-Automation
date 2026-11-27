/*
  ============================================================
  PROJECT : Buzzer - beeps, siren and a melody
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Plays a beep, a police-style siren and the folk tune
    "Twinkle Twinkle Little Star" on a passive buzzer.

  PARTS
    - Arduino UNO
    - Passive buzzer (active buzzers only make one tone)

  WIRING
    Buzzer + -> D8
    Buzzer - -> GND

  HOW IT WORKS
    tone(pin, frequency, duration) makes a square wave.
    Each note is a frequency in Hz (C4 = 262 Hz, A4 = 440 Hz).

  TIPS
    - Active buzzer: just use digitalWrite HIGH/LOW instead of tone().
    - tone() uses Timer2, which disables PWM on pins 3 and 11 on the UNO.
  ============================================================
*/

#define BUZZER 8

// Note frequencies (Hz)
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440

int melody[]    = {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4};
int durations[] = {4,  4,  4,  4,  4,  4,  2,  4,  4,  4,  4,  4,  4,  2};  // 4 = quarter, 2 = half

void setup() {
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  beep(3);
  delay(1000);
  siren(2);
  delay(1000);
  playMelody();
  delay(3000);
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    tone(BUZZER, 1000, 150);
    delay(300);
  }
}

void siren(int cycles) {
  for (int c = 0; c < cycles; c++) {
    for (int f = 600; f <= 1200; f += 10) { tone(BUZZER, f); delay(5); }
    for (int f = 1200; f >= 600; f -= 10) { tone(BUZZER, f); delay(5); }
  }
  noTone(BUZZER);
}

void playMelody() {
  int notes = sizeof(melody) / sizeof(melody[0]);
  for (int i = 0; i < notes; i++) {
    int length = 1000 / durations[i];
    tone(BUZZER, melody[i], length);
    delay(length * 1.3);   // small gap between notes
  }
  noTone(BUZZER);
}
