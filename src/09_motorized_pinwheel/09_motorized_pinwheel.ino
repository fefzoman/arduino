// D9 управляет затвором IRF520 через 220 Ohm, а не питает двигатель.
// Затвор -> 10 kOhm -> GND; кнопка D2 имеет отдельный pull-down 10 kOhm.
const byte switchPin = 2;
const byte motorPin = 9;

void setup() {
  digitalWrite(motorPin, LOW);
  pinMode(motorPin, OUTPUT);
  pinMode(switchPin, INPUT);
}

void loop() {
  digitalWrite(motorPin, digitalRead(switchPin));
}
