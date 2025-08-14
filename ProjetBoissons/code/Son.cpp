#include "Son.h"
#include <Arduino.h>

void beepCourt(int pin) {
  tone(pin, 1000, 100);
  delay(150);
}
void beepLong(int pin) {
  tone(pin, 800, 500);
  delay(600);
}
void beepFin(int pin) {
  for (int i = 0; i < 3; i++) {
    tone(pin, 1500, 100);
    delay(150);
  }
}
