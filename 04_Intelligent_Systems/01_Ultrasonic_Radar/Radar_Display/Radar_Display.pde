/*
  Ultrasonic Radar - PC display (Processing 4)
  Run this in Processing (processing.org), NOT in the Arduino IDE.

  1. Upload Radar_Arduino to the Arduino first and close its Serial Monitor.
  2. Change PORT_INDEX (or PORT_NAME) below to your Arduino port.
     The list of ports is printed in the Processing console when you press Run.
*/

import processing.serial.*;

Serial port;
int PORT_INDEX = 0;          // change if your Arduino is not the first port
String PORT_NAME = "";       // or type it here, e.g. "COM3" or "/dev/ttyUSB0"
int MAX_RANGE = 40;          // cm, same as the Arduino notes

int angle = 0, distance = 0;
String buffer = "";

void setup() {
  size(1200, 700);
  smooth();
  printArray(Serial.list());
  String name = PORT_NAME.length() > 0 ? PORT_NAME : Serial.list()[PORT_INDEX];
  port = new Serial(this, name, 9600);
  port.bufferUntil('.');
}

void draw() {
  // fading trail effect
  noStroke();
  fill(0, 8);
  rect(0, 0, width, height - height * 0.065);
  fill(98, 245, 31);

  drawRadar();
  drawLine();
  drawObject();
  drawText();
}

void serialEvent(Serial p) {
  String data = p.readStringUntil('.');
  if (data == null) return;
  data = data.substring(0, data.length() - 1).trim();
  int comma = data.indexOf(",");
  if (comma < 0) return;
  angle = int(data.substring(0, comma));
  distance = int(data.substring(comma + 1));
}

void drawRadar() {
  pushMatrix();
  translate(width / 2, height - height * 0.074);
  noFill();
  strokeWeight(2);
  stroke(98, 245, 31);
  float w = width - width * 0.0625;
  arc(0, 0, w, w, PI, TWO_PI);
  arc(0, 0, w * 0.73, w * 0.73, PI, TWO_PI);
  arc(0, 0, w * 0.47, w * 0.47, PI, TWO_PI);
  arc(0, 0, w * 0.2, w * 0.2, PI, TWO_PI);
  line(-width / 2, 0, width / 2, 0);
  for (int a = 30; a <= 150; a += 30) {
    line(0, 0, (-width / 2) * cos(radians(a)), (-width / 2) * sin(radians(a)));
  }
  popMatrix();
}

void drawObject() {
  if (distance >= MAX_RANGE) return;
  pushMatrix();
  translate(width / 2, height - height * 0.074);
  strokeWeight(9);
  stroke(255, 10, 10);
  float scale = (width / 2.0 - width * 0.03) / MAX_RANGE;
  float pix = distance * scale;
  line(pix * cos(radians(angle)), -pix * sin(radians(angle)),
       (width / 2.0 - width * 0.03) * cos(radians(angle)), -(width / 2.0 - width * 0.03) * sin(radians(angle)));
  popMatrix();
}

void drawLine() {
  pushMatrix();
  strokeWeight(9);
  stroke(30, 250, 60);
  translate(width / 2, height - height * 0.074);
  line(0, 0, (height - height * 0.12) * cos(radians(angle)), -(height - height * 0.12) * sin(radians(angle)));
  popMatrix();
}

void drawText() {
  fill(0);
  noStroke();
  rect(0, height - height * 0.0648, width, height);
  fill(98, 245, 31);
  textSize(25);
  String status = distance >= MAX_RANGE ? "Out of range" : "In range";
  text("Object: " + status, width * 0.05, height - height * 0.0277);
  text("Angle: " + angle + " deg", width * 0.45, height - height * 0.0277);
  if (distance < MAX_RANGE) text("Distance: " + distance + " cm", width * 0.72, height - height * 0.0277);
}
