#include <Servo.h>

Servo pointerServo;
const byte potPin = A0;
const byte servoPin = 9;
// Начальный диапазон ограничен, чтобы не упираться в механические края.
const int minAngle = 10;
const int maxAngle = 170;

void setup() {
  Serial.begin(9600);
  pointerServo.attach(servoPin);
}

void loop() {
  int potValue = analogRead(potPin);
  int angle = map(potValue, 0, 1023, minAngle, maxAngle);
  pointerServo.write(angle);
  Serial.print(F("ADC: "));
  Serial.print(potValue);
  Serial.print(F("  angle: "));
  Serial.println(angle);
  delay(20);
}
