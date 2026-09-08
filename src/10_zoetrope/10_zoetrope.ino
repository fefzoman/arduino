const byte controlPin1 = 2;  // К L293D, вывод 7.
const byte controlPin2 = 3;  // К L293D, вывод 2.
const byte enablePin = 9;   // К L293D, вывод 1.
const byte directionPin = 4;
const byte onOffPin = 5;
const byte potPin = A0;
const unsigned long debounceMs = 30;

int rawOnOff = LOW;
int stableOnOff = LOW;
int rawDirection = LOW;
int stableDirection = LOW;
unsigned long onOffChangedAt = 0;
unsigned long directionChangedAt = 0;
bool motorEnabled = false;
bool motorDirection = true;

void setup() {
  digitalWrite(enablePin, LOW);
  pinMode(enablePin, OUTPUT);
  pinMode(controlPin1, OUTPUT);
  pinMode(controlPin2, OUTPUT);
  pinMode(directionPin, INPUT);
  pinMode(onOffPin, INPUT);
  rawOnOff = stableOnOff = digitalRead(onOffPin);
  rawDirection = stableDirection = digitalRead(directionPin);
}

void loop() {
  unsigned long now = millis();
  int onOffReading = digitalRead(onOffPin);
  int directionReading = digitalRead(directionPin);
  if (onOffReading != rawOnOff) {
    rawOnOff = onOffReading;
    onOffChangedAt = now;
  }
  if (directionReading != rawDirection) {
    rawDirection = directionReading;
    directionChangedAt = now;
  }
  if (rawOnOff != stableOnOff && now - onOffChangedAt >= debounceMs) {
    stableOnOff = rawOnOff;
    if (stableOnOff == HIGH) motorEnabled = !motorEnabled;
  }
  if (rawDirection != stableDirection && now - directionChangedAt >= debounceMs) {
    stableDirection = rawDirection;
    if (stableDirection == HIGH && !motorEnabled) {
      // Направление меняется только после отключения двигателя кнопкой.
      motorDirection = !motorDirection;
    }
  }
  digitalWrite(controlPin1, motorDirection ? HIGH : LOW);
  digitalWrite(controlPin2, motorDirection ? LOW : HIGH);
  int speed = analogRead(potPin) / 4;
  analogWrite(enablePin, motorEnabled ? speed : 0);
}
