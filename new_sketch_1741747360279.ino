#include "arduino_secrets.h"

#include <SoftwareSerial.h>
SoftwareSerial BT(2, 3); // RX, TX (HC-05 TX -> 2, HC-05 RX <- 3)

const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;
const int ENA = 9; // PWM
const int ENB = 10; // PWM

int speedLeft = 200;  // 0-255
int speedRight = 200; // sync them initially

void setup() {
  BT.begin(9600);
  Serial.begin(115200);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void loop() {
  if (BT.available()) {
    char c = BT.read();
    Serial.print("cmd: "); Serial.println(c);
    handleCmd(c);
  }
}

void handleCmd(char c) {
  if (c == 'F') forward();
  else if (c == 'B') backward();
  else if (c == 'L') turnLeft();
  else if (c == 'R') turnRight();
  else if (c == 'S') stopMotors();
  else if (c == '+') adjustSpeed(15);
  else if (c == '-') adjustSpeed(-15);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void turnLeft() {
  // spin right motor forward, left motor reverse (pivot)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH); // left motor backward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);  // right motor forward
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void turnRight() {
  // spin left motor forward, right motor reverse (pivot)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);  // left motor forward
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH); // right motor backward
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void adjustSpeed(int delta) {
  speedLeft = constrain(speedLeft + delta, 0, 255);
  speedRight = constrain(speedRight + delta, 0, 255);
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
  Serial.print("speed: "); Serial.print(speedLeft); Serial.println("/255");
}
