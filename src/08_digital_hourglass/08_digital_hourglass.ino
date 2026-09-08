const byte tiltPin = 8;
const byte firstLedPin = 2;
const byte ledCount = 6;
const unsigned long intervalMs = 600000UL;  // 10 минут; для проверки — 1000UL.
const unsigned long debounceMs = 50;
byte litCount = 0;
int rawTilt;
int stableTilt;
unsigned long changedAt = 0;
unsigned long previousTime = 0;

void setup() {
  pinMode(tiltPin, INPUT);
  for (byte i = 0; i < ledCount; i++) {
    pinMode(firstLedPin + i, OUTPUT);
    digitalWrite(firstLedPin + i, LOW);
  }
  rawTilt = stableTilt = digitalRead(tiltPin);
  previousTime = millis();
}

void loop() {
  unsigned long now = millis();
  int reading = digitalRead(tiltPin);
  if (reading != rawTilt) {
    rawTilt = reading;
    changedAt = now;
  }
  if (rawTilt != stableTilt && now - changedAt >= debounceMs) {
    stableTilt = rawTilt;
    for (byte i = 0; i < ledCount; i++) digitalWrite(firstLedPin + i, LOW);
    litCount = 0;
    previousTime = now;
  }
  // После шестого LED прекращаем счёт, не затрагивая D8 и следующие выводы.
  if (litCount < ledCount && now - previousTime >= intervalMs) {
    digitalWrite(firstLedPin + litCount, HIGH);
    litCount++;
    previousTime = now;
  }
}
