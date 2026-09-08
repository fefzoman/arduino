// D2 -> 220 Ohm -> 4N35 pin 1; 4N35 pin 2 -> GND.
const byte optoPin = 2;
const unsigned long pressMs = 15;
const unsigned long pauseMs = 21000;

void setup() {
  digitalWrite(optoPin, LOW);
  pinMode(optoPin, OUTPUT);
}

void loop() {
  digitalWrite(optoPin, HIGH);
  delay(pressMs);
  digitalWrite(optoPin, LOW);
  delay(pauseMs);
}
