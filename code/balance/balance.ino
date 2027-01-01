#include <Servo.h>

Servo servo;

const int TRIG_PIN = 2;
const int ECHO_PIN = 3;
const int SERVO_PIN = 6;

// PID values
const float KP = 1.2;
const float KI = 0.3;
const float KD = 1.6;

const int TARGET = 60;  // mm
const int PIVOT_DISTANCE = 124;

const int SERVO_LEVEL = 1365;

// Limits so it doesn't jerk too hard
const int MAX_TILT = 150;
const int MAX_CHANGE = 25;
const int MAX_DRIFT_FIX = 60;
const int CLOSE_ENOUGH = 8;
const int NEARLY_STOPPED = 20;
const int BRING_BACK = 70;

const int BEAM_END = -100;
const unsigned long STEP_MS = 40;
const float STEP_S = STEP_MS / 1000.0;
const int NO_BALL = -999;

const int KEEP = 5;
int readings[KEEP];
float ball = 0;
float speed = 0;
float driftFix = 0;
float tilt = 0;
int goodCount = 0;
int missCount = 0;
int printCount = 0;
unsigned long lastStep = 0;

int readBall() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long echo = pulseIn(ECHO_PIN, HIGH, 5000UL);
  if (echo == 0) return NO_BALL;
  int position = PIVOT_DISTANCE - (int)(echo * 343L / 2000L);
  if (position < BEAM_END) return NO_BALL;
  return position;
}

// Bad echoes always read too far, so use the closest one
int closestReading() {
  int closest = readings[0];
  for (int i = 1; i < KEEP; i++) {
    if (readings[i] > closest) closest = readings[i];
  }
  return closest;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  servo.writeMicroseconds(SERVO_LEVEL);
  servo.attach(SERVO_PIN);
  delay(1000);
}

void loop() {
  if (millis() - lastStep < STEP_MS) return;
  lastStep = millis();

  // Read the ball
  int reading = readBall();
  if (reading == NO_BALL) {
    missCount++;
  } else {
    missCount = 0;
    for (int i = 0; i < KEEP - 1; i++) readings[i] = readings[i + 1];
    readings[KEEP - 1] = reading;
    if (goodCount < 10) goodCount++;
  }
  if (missCount > 8) goodCount = 0;

  float wantedTilt = 0;

  if (goodCount < 3) {
    // Lost the ball, tilt it back toward the sensor
    wantedTilt = BRING_BACK;
    speed = 0;
    driftFix = 0;
  } else if (goodCount < 10) {
    ball = closestReading();
    speed = 0;
  } else {
    float newBall = closestReading();
    float newSpeed = (newBall - ball) / STEP_S;
    speed = speed + 0.35 * (newSpeed - speed);
    ball = newBall;

    // PID
    float error = TARGET - ball;
    if (abs(error) <= CLOSE_ENOUGH) error = 0;
    float brake = speed;
    if (abs(speed) <= NEARLY_STOPPED) brake = 0;
    driftFix = constrain(driftFix + KI * error * STEP_S, -MAX_DRIFT_FIX, MAX_DRIFT_FIX);
    wantedTilt = KP * error + driftFix - KD * brake;
  }

  // Move the servo
  wantedTilt = constrain(wantedTilt, -MAX_TILT, MAX_TILT);
  tilt = tilt + constrain(wantedTilt - tilt, -MAX_CHANGE, MAX_CHANGE);
  servo.writeMicroseconds(SERVO_LEVEL + (int)tilt);

  printCount++;
  if (printCount >= 5) {
    printCount = 0;
    if (goodCount < 3) {
      Serial.print("NO BALL");
    } else {
      Serial.print("BALL ");
      Serial.print((int)ball);
    }
    Serial.print("   MOVE ");
    Serial.println((int)tilt);
  }
}
