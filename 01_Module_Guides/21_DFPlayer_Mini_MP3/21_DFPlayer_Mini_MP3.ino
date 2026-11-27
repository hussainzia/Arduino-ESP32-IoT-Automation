/*
  ============================================================
  PROJECT : MP3 Player (DFPlayer Mini) - make projects talk
  LEVEL   : Intermediate
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Plays MP3 files from a micro SD card. Use it for voice
    announcements ("Access granted", "Welcome", alarms).
    Press the button to play the next file.

  PARTS
    - Arduino UNO
    - DFPlayer Mini + micro SD card (FAT32, max 32 GB)
    - Small speaker (3 W, 4-8 ohm)
    - Push button, 1k resistor

  WIRING
    DFPlayer VCC  -> 5V
    DFPlayer GND  -> GND
    DFPlayer TX   -> D10   (Arduino RX)
    DFPlayer RX   -> D11   (through 1k resistor)
    DFPlayer SPK1 -> Speaker +
    DFPlayer SPK2 -> Speaker -
    Button        -> D2    (other leg to GND)

  LIBRARIES
    - DFRobotDFPlayerMini by DFRobot

  HOW IT WORKS
    Files on the SD card must be named 0001.mp3, 0002.mp3 ...
    play(1) plays 0001.mp3.

  TIPS
    - "Unable to begin" = check TX/RX crossing, the 1k resistor and the SD card format.
    - Make free voice files with any text-to-speech website and save them as MP3.
  ============================================================
*/

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#define BUTTON 2

SoftwareSerial mp3Serial(10, 11);   // RX, TX
DFRobotDFPlayerMini player;

void setup() {
  Serial.begin(9600);
  mp3Serial.begin(9600);
  pinMode(BUTTON, INPUT_PULLUP);

  if (!player.begin(mp3Serial)) {
    Serial.println("Unable to begin DFPlayer - check wiring and SD card");
    while (true);
  }
  player.volume(20);    // 0-30
  player.play(1);       // play 0001.mp3
  Serial.println("Playing track 1");
}

void loop() {
  if (digitalRead(BUTTON) == LOW) {
    player.next();
    Serial.println("Next track");
    delay(400);         // simple debounce
  }
}
