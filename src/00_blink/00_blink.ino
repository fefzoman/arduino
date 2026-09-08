// Урок 00. Встроенный LED (светодиод), внешние детали не нужны.
const unsigned long blinkIntervalMs = 1000;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(blinkIntervalMs);
  digitalWrite(LED_BUILTIN, LOW);
  delay(blinkIntervalMs);
}
