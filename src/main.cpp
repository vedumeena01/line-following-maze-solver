/**
 * Autonomous Line-Following & Maze-Solving Robot
 * Author: Vedprakash Meena
 * Tech: C++, Arduino/ESP32, PID Control, Left-Hand Rule Maze Algorithm
 */

#include <Arduino.h>

// Motor Driver Pins (L298N / TB6612FNG)
const int ENA = 5;  // Left Motor PWM
const int IN1 = 6;  // Left Motor Forward
const int IN2 = 7;  // Left Motor Reverse
const int IN3 = 8;  // Right Motor Forward
const int IN4 = 9;  // Right Motor Reverse
const int ENB = 10; // Right Motor PWM

// 5-Channel IR Sensor Pins
const int SENSOR_PINS[5] = {A0, A1, A2, A3, A4};
int sensorValues[5] = {0, 0, 0, 0, 0};

// PID Controller Constants
float Kp = 25.0;
float Ki = 0.0;
float Kd = 15.0;

int P = 0, I = 0, D = 0, PID_Value = 0;
int error = 0, previousError = 0;
const int BASE_SPEED = 140;
const int MAX_SPEED = 220;

// Maze Path Memory
char path[100];
int pathLength = 0;
bool mazeSolved = false;

// Function Prototypes
void readSensors();
void calculatePID();
void motorControl(int leftSpeed, int rightSpeed);
void solveMazeLHR();
void simplifyPath();

void setup() {
  Serial.begin(9600);
  
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  for (int i = 0; i < 5; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
  }

  Serial.println("[SYSTEM READY] PID Maze Solver Initialized.");
}

void loop() {
  readSensors();

  // Check for End of Maze (All sensors active)
  if (sensorValues[0] && sensorValues[1] && sensorValues[2] && sensorValues[3] && sensorValues[4]) {
    motorControl(0, 0);
    Serial.println("[MAZE COMPLETE] Destination Reached!");
    simplifyPath();
    while (1); // Halt
  }

  // Normal PID Line Tracking
  calculatePID();
  int leftMotorSpeed = BASE_SPEED + PID_Value;
  int rightMotorSpeed = BASE_SPEED - PID_Value;

  leftMotorSpeed = constrain(leftMotorSpeed, 0, MAX_SPEED);
  rightMotorSpeed = constrain(rightMotorSpeed, 0, MAX_SPEED);

  motorControl(leftMotorSpeed, rightMotorSpeed);
}

void readSensors() {
  // Read Digital Thresholded Sensors (1 = Line/Black, 0 = White)
  for (int i = 0; i < 5; i++) {
    sensorValues[i] = digitalRead(SENSOR_PINS[i]);
  }

  // Determine Weighted Error (-2 to +2)
  if (sensorValues[0] == 1) error = -2;
  else if (sensorValues[1] == 1) error = -1;
  else if (sensorValues[2] == 1) error = 0;
  else if (sensorValues[3] == 1) error = 1;
  else if (sensorValues[4] == 1) error = 2;
}

void calculatePID() {
  P = error;
  I = I + error;
  D = error - previousError;
  PID_Value = (Kp * P) + (Ki * I) + (Kd * D);
  previousError = error;
}

void motorControl(int leftSpeed, int rightSpeed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, leftSpeed);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, rightSpeed);
}

void simplifyPath() {
  if (pathLength < 3 || path[pathLength - 2] != 'B') return;

  int totalAngle = 0;
  for (int i = 1; i <= 3; i++) {
    switch (path[pathLength - i]) {
      case 'R': totalAngle += 90; break;
      case 'L': totalAngle += 270; break;
      case 'B': totalAngle += 180; break;
    }
  }
  totalAngle = totalAngle % 360;

  switch (totalAngle) {
    case 0: path[pathLength - 3] = 'S'; break;
    case 90: path[pathLength - 3] = 'R'; break;
    case 180: path[pathLength - 3] = 'B'; break;
    case 270: path[pathLength - 3] = 'L'; break;
  }
  pathLength -= 2;
}
