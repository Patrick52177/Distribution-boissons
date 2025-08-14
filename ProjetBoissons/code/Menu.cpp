#include "Menu.h"

void afficherMenu(LiquidCrystal &lcd, int indexOption, int indexPrix, int actuel, String options[], String prixOptions[]) {
  lcd.clear();
  if (actuel == 0) { // MENU_BOISSON
    lcd.setCursor(0, 0);
    lcd.print(">");
    lcd.print(options[indexOption]);
    lcd.print("< ");
    lcd.print(prixOptions[indexPrix]);
    lcd.setCursor(0, 1);
    lcd.print("OK=Select  <- ->");
  } else if (actuel == 1) { // MENU_PRIX
    lcd.setCursor(0, 0);
    lcd.print("Prix: ");
    lcd.print(prixOptions[indexPrix]);
    lcd.setCursor(0, 1);
    lcd.print("OK=Conf  <- ->  Back");
  } else if (actuel == 3) { // FIN
    lcd.setCursor(0, 0);
    lcd.print("Boisson prête!");
    lcd.setCursor(0, 1);
    lcd.print("Merci 😊");
  }
}
