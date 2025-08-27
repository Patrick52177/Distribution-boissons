#include <LiquidCrystal.h>
#include "Menu.h"
#include "Bouton.h"
#include "Distribution.h"
#include "Ultrason.h"
#include "Son.h"

// Initialisation LCD
LiquidCrystal lcd(7,6,5,4,3,2);

// Broches
const int boutonDroite=A0, boutonGauche=A1, boutonRetour=A2, boutonOk=A3;
const int jus=10, eau=11;
const int trig=12, echo=13;
const int buzzerPin=9;


// Options
String options[]={"Jus","Eau"};
String prixOptions[]={"500 AR","1000 AR","1500 AR"};
int indexOption=0, indexPrix=0;

// États
enum Etat { MENU_BOISSON, MENU_PRIX, DISTRIBUTION, FIN };
Etat actuel = MENU_BOISSON;

// Gestion bouton OK
bool attenteOK = true;

//Caractère pérsonnalisé pour barre de progression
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
  lcd.begin(16,2);
  
  // Initialisation boutons
  initBoutons(boutonDroite,boutonGauche,boutonRetour,boutonOk);

  // Pins sortie
  pinMode(jus, OUTPUT);
  pinMode(eau, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzerPin, OUTPUT);

  //initialiser relay à OFF
  setRelay(jus, false);
  setRelay(eau, false);
  // Caractères personnalisés barre de progression
  lcd.createChar(0, barrePleine);
  lcd.createChar(1,  barreVide);

  afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
}

void loop() {
  // Navigation droite
  if(digitalRead(boutonDroite)==LOW){
    if(actuel==MENU_BOISSON) indexOption=(indexOption+1)%2;
    else if(actuel==MENU_PRIX) indexPrix=(indexPrix+1)%3;
    afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
    delay(300);
  }

  // Navigation gauche
  if(digitalRead(boutonGauche)==LOW){
    if(actuel==MENU_BOISSON) indexOption=(indexOption-1+2)%2;
    else if(actuel==MENU_PRIX) indexPrix=(indexPrix-1+3)%3;
    afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
    delay(300);
  }

  // Bouton OK
  if(digitalRead(boutonOk)==LOW && attenteOK){
    attenteOK=false;
    beepCourt(buzzerPin);

    if(actuel==MENU_BOISSON){
      actuel = MENU_PRIX;
      afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
    }
    else if(actuel==MENU_PRIX){
      lcd.clear();
      lcd.print("Choix: ");
      lcd.print(options[indexOption]);
      lcd.setCursor(0,1);
      lcd.print("Prix: ");
      lcd.print(prixOptions[indexPrix]);
      delay(1500);

      lcd.clear();
      lcd.print("Placez le verre");
      delay(1500);

      int distance = mesureDistance(trig, echo);
      if(distance<10){
        int duree = getTempsDistribution(indexPrix);
        distribuerBoisson(duree, options[indexOption], (indexOption==0)? jus:eau, lcd, buzzerPin);
        actuel = FIN;
      } else {
        lcd.clear();
        lcd.print("Verre Manquant!");
        delay(2000);
        actuel = MENU_BOISSON;
      }
      afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
    }
    else if(actuel==FIN){
      actuel = MENU_BOISSON;
      afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
    }
  }

  if(digitalRead(boutonOk)==HIGH) attenteOK=true;

  // Bouton Retour
  if(digitalRead(boutonRetour)==LOW){
    if(actuel==MENU_PRIX || actuel==FIN){
      actuel = MENU_BOISSON;
      afficherMenu(lcd,indexOption,indexPrix,actuel,options,prixOptions);
      delay(300);
    }
  }
}
