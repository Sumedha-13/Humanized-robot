#include <Servo.h>

Servo elbowServo;
Servo handServo;

const int ELBOW_PIN = 9;
const int HAND_PIN = 10;

void setup() {
  Serial.begin(9600);
  elbowServo.attach(ELBOW_PIN);
  handServo.attach(HAND_PIN);

  // Initial neutral position
  elbowServo.write(90);
  handServo.write(90);

  Serial.println("Servos ready at 90°");
}

void loop() {
  // Listen for command from serial
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "WAVE") {
      Serial.println("Command received: WAVE");
      waveGesture();
    } else {
      Serial.println("Unknown command: " + cmd);
    }
  }
}

// --------------------
// Gesture Function
// --------------------
void waveGesture() {
  Serial.println("Lifting elbow...");

  // Step 1: Lift elbow gradually (90° → 0°)
  for (int pos = 90; pos >= 0; pos -= 2) {
    elbowServo.write(pos);
    delay(15);
  }

  Serial.println("Waving hand...");
  // Step 2: Wave hand 3 times (60° ↔️ 120°)
  for (int i = 0; i < 3; i++) {
    for (int pos = 90; pos <= 120; pos += 3) {
      handServo.write(pos);
      delay(15);
    }
    for (int pos = 120; pos >= 60; pos -= 3) {
      handServo.write(pos);
      delay(15);
    }
  }

  // Return hand to neutral
  handServo.write(90);

  Serial.println("Lowering elbow...");
  // Step 3: Return elbow to 90° gradually
  for (int pos = 0; pos <= 90; pos += 2) {
    elbowServo.write(pos);
    delay(15);
  }

  Serial.println("Wave gesture complete!");
}