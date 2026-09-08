// RGB LED с общим катодом. На каждый анод отдельный резистор 220 Ohm.
const byte redLedPin = 11;
const byte greenLedPin = 9;
const byte blueLedPin = 10;
const byte redSensorPin = A0;
const byte greenSensorPin = A1;
const byte blueSensorPin = A2;

void setup() {
  Serial.begin(9600);
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(blueLedPin, OUTPUT);
}

void loop() {
  int red = analogRead(redSensorPin);
  delay(5);
  int green = analogRead(greenSensorPin);
  delay(5);
  int blue = analogRead(blueSensorPin);

  analogWrite(redLedPin, red / 4);
  analogWrite(greenLedPin, green / 4);
  analogWrite(blueLedPin, blue / 4);
  Serial.print(F("R: "));
  Serial.print(red);
  Serial.print(F("  G: "));
  Serial.print(green);
  Serial.print(F("  B: "));
  Serial.println(blue);
  delay(40);
}
