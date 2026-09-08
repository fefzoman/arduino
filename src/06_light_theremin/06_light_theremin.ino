const byte sensorPin = A0;
const byte piezoPin = 8;
int sensorLow = 1023;
int sensorHigh = 0;
bool calibrated = false;

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  unsigned long startedAt = millis();
  while (millis() - startedAt < 5000UL) {
    int reading = analogRead(sensorPin);
    if (reading < sensorLow) sensorLow = reading;
    if (reading > sensorHigh) sensorHigh = reading;
  }
  calibrated = sensorHigh - sensorLow >= 10;
  digitalWrite(LED_BUILTIN, LOW);
  Serial.print(F("Min: "));
  Serial.print(sensorLow);
  Serial.print(F("  Max: "));
  Serial.println(sensorHigh);
  if (!calibrated) Serial.println(F("Calibration failed. Change light and press RESET."));
}

void loop() {
  if (!calibrated) {
    noTone(piezoPin);
    return;
  }
  int value = constrain(analogRead(sensorPin), sensorLow, sensorHigh);
  int pitch = map(value, sensorLow, sensorHigh, 50, 4000);
  tone(piezoPin, pitch, 20);
  delay(10);
}
