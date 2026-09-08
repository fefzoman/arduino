#include <CapacitiveSensor.h>

CapacitiveSensor capSensor(4, 2);  // Send (передача), receive (приём).
const byte ledPin = 12;
const long threshold = 1000;  // Подберите по показаниям без касания и с касанием.

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  capSensor.set_CS_Timeout_Millis(100);
  // Сохраняем исходную калибровку, чтобы долгое касание не стало новым нулём.
  capSensor.set_CS_AutocaL_Millis(0xFFFFFFFFUL);
}

void loop() {
  long value = capSensor.capacitiveSensor(30);
  Serial.println(value);
  if (value < 0) {
    digitalWrite(ledPin, LOW);
    Serial.println(F("Sensor error: check resistor and wiring"));
  } else {
    digitalWrite(ledPin, value > threshold ? HIGH : LOW);
  }
  delay(20);
}
