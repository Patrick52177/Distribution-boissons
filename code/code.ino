#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int boutonDroite = A0;
const int boutonGauche = A1; 
const int boutonRetour = A2;
const int boutonOk = A3;

const int jus = 10;
const int eau = 11;

const int trig = 12; 
const int echo = 13;
long duration;
int distance; 

String options[] = {"Jus", "Eau"};
String prixOptions[] = {"500 AR", "1000 AR", "1500 AR"};
int indexOption = 0; 
int indexPrix = 0;

enum Etat { MENU_BOISSON, MENU_PRIX, DISTRIBUTION, FIN };
Etat actuel = MENU_BOISSON;
bool attenteOK = true;

// Caractères personnalisés pour barre de progression
byte barrePleine[8] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111
};
byte barreVide[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};

void setup() {
  lcd.begin(16, 2);
  pinMode(boutonDroite, INPUT_PULLUP);
  pinMode(boutonGauche, INPUT_PULLUP);
  pinMode(boutonRetour, INPUT_PULLUP);
  pinMode(boutonOk, INPUT_PULLUP);
  pinMode(jus, OUTPUT);
  pinMode(eau, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  lcd.createChar(0, barrePleine);
  lcd.createChar(1, barreVide);

  afficherMenu();
}

void loop() {
  if (digitalRead(boutonDroite) == LOW) {
    if (actuel == MENU_BOISSON) {
      indexOption = (indexOption + 1) % 2;  
    } else if (actuel == MENU_PRIX) {
      indexPrix = (indexPrix + 1) % 3;
    }
    afficherMenu();
    delay(300);
  }

  if (digitalRead(boutonGauche) == LOW) {
    if (actuel == MENU_BOISSON) {
      indexOption = (indexOption - 1 + 2) % 2;  
    } else if (actuel == MENU_PRIX) {
      indexPrix = (indexPrix - 1 + 3) % 3;
    }
    afficherMenu();
    delay(300);
  }

  if (digitalRead(boutonOk) == LOW && attenteOK) {
    attenteOK = false;
    if (actuel == MENU_BOISSON) {
      actuel = MENU_PRIX;
      afficherMenu();
    } else if (actuel == MENU_PRIX) {
      lcd.clear();
      lcd.print("Choix: ");
      lcd.print(options[indexOption]);
      lcd.setCursor(0, 1);
      lcd.print("Prix: ");
      lcd.print(prixOptions[indexPrix]);
      delay(1500);

      lcd.clear();
      lcd.print("Placez le verre");
      delay(1500);

      distance = mesureDistance();
      if (distance < 10) {
        int duree = getTempsDistribution(indexPrix);
        distribuerBoisson(duree, options[indexOption], (indexOption == 0) ? jus : eau);
        actuel = FIN;
      } else {
        lcd.clear();
        lcd.print("Verre Manquant!");
        delay(2000);
        actuel = MENU_BOISSON;
      }
      afficherMenu();
    } else if (actuel == FIN) {
      actuel = MENU_BOISSON;
      afficherMenu();
    }
  }

  if (digitalRead(boutonOk) == HIGH) {
    attenteOK = true;
  }

  if (digitalRead(boutonRetour) == LOW) {
    if (actuel == MENU_PRIX) {
      actuel = MENU_BOISSON;
      afficherMenu();
      delay(300);
    } else if (actuel == FIN) {
      actuel = MENU_BOISSON;
      afficherMenu();
      delay(300);
    }
  }
}

void afficherMenu() {
  lcd.clear();
  if (actuel == MENU_BOISSON) {
    lcd.setCursor(0, 0);
    lcd.print(">");
    lcd.print(options[indexOption]);
    lcd.print("< ");
    lcd.print(prixOptions[indexPrix]);  // Affiche prix correspondant (simple ici)
    lcd.setCursor(0, 1);
    lcd.print("OK=Select  <- ->");
  } else if (actuel == MENU_PRIX) {
    lcd.setCursor(0, 0);
    lcd.print("Prix: ");
    lcd.print(prixOptions[indexPrix]);
    lcd.setCursor(0, 1);
    lcd.print("OK=Conf  <- ->  Back");
  } else if (actuel == FIN) {
    lcd.setCursor(0, 0);
    lcd.print("Boisson prête!");
    lcd.setCursor(0, 1);
    lcd.print("Merci 😊");
  }
}

// Distribution avec barre de progression animée
void distribuerBoisson(int duree, String nomBoisson, int pinBoisson) {
  digitalWrite(pinBoisson, HIGH);
  unsigned long startTime = millis();

  while (millis() - startTime < duree) {
    unsigned long elapsed = millis() - startTime;
    float progress = (float)elapsed / duree;

    int bars = progress * 16; // 16 caractères largeur écran
    if (bars > 16) bars = 16;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Distribution...");
    lcd.setCursor(0, 1);
    lcd.print(nomBoisson);
    lcd.print(" [");
    for (int i = 0; i < 16; i++) {
      if (i < bars)
        lcd.write(byte(0));  // barre pleine
      else
        lcd.write(byte(1));  // barre vide
    }
    lcd.print("]");
    delay(250);
  }

  digitalWrite(pinBoisson, LOW);
  lcd.clear();
  lcd.print("Terminee !");
  delay(1000);
}

int getTempsDistribution(int prixIndex) {
  switch (prixIndex) {
    case 0: return 4000;
    case 1: return 6000;
    case 2: return 9000;
    default: return 5000;
  }
}

int mesureDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  duration = pulseIn(echo, HIGH);
  return duration * 0.034 / 2;
}
