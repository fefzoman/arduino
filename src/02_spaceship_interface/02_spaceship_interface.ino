// Кнопка: D2 -> 10 kOhm -> GND; нажатие соединяет D2 с 5V.
const byte switchPin = 2;
const byte greenLed = 3;
const byte redLed1 = 4;
const byte redLed2 = 5;

void setup() {
  pinMode(switchPin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed1, OUTPUT);
  pinMode(redLed2, OUTPUT);
}

void loop() {
  int switchState = digitalRead(switchPin);
  if (switchState == LOW) {
    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed1, LOW);
    digitalWrite(redLed2, LOW);
  } else {
    digitalWrite(greenLed, LOW);
    digitalWrite(redLed1, LOW);
    digitalWrite(redLed2, HIGH);
    delay(250);
    digitalWrite(redLed1, HIGH);
    digitalWrite(redLed2, LOW);
    delay(250);
  }
}
