# MPU6050 Accelerometer + Gyroscope (tilt angles)

**Level:** Intermediate &nbsp;|&nbsp; **Board:** Arduino UNO / Nano / ESP32

## About

Reads acceleration and rotation, then calculates pitch and roll angles. Used in gesture control, self-balancing robots and drones. No extra library needed.

## Components

- Arduino UNO
- MPU6050 (GY-521 module)

## Wiring

| From | To | Note |
|---|---|---|
| MPU6050 VCC | 5V |  |
| MPU6050 GND | GND |  |
| MPU6050 SDA | A4 | GPIO21 on ESP32 |
| MPU6050 SCL | A5 | GPIO22 on ESP32 |

## Libraries

- Wire (built in)

## How it works

1. Register 0x6B = 0 wakes the chip up.
2. 14 bytes from register 0x3B: accel XYZ, temperature, gyro XYZ.
3. Pitch/roll come from the direction of gravity (atan2).

## Tips & troubleshooting

- Accelerometer: 16384 = 1 g.  Gyro: 131 = 1 degree per second.
- Use Serial Plotter (Tools menu) to see nice live graphs.

## How to upload

1. Build the circuit using the wiring table.
2. Open the `.ino` file in the Arduino IDE (or copy-paste the code into a new sketch).
3. Install the ESP32 board package if you haven't (see the main README), then select **ESP32 Dev Module**.
4. Install the libraries listed above from **Sketch > Include Library > Manage Libraries**.
5. Change any settings at the top of the code (WiFi name, thresholds, pins), then click **Upload**.
6. Open the Serial Monitor (baud rate shown in `Serial.begin(...)`) to see what the project is doing.

---
[⬅ Back to category](../README.md) · [🏠 All projects](../../README.md)
