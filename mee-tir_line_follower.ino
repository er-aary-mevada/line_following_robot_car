// ------------------------------------
// Dual Mode Line Follower + Bluetooth Control (ESP32)
// ------------------------------------
#include "BluetoothSerial.h"
BluetoothSerial BT;

// Motor A
#define ENA 23  // PWM pin for Motor A
#define IN1 22
#define IN2 21
#define s 150    // base speed
#define t 200    // turning speed

// Motor B
#define ENB 19  // PWM pin for Motor B
#define IN3 18
#define IN4 5

// IR Sensors
#define IRSensorLeft 34
#define IRSensorRight 35

// Mode button (optional)
#define modeButton 4

int mode = 1; // 1 = Line Follow, 2 = Bluetooth Control

void setup() {
  Serial.begin(115200);
  BT.begin("ESP32_Robot"); // Bluetooth device name

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IRSensorLeft, INPUT);
  pinMode(IRSensorRight, INPUT);
  pinMode(modeButton, INPUT_PULLUP);

  Serial.println("ESP32 Dual Mode Robot Ready!");
}

void loop() {
  // Check if BT client connected
  if (!BT.hasClient()) {
    mode = 1; // Force line follower if no BT connected
  } else {
    // Button toggle only works when BT connected
    if (digitalRead(modeButton) == LOW) {
      mode = (mode == 1) ? 2 : 1;
      delay(400);
      Serial.print("Mode changed to: ");
      Serial.println(mode == 1 ? "Line Follow" : "Bluetooth Control");
    }

    // Mode switching via BT commands
    if (BT.available()) {
      char cmd = BT.read();
      if (cmd == '1') mode = 1;
      else if (cmd == '2') mode = 2;
    }
  }

  if (mode == 1) {
    lineFollow();
  } else {
    bluetoothControl();
  }
}

// ---------------- LINE FOLLOWER MODE ----------------
void lineFollow() {
  bool leftSensor = digitalRead(IRSensorLeft);
  bool rightSensor = digitalRead(IRSensorRight);

  Serial.print("Left: "); Serial.print(leftSensor);
  Serial.print(" | Right: "); Serial.println(rightSensor);

  if (leftSensor == LOW && rightSensor == LOW)
    moveForward();
  else if (leftSensor == LOW && rightSensor == HIGH)
    turnRight();
  else if (leftSensor == HIGH && rightSensor == LOW)
    turnLeft();
  else
    stopMotors();
}

// ---------------- BLUETOOTH CONTROL MODE ----------------
void bluetoothControl() {
  if (BT.available()) {
    char c = BT.read();
    Serial.println(c);

    switch (c) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;
    }
  }
}

// ---------------- MOTOR CONTROL FUNCTIONS ----------------
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, s);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, s);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, s);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, s);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, t);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, t);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, t);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, t);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
}
