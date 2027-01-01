// Shows the ball position and how steady the readings are
#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int TRIG_PIN = 2;
const int ECHO_PIN = 3;

const int PIVOT_DISTANCE = 124;
const int MAX_DISTANCE = 300;
const int NO_READING = -999;

const int READINGS = 20;

int readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long echo = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (echo == 0) return NO_READING;
  long mm = echo * 343L / 2000L;
  if (mm > MAX_DISTANCE) return NO_READING;
  return (int)mm;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lcd.begin(16, 2);
}

void loop() {
  int lowest = 9999;
  int highest = -9999;
  int missed = 0;
  long total = 0;

  for (int i = 0; i < READINGS; i++) {
    int distance = readDistance();
    if (distance == NO_READING) {
      missed++;
    } else {
      int ball = PIVOT_DISTANCE - distance;
      total += ball;
      if (ball < lowest) lowest = ball;
      if (ball > highest) highest = ball;
    }
    delay(40);
  }

  int good = READINGS - missed;
  char line[17];

  if (good == 0) {
    snprintf(line, sizeof(line), "BALL   -- mm    ");
  } else {
    snprintf(line, sizeof(line), "BALL %+4d mm    ", (int)(total / good));
  }
  lcd.setCursor(0, 0);
  lcd.print(line);
  Serial.print(line);

  int jump = (good == 0) ? 0 : highest - lowest;
  snprintf(line, sizeof(line), "JUMP%4d MISS%3d ", jump, missed);
  lcd.setCursor(0, 1);
  lcd.print(line);
  Serial.println(line);
}
