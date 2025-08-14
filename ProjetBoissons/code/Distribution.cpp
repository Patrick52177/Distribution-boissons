#include "Distribution.h"
#include <Arduino.h>
#include "Son.h"

void distribuerBoisson(int duree, String nomBoisson, int pinBoisson, LiquidCrystal &lcd, int buzzerPin) {
  digitalWrite(pinBoisson, HIGH);
  beepLong(buzzerPin);

  unsigned long startTime = millis();
  while (millis() - startTime < duree) {
    unsigned long elapsed = millis() - startTime;
    float progress = (float)elapsed / duree;

    int bars = progress * 16;
    if (bars > 16) bars = 16;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Distribution...");
    lcd.setCursor(0, 1);
    lcd.print(nomBoisson);
    lcd.print(" [");
    for (int i = 0; i < 16; i++) {
      lcd.write(i < bars ? byte(0) : byte(1));
    }
    lcd.print("]");
    delay(250);
  }

  digitalWrite(pinBoisson, LOW);
  beepFin(buzzerPin);
  lcd.clear();
  lcd.print("Terminee !");
  delay(1000);
}

int getTempsDistribution(int prixIndex) {
  switch(prixIndex) {
    case 0: return 3000;
    case 1: return 6000;
    case 2: return 9000;
    default: return 6000;
  }
}
