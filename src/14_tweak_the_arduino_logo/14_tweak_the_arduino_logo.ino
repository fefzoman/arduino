// Протокол: один необработанный байт 0..255, скорость 9600 baud.
void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.write((byte)(analogRead(A0) / 4));
  delay(10);  // 100 значений в секунду, без переполнения канала 9600 baud.
}
