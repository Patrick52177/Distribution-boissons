#include <LiquidCrystal.h>

// Déclaration des broches utilisées par le LCD : RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int boutonDroite = A0;
const int boutonGauche = A1; 
const int boutonRetour = A2;
const int boutonOk = A3;

const int jus = 10;
const int eau = 11;

const int trig = 12 ; 
const int echo = 13 ;
long duration ;
int distance ; 

String options[] = {"Jus","eau"};
String prixOptions[]= {"500 AR", "1000 Ar" ,"1500 Ar"};
int indexOption = 0 ; 
int indexPrix = 0;

enum Etat { MENU_BOISSON, MENU_PRIX, DISTRIBUTION };
Etat actuel = MENU_BOISSON;
bool attenteOK = true ;


void setup() {
  lcd.begin(16, 2); // Initialisation d’un écran 16 colonnes, 2 lignes
  pinMode(boutonDroite, INPUT_PULLUP);
  pinMode(boutonGauche, INPUT_PULLUP);
  pinMode(boutonRetour, INPUT_PULLUP);
  pinMode(boutonOk, INPUT_PULLUP);
  pinMode(jus , OUTPUT);
  pinMode(eau , OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
 afficherMenu();
}
void loop() {
  if (digitalRead(boutonDroite) == LOW)
  {
    if(actuel == MENU_BOISSON){
    indexOption = (indexOption + 1
   ) % 2;  
  } else if(actuel == MENU_PRIX)
   {
    indexPrix = (indexPrix + 1) % 3;
   }
      
   afficherMenu(); 
   delay(300);
  }
    if (digitalRead(boutonGauche) == LOW)
  {
    if(actuel == MENU_BOISSON){
    indexOption = (indexOption - 1 + 2
   ) % 2;  
   }else if(actuel == MENU_PRIX)
   {
    indexPrix = (indexPrix - 1 + 3) % 3;
   }
      
   
   afficherMenu(); 
   delay(300);
  }
  
  if (digitalRead(boutonOk) == LOW
  && attenteOK)
  { attenteOK = false;
  if (actuel == MENU_BOISSON) 
  {
    actuel = MENU_PRIX;
  }else if(actuel == MENU_PRIX)
  {
     lcd.clear();
    lcd.print("Vous avez choisi :");
    lcd.print(options[indexOption]+" avec "+options[indexOption]);
    lcd.setCursor(0 , 1);
    lcd.print("placez le verre");
    delay(1500);
    distance = mesureDistance();
  if (distance < 10){
        lcd.clear();
    lcd.print("Distribution ");
    lcd.setCursor(0,1);
    lcd.print(options[indexOption]);
    int duree =  getTempsDistribution(indexPrix);

     if (indexOption == 0)
    {
      digitalWrite(eau, HIGH);
      delay(duree);
      digitalWrite(eau, LOW);
    }  
      else
      {
       digitalWrite(jus, HIGH);
      delay(duree);
      digitalWrite(jus, LOW);
      }
  }
  else{
    lcd.clear();
    lcd.print("Verre Manquant! ");
    delay(2000);
  }
  }
  
    //Selon le Choix
   
   afficherMenu();
  }
  if (digitalRead(boutonOk) == HIGH)
  {
    attenteOK= true ;  
  }
 if (digitalRead(boutonRetour) == LOW)
  {
   if(actuel == MENU_PRIX){
    actuel = MENU_BOISSON;
     afficherMenu();
  delay(300);
   }
 
  } 

}
void afficherMenu()
 {
  lcd.clear();
  if (actuel == MENU_BOISSON)
  {
  lcd.print("Selection :");
  lcd.setCursor(0, 1); // Ligne 2
  lcd.print("> " +options[indexOption]);
 }else if(actuel == MENU_PRIX)
 {
  lcd.print("Selection :");
  lcd.setCursor(0, 1); // Ligne 2
  lcd.print("> " +prixOptions[indexPrix]);
 }
 }
 int getTempsDistribution(int prixIndex)
 {
  switch(prixIndex)
  {
    case 0: return 2000;
    case 1: return 3000;
    case 2: return 5000;
    default : return 3000;
  }
 }

int mesureDistance()
 {
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  duration = pulseIn(echo,HIGH);

  return  duration * 0.034 / 2;
 }
