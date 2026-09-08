const byte keyPin = A0;
const byte piezoPin = 8;
const unsigned int notes[] = {262, 294, 330, 349};

void setup() {
  Serial.begin(9600);
}

void loop() {
  int keyValue = analogRead(keyPin);
  Serial.println(keyValue);
  // Четыре диапазона для отдельных кнопок; уточните по своим показаниям.
  if (keyValue >= 1015) {
    tone(piezoPin, notes[0]);
  } else if (keyValue >= 990 && keyValue <= 1010) {
    tone(piezoPin, notes[1]);
  } else if (keyValue >= 480 && keyValue <= 540) {
    tone(piezoPin, notes[2]);
  } else if (keyValue >= 5 && keyValue <= 15) {
    tone(piezoPin, notes[3]);
  } else {
    noTone(piezoPin);
  }
  delay(10);
}
