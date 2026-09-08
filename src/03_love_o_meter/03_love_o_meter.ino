// TMP36: +Vs -> 5V, Vout -> A0, GND -> GND.
const byte sensorPin = A0;
const float baselineTemp = 20.0;  // Установите температуру комнаты.
const float referenceVoltage = 5.0;

void setup() {
  Serial.begin(9600);
  for (byte pin = 2; pin <= 4; pin++) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (referenceVoltage / 1024.0);
  float temperature = (voltage - 0.5) * 100.0;

  Serial.print(F("ADC: "));
  Serial.print(sensorValue);
  Serial.print(F("  V: "));
  Serial.print(voltage, 3);
  Serial.print(F("  C: "));
  Serial.println(temperature, 1);

  // Каждый порог вычисляется заново, без сохранения старого состояния LED.
  digitalWrite(2, temperature >= baselineTemp + 2.0 ? HIGH : LOW);
  digitalWrite(3, temperature >= baselineTemp + 4.0 ? HIGH : LOW);
  digitalWrite(4, temperature >= baselineTemp + 6.0 ? HIGH : LOW);
  delay(100);
}
