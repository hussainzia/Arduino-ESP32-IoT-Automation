/*
  ============================================================
  PROJECT : RGB LED Strip / Ring (WS2812B NeoPixel)
  LEVEL   : Beginner
  BOARD   : Arduino UNO / Nano / ESP32
  ============================================================
  ABOUT
    Every LED can show any color, controlled by a single wire.
    Demo: color wipe, rainbow and a "scanner" light.

  PARTS
    - Arduino UNO
    - WS2812B strip or ring (8-60 LEDs)
    - 330 ohm resistor, 1000uF capacitor (recommended)

  WIRING
    Strip DIN -> D6   (through 330 ohm resistor)
    Strip 5V  -> 5V   (external 5 V for more than ~15 LEDs)
    Strip GND -> GND

  LIBRARIES
    - Adafruit NeoPixel

  HOW IT WORKS
    setPixelColor(i, color) sets LED number i, show() updates the strip.

  TIPS
    - Each LED can use 60 mA at full white. 30 LEDs = 1.8 A! Keep brightness low.
    - Change NUM_LEDS to match your strip.
  ============================================================
*/

#include <Adafruit_NeoPixel.h>

#define LED_PIN  6
#define NUM_LEDS 16

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(50);   // 0-255
  strip.show();
}

void loop() {
  colorWipe(strip.Color(255, 0, 0), 40);   // red
  colorWipe(strip.Color(0, 255, 0), 40);   // green
  colorWipe(strip.Color(0, 0, 255), 40);   // blue
  rainbow(3);
  scanner(strip.Color(255, 0, 0), 3);
}

void colorWipe(uint32_t color, int wait) {
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, color);
    strip.show();
    delay(wait);
  }
}

void rainbow(int cycles) {
  for (long hue = 0; hue < 65536L * cycles; hue += 512) {
    for (int i = 0; i < NUM_LEDS; i++) {
      uint16_t pixelHue = hue + (i * 65536L / NUM_LEDS);
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(10);
  }
}

void scanner(uint32_t color, int rounds) {
  for (int r = 0; r < rounds; r++) {
    for (int i = 0; i < NUM_LEDS; i++)      { strip.clear(); strip.setPixelColor(i, color); strip.show(); delay(40); }
    for (int i = NUM_LEDS - 1; i >= 0; i--) { strip.clear(); strip.setPixelColor(i, color); strip.show(); delay(40); }
  }
}
