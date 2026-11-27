/*
  ============================================================
  PROJECT : WiFi Smart Home - 4 appliances, phone + wall switches
  LEVEL   : Intermediate
  BOARD   : ESP32 Dev Module
  ============================================================
  ABOUT
    Control 4 appliances from a phone web page AND from normal
    push buttons. Both stay in sync. The last state is saved in
    flash memory, so after a power cut everything comes back the
    way it was - just like commercial smart switches.

  PARTS
    - ESP32 dev board
    - 4-channel 5V relay module
    - 4 push buttons
    - Low-voltage loads (LED strips, 12 V fan, DC pump) for testing

  WIRING
    Relay IN1 -> GPIO23
    Relay IN2 -> GPIO22
    Relay IN3 -> GPIO21
    Relay IN4 -> GPIO19
    Relay VCC / GND -> VIN (5V) / GND
    Button 1  -> GPIO13   (other leg to GND)
    Button 2  -> GPIO14
    Button 3  -> GPIO27
    Button 4  -> GPIO26

  LIBRARIES
    - WiFi, WebServer, Preferences (ESP32 board package)

  HOW IT WORKS
    1. Page shows 4 big switches; tapping one calls /toggle?n=<number>.
    2. The page refreshes the state every 2 s, so button presses show up too.
    3. Preferences saves each relay state in flash.

  SAFETY
    - 220 V wiring is dangerous. Test with low-voltage DC loads. Only connect mains
      appliances with a qualified electrician and a proper enclosure.

  TIPS
    - Relays switch the wrong way? Change RELAY_ON to HIGH.
  ============================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

const int relayPins[4]  = {23, 22, 21, 19};
const int buttonPins[4] = {13, 14, 27, 26};
const char* names[4]    = {"Light", "Fan", "TV", "Pump"};
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

bool state[4] = {false, false, false, false};
bool lastButton[4] = {HIGH, HIGH, HIGH, HIGH};
WebServer server(80);
Preferences prefs;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home</title><style>
body{font-family:sans-serif;background:#f1f5f9;margin:0;padding:16px;text-align:center}
.g{display:grid;grid-template-columns:1fr 1fr;gap:14px;max-width:420px;margin:auto}
.b{padding:28px 10px;border-radius:18px;font-size:20px;background:#cbd5e1;color:#334155;cursor:pointer}
.on{background:#22c55e;color:#fff;box-shadow:0 0 18px #22c55e88}
</style></head><body><h2>My Smart Home</h2><div class="g" id="g"></div>
<script>
function draw(d){var h="";for(var i=0;i<4;i++){h+='<div class="b '+(d.s[i]?'on':'')+'" onclick="tg('+i+')">'+
d.n[i]+'<br><b>'+(d.s[i]?'ON':'OFF')+'</b></div>';}document.getElementById('g').innerHTML=h;}
function u(){fetch('/state').then(function(r){return r.json();}).then(draw).catch(function(){});}
function tg(i){fetch('/toggle?n='+i).then(function(r){return r.json();}).then(draw);}
u();setInterval(u,2000);
</script></body></html>
)HTML";

String stateJson() {
  String j = "{\"s\":[";
  for (int i = 0; i < 4; i++) { j += state[i] ? "1" : "0"; if (i < 3) j += ","; }
  j += "],\"n\":[";
  for (int i = 0; i < 4; i++) { j += "\"" + String(names[i]) + "\""; if (i < 3) j += ","; }
  return j + "]}";
}

void applyRelay(int i, bool on) {
  state[i] = on;
  digitalWrite(relayPins[i], on ? RELAY_ON : RELAY_OFF);
  prefs.putBool(("r" + String(i)).c_str(), on);
}

void setup() {
  Serial.begin(115200);
  prefs.begin("home", false);
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
    bool saved = prefs.getBool(("r" + String(i)).c_str(), false);
    state[i] = saved;
    digitalWrite(relayPins[i], saved ? RELAY_ON : RELAY_OFF);
  }

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nOpen http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE); });
  server.on("/state", []() { server.send(200, "application/json", stateJson()); });
  server.on("/toggle", []() {
    int n = server.arg("n").toInt();
    if (n >= 0 && n < 4) applyRelay(n, !state[n]);
    server.send(200, "application/json", stateJson());
  });
  server.begin();
}

void loop() {
  server.handleClient();

  // Wall buttons: toggle on press
  for (int i = 0; i < 4; i++) {
    bool now = digitalRead(buttonPins[i]);
    if (lastButton[i] == HIGH && now == LOW) {
      applyRelay(i, !state[i]);
      delay(30);   // debounce
    }
    lastButton[i] = now;
  }

  // Reconnect if WiFi drops
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(1000);
  }
}
