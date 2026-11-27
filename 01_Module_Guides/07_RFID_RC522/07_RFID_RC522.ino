/*
  ============================================================
  PROJECT : RFID Reader (RC522) - read card UID
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano
  ============================================================
  ABOUT
    Reads the unique ID (UID) of RFID cards and key tags.
    Copy the printed UID into door-lock / attendance projects.

  PARTS
    - Arduino UNO
    - RC522 RFID module + card / key tag

  WIRING
    RC522 SDA (SS) -> D10
    RC522 SCK      -> D13
    RC522 MOSI     -> D11
    RC522 MISO     -> D12
    RC522 RST      -> D9
    RC522 3.3V     -> 3.3V   (NOT 5V)
    RC522 GND      -> GND
    RC522 IRQ      -> not connected

  LIBRARIES
    - MFRC522 by GithubCommunity (miguelbalboa)

  HOW IT WORKS
    1. Hold a card near the reader.
    2. The UID is printed like "A3 4F 1B 9C".

  TIPS
    - Nothing happens? Re-check the 3.3V pin and SPI wires; the RC522 is NOT 5V tolerant on power.
  ============================================================
*/

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN  10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("Scan a card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial())   return;

  Serial.print("Card UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(500);
}
