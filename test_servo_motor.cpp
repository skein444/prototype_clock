#include <Servo.h>

Servo myServo;
const int SERVO_PIN = 9;

void setup() {
  myServo.attach(SERVO_PIN);
}

void loop() {
  myServo.write(90);   // ここを目的の角度に変更（例: 0, 45, 90, 180など）
  delay(1000);

  myServo.write(180);   // ここを目的の角度に変更（例: 0, 45, 90, 180など）
  delay(1000);
}
