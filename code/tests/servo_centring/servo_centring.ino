// Type a number to move the servo and find where the beam is level
#include <Servo.h>

Servo servo;

const int SERVO_PIN = 6;
const int SERVO_MIDDLE = 1500;
const int MAX_MOVE = 400;
const int STEP = 4;

int current = 0;
int wanted = 0;
int loops = 0;

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);
  servo.writeMicroseconds(SERVO_MIDDLE);
  servo.attach(SERVO_PIN);
  Serial.println("Type a number from -400 to 400 and press Enter");
}

void loop() {
  if (Serial.available() > 0) {
    String typed = Serial.readStringUntil('\n');
    typed.trim();
    if (typed.length() > 0) wanted = constrain(typed.toInt(), -MAX_MOVE, MAX_MOVE);
  }

  if (current < wanted) current = min(current + STEP, wanted);
  if (current > wanted) current = max(current - STEP, wanted);
  servo.writeMicroseconds(SERVO_MIDDLE + current);

  loops++;
  if (loops >= 50) {
    loops = 0;
    Serial.print("MOVE ");
    Serial.println(current);
  }
  delay(20);
}
