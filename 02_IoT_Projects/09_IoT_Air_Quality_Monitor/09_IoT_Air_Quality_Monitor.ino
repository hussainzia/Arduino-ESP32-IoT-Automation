/*
  ============================================================
  PROJECT : IoT Air Quality Monitor (OLED + live web graph)
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Monitors air quality with an MQ-135 gas sensor. An OLED shows
    the level and a color-coded status; an RGB LED glows green /
    yellow / red; a web page draws a live graph of the last
    2 minutes. Good for classrooms, kitchens and garages.

  PARTS
    - ESP32 dev board
    - MQ-135 air quality sensor module
    - SSD1306 OLED 128x64 (I2C)
    - RGB LED (common cathode) + 3x 220 ohm
    - 10k + 20k resistors (voltage divider)

  WIRING
    MQ-135 VCC -> VIN (5V)   (heater needs 5 V)
    MQ-135 AO  -> 10k -> GPIO34 -> 20k -> GND   (divider: 5 V -> 3.3 V)
    OLED SDA   -> GPIO21
    OLED SCL   -> GPIO22
    OLED VCC   -> 3.3V
    RGB red    -> GPIO25
    RGB green  -> GPIO26
    RGB blue   -> GPIO27
    All GND    -> GND

  LIBRARIES
    - Adafruit SSD1306, Adafruit GFX
    - WiFi, WebServer (ESP32 board package)

  HOW IT WORKS
    1. Reading is shown as an Air Quality Index from 0-500 (relative).
    2. Below GOOD_LIMIT = Good, below POOR_LIMIT = Moderate, above = Poor.
    3. The page fetches the last 60 readings and draws them on a canvas.

  TIPS
    - Warm up 2-3 minutes. Note the clean-air value, then set GOOD_LIMIT a bit above it.
    - Test with a lighter (unlit gas) or hand sanitizer (alcohol) near the sensor.
    - The value is relative - it is not a calibrated ppm meter.
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

#define MQ_PIN 34
#define RED_PIN 25
#define GREEN_PIN 26
#define BLUE_PIN 27
#define GOOD_LIMIT 150
#define POOR_LIMIT 300
#define HISTORY 60

Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);

int history[HISTORY];
int histIndex = 0;
int aqi = 0;
unsigned long lastRead = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Air Quality</title><style>
body{font-family:sans-serif;background:#111827;color:#f9fafb;text-align:center;padding:14px}
#v{font-size:56px;font-weight:bold}canvas{background:#1f2937;border-radius:12px;width:100%;max-width:520px}
</style></head><body><h2>Air Quality</h2><div id="v">--</div><div id="s">--</div><br>
<canvas id="c" width="520" height="220"></canvas>
<script>
var c=document.getElementById('c').getContext('2d');
function col(v){return v<150?'#22c55e':(v<300?'#eab308':'#ef4444');}
function u(){fetch('/data').then(function(r){return r.json();}).then(function(d){
var last=d.h[d.h.length-1];v.innerText=last;v.style.color=col(last);
s.innerText=last<150?'GOOD':(last<300?'MODERATE':'POOR - ventilate!');
c.clearRect(0,0,520,220);c.strokeStyle='#374151';
[150,300].forEach(function(l){var y=220-l/500*220;c.beginPath();c.moveTo(0,y);c.lineTo(520,y);c.stroke();});
c.lineWidth=3;c.strokeStyle=col(last);c.beginPath();
d.h.forEach(function(p,i){var x=i*520/(d.h.length-1),y=220-Math.min(p,500)/500*220;i?c.lineTo(x,y):c.moveTo(x,y);});
c.stroke();c.lineWidth=1;}).catch(function(){});}
u();setInterval(u,2000);
</script></body></html>
)HTML";

void setup() {
  Serial.begin(115200);
  pinMode(RED_PIN, OUTPUT); pinMode(GREEN_PIN, OUTPUT); pinMode(BLUE_PIN, OUTPUT);
  for (int i = 0; i < HISTORY; i++) history[i] = 0;

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED not found");
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nOpen http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/data", []() {
    String j = "{\"h\":[";
    for (int i = 0; i < HISTORY; i++) {
      j += String(history[(histIndex + i) % HISTORY]);   // oldest first
      if (i < HISTORY - 1) j += ",";
    }
    server.send(200, "application/json", j + "]}");
  });
  server.begin();
}

void loop() {
  server.handleClient();
  if (millis() - lastRead < 2000) return;
  lastRead = millis();

  long sum = 0;
  for (int i = 0; i < 20; i++) { sum += analogRead(MQ_PIN); delay(2); }
  aqi = map(sum / 20, 0, 4095, 0, 500);

  history[histIndex] = aqi;
  histIndex = (histIndex + 1) % HISTORY;

  const char* status;
  if (aqi < GOOD_LIMIT)      { status = "GOOD";     setRGB(0, 255, 0); }
  else if (aqi < POOR_LIMIT) { status = "MODERATE"; setRGB(255, 120, 0); }
  else                       { status = "POOR";     setRGB(255, 0, 0); }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Air Quality  ");
  display.println(WiFi.localIP());
  display.setTextSize(3);
  display.setCursor(0, 18);
  display.println(aqi);
  display.setTextSize(2);
  display.setCursor(0, 46);
  display.println(status);
  display.display();
}

void setRGB(int r, int g, int b) {
  analogWrite(RED_PIN, r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN, b);
}
