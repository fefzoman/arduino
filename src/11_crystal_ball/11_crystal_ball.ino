#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, E, D4, D5, D6, D7.
const byte tiltPin = 6;
int rawTilt;
int stableTilt;
unsigned long changedAt = 0;
bool seeded = false;

void showReply() {
  lcd.clear();
  lcd.print(F("The ball says:"));
  lcd.setCursor(0, 1);
  switch (random(8)) {
    case 0: lcd.print(F("Yes")); break;
    case 1: lcd.print(F("Most likely")); break;
    case 2: lcd.print(F("Certainly")); break;
    case 3: lcd.print(F("Outlook good")); break;
    case 4: lcd.print(F("Unsure")); break;
    case 5: lcd.print(F("Ask again")); break;
    case 6: lcd.print(F("Doubtful")); break;
    case 7: lcd.print(F("No")); break;
  }
}

void setup() {
  pinMode(tiltPin, INPUT);
  rawTilt = stableTilt = digitalRead(tiltPin);
  lcd.begin(16, 2);
  lcd.print(F("Ask the"));
  lcd.setCursor(0, 1);
  lcd.print(F("Crystal Ball!"));
}

void loop() {
  unsigned long now = millis();
  int reading = digitalRead(tiltPin);
  if (reading != rawTilt) {
    rawTilt = reading;
    changedAt = now;
  }
  if (rawTilt != stableTilt && now - changedAt >= 50UL) {
    stableTilt = rawTilt;
    if (stableTilt == LOW) {
      if (!seeded) {
        randomSeed(micros());  // Время первого действия пользователя.
        seeded = true;
      }
      showReply();
    }
  }
}
