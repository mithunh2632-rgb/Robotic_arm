#include <Servo.h>
#include <SoftwareSerial.h>

// ===== BLUETOOTH =====
SoftwareSerial Bluetooth(3, 4); // RX, TX

// ===== SERVOS =====
Servo baseServo;   // continuous (360°)
Servo elbowServo;  // normal
Servo gripServo;   // normal

// ===== PINS =====
const int basePin  = 5;
const int elbowPin = 6;
const int gripPin  = 9;

// ===== POSITIONS =====
int elbowAngle = 90;
int gripAngle  = 60;

// ===== BASE SPEED VALUES =====
const int BASE_STOP  = 90;
const int BASE_LEFT  = 120;
const int BASE_RIGHT = 60;

// ===== SETTINGS =====
int stepSize = 2;
int delayTime = 20;

// ===== CONTROL =====
char currentCmd = 'S';
unsigned long lastCommandTime = 0;
const int timeout = 200;

void setup() {
  Serial.begin(9600);
  Bluetooth.begin(9600);

  baseServo.attach(basePin);
  elbowServo.attach(elbowPin);
  gripServo.attach(gripPin);

  // Initial
  baseServo.write(BASE_STOP);
  elbowServo.write(elbowAngle);
  gripServo.write(gripAngle);

  Serial.println("360 Base Control Ready");
}

void loop() {

  // Read Bluetooth
  if (Bluetooth.available()) {
    currentCmd = Bluetooth.read();
    lastCommandTime = millis();
  }

  // Auto stop
  if (millis() - lastCommandTime > timeout) {
    currentCmd = 'S';
  }

  // ===== CONTROL =====
  switch (currentCmd) {

    // ===== BASE (360°) =====
    case 'L': baseServo.write(BASE_LEFT); break;
    case 'R': baseServo.write(BASE_RIGHT); break;

    // ===== ELBOW =====
    case 'U': elbowAngle += stepSize; break;
    case 'D': elbowAngle -= stepSize; break;

    // ===== GRIP =====
    case 'O': gripAngle = 60; break;
    case 'C': gripAngle = 10; break;

    // ===== STOP =====
    case 'S': baseServo.write(BASE_STOP); break;
  }

  // ===== LIMITS =====
  elbowAngle = constrain(elbowAngle, 20, 160);
  gripAngle  = constrain(gripAngle, 20, 80);

  // ===== MOVE =====
  elbowServo.write(elbowAngle);
  gripServo.write(gripAngle);

  delay(delayTime);
}
