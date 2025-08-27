#ifndef DISTRIBUTION_H
#define DISTRIBUTION_H

#include <LiquidCrystal.h>

void distribuerBoisson(int duree, String nomBoisson, int pinBoisson, LiquidCrystal &lcd, int buzzerPin);
int getTempsDistribution(int prixIndex);
void setRelay(int pin, bool on);
#endif
