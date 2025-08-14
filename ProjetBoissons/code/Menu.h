#ifndef MENU_H
#define MENU_H

#include <LiquidCrystal.h>
#include "Distribution.h" // pour utiliser distribuerBoisson

void afficherMenu(LiquidCrystal &lcd, int indexOption, int indexPrix, int actuel, String options[], String prixOptions[]);

#endif
