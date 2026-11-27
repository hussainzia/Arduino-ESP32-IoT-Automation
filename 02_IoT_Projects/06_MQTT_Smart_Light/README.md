# MQTT Smart Light + Light Sensor (industry-standard IoT)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** ESP32 Dev Module

## About

MQTT is the messaging system used by real IoT products and Home Assistant. The ESP32 subscribes to a "set" topic to turn a light on/off/dim, and publishes its state and the room light level. Control it from any MQTT app, from anywhere.

## Components

- ESP32 dev board
- LED (or LED strip through a MOSFET) + 220 ohm resistor
- LDR + 10k resistor

## Wiring

| From | To | Note |
|---|---|---|
| LED + | GPIO2 | through 220 ohm |
| LED - | GND |  |
| LDR | 3.3V and GPIO34 | 10k from GPIO34 to GND |

## Libraries

- PubSubClient by Nick O'Leary
- WiFi (ESP32 board package)

## Setup

1. Change DEVICE_ID to something unique (e.g. your name + roll number), because the public test broker is shared by everyone.
2. Phone app: "IoT MQTT Panel" or "MQTT Dash". Broker: broker.hivemq.com, port 1883.
3. Add a switch that publishes ON / OFF to  school/<DEVICE_ID>/light/set and a slider (0-100) that publishes to the same topic.
4. Add text widgets subscribed to  .../light/state  and  .../ldr

## How it works

- Messages "ON", "OFF" or a number 0-100 (brightness %) control the LED.
- Every 5 s the light level (%) is published.

## Tips & troubleshooting

- A public broker is fine for learning; use a private broker (or HiveMQ Cloud free tier with username/password) for anything real.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
