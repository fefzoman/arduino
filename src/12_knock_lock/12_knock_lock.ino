#include <Servo.h>

Servo lockServo;
const byte piezoPin = A0;
const byte switchPin = 2;
const byte yellowLed = 3;
const byte greenLed = 4;
const byte redLed = 5;
const int quietKnock = 10;
const int loudKnock = 100;
const byte unlockedAngle = 10;
const byte lockedAngle = 90;
bool locked = false;
byte numberOfKnocks = 0;
bool previousButton = false;
unsigned long lastKnockAt = 0;

bool checkForKnock(int value) {
  return value > quietKnock && value < loudKnock;
}

void setup() {
  Serial.begin(9600);
  pinMode(switchPin, INPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  lockServo.attach(9);
  lockServo.write(unlockedAngle);
  digitalWrite(greenLed, HIGH);
  digitalWrite(redLed, LOW);
  Serial.println(F("Unlocked"));
}

void loop() {
  bool button = digitalRead(switchPin) == HIGH;
  if (!locked && button && !previousButton) {
    delay(30);
    if (digitalRead(switchPin) == HIGH) {
      numberOfKnocks = 0;  // Каждый новый цикл начинается с нуля.
      locked = true;
      digitalWrite(greenLed, LOW);
      digitalWrite(redLed, HIGH);
      lockServo.write(lockedAngle);
      Serial.println(F("Locked. Need 3 knocks."));
      delay(1000);  // Не считаем вибрацию при движении серво.
      lastKnockAt = millis();
    }
  }
  previousButton = button;
  if (!locked) return;

  int value = analogRead(piezoPin);
  if (value <= quietKnock || millis() - lastKnockAt < 250UL) return;

  // Берём пик короткого импульса, чтобы громкий удар не прошёл по его спаду.
  int peak = value;
  unsigned long sampleStartedAt = millis();
  while (millis() - sampleStartedAt < 20UL) {
    value = analogRead(piezoPin);
    if (value > peak) peak = value;
  }
  lastKnockAt = millis();
  Serial.print(F("Peak: "));
  Serial.println(peak);
  if (!checkForKnock(peak)) {
    Serial.println(F("Too loud"));
    return;
  }
  numberOfKnocks++;
  digitalWrite(yellowLed, HIGH);
  delay(50);
  digitalWrite(yellowLed, LOW);
  Serial.print(F("Knocks: "));
  Serial.println(numberOfKnocks);
  if (numberOfKnocks >= 3) {
    locked = false;
    lockServo.write(unlockedAngle);
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);
    Serial.println(F("Unlocked"));
  }
}
