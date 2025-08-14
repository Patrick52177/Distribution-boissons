#include "Bouton.h"
#include <Arduino.h>

void initBoutons(int pinDroite, int pinGauche, int pinRetour, int pinOk){
  pinMode(pinDroite, INPUT_PULLUP);
  pinMode(pinGauche, INPUT_PULLUP);
  pinMode(pinRetour, INPUT_PULLUP);
  pinMode(pinOk, INPUT_PULLUP);
}
