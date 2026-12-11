// =====================================================================
//  Main robotique - 5 doigts a tendons (phase 1 du bras robotique)
//  ESP32 + 5 servos + 5 potentiometres - version ESP32Servo (Wokwi)
//  Commandes (moniteur serie) : m o f p v r + -
// =====================================================================
#include <ESP32Servo.h>

// ================== CONFIGURATION ==================
const int NB_DOIGTS = 5;
const int PIN_SERVO[NB_DOIGTS] = {13, 14, 25, 26, 27};
const int PIN_POT[NB_DOIGTS]   = {32, 33, 34, 35, 36};   // ADC1 uniquement

// Calibration : angle servo pour 0 % (tendu) et 100 % (plie)
int angleOuvert[NB_DOIGTS] = {  0,   0,   0,   0,   0};
int angleFerme[NB_DOIGTS]  = {150, 180, 180, 180, 170};

// Servos diymore 15 kg : 500-2500 us pour 180 degres
const int US_MIN = 500;
const int US_MAX = 2500;

// Mouvement fluide
const unsigned long PERIODE_MS = 20;  // mise a jour toutes les 20 ms (50 Hz)
float vitesse = 2.0;                  // % par pas -> 100 % en 1 seconde

// ================== GESTES (en %) ==================
//                                  Pouce Index Majeur Annul. Auric.
const int MAIN_OUVERTE[NB_DOIGTS] = {   0,    0,     0,     0,     0};
const int POING[NB_DOIGTS]        = { 100,  100,   100,   100,   100};
const int POINTER[NB_DOIGTS]      = { 100,    0,   100,   100,   100};
const int PAIX[NB_DOIGTS]         = { 100,    0,     0,   100,   100};
const int ROCK[NB_DOIGTS]         = { 100,    0,   100,   100,     0};

// ================== ETAT ==================
Servo doigts[NB_DOIGTS];
float position[NB_DOIGTS];   // ou est le doigt (%)
int   cible[NB_DOIGTS];      // ou il doit aller (%)
bool  modeManuel = true;
unsigned long dernierPas = 0;

// ================== COUCHE MATERIEL ==================
// Seule fonction qui parle aux servos (a remplacer pour le PCA9685, voir en bas)
void ecrireServo(int n, float pourcent) {
  float angle = angleOuvert[n] + (angleFerme[n] - angleOuvert[n]) * pourcent / 100.0;
  doigts[n].write((int)angle);
}

// ================== LOGIQUE DE LA MAIN ==================
void setFinger(int n, int pourcent) {
  cible[n] = constrain(pourcent, 0, 100);
}

void geste(const int positions[NB_DOIGTS], const char* nom) {
  for (int n = 0; n < NB_DOIGTS; n++) setFinger(n, positions[n]);
  Serial.print("Geste : ");
  Serial.println(nom);
}

// Fait avancer chaque doigt d'un pas vers sa cible
void mettreAJourDoigts() {
  for (int n = 0; n < NB_DOIGTS; n++) {
    float ecart = cible[n] - position[n];
    if (fabs(ecart) <= vitesse) {
      position[n] = cible[n];
    } else {
      position[n] += (ecart > 0) ? vitesse : -vitesse;
    }
    ecrireServo(n, position[n]);
  }
}

void lirePotentiometres() {
  for (int n = 0; n < NB_DOIGTS; n++) {
    int valeur = analogRead(PIN_POT[n]);            // 0 a 4095
    setFinger(n, map(valeur, 0, 4095, 0, 100));
  }
}

void afficherAide() {
  Serial.println("--- Commandes ---");
  Serial.println("m : manuel   o : ouverte   f : poing");
  Serial.println("p : pointer  v : paix      r : rock");
  Serial.println("+ / - : vitesse");
}

void lireClavier() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'm': modeManuel = true;  Serial.println("Mode manuel"); break;
    case 'o': modeManuel = false; geste(MAIN_OUVERTE, "main ouverte"); break;
    case 'f': modeManuel = false; geste(POING, "poing"); break;
    case 'p': modeManuel = false; geste(POINTER, "pointer"); break;
    case 'v': modeManuel = false; geste(PAIX, "paix"); break;
    case 'r': modeManuel = false; geste(ROCK, "rock"); break;
    case '+': vitesse = min(vitesse + 0.5f, 10.0f);
              Serial.print("Vitesse : "); Serial.println(vitesse); break;
    case '-': vitesse = max(vitesse - 0.5f, 0.5f);
              Serial.print("Vitesse : "); Serial.println(vitesse); break;
    case '\n': case '\r': break;
    default: afficherAide(); break;
  }
}

// ================== PROGRAMME ==================
void setup() {
  Serial.begin(115200);
  for (int n = 0; n < NB_DOIGTS; n++) {
    doigts[n].setPeriodHertz(50);
    doigts[n].attach(PIN_SERVO[n], US_MIN, US_MAX);
    position[n] = 0;
    cible[n] = 0;
    ecrireServo(n, 0);
  }
  afficherAide();
}

void loop() {
  lireClavier();

  if (millis() - dernierPas >= PERIODE_MS) {
    dernierPas += PERIODE_MS;
    if (modeManuel) lirePotentiometres();
    mettreAJourDoigts();
  }
}

/* =====================================================================
   VERSION PCA9685 (materiel reel) - seuls ces elements changent :

   1) Remplacer  #include <ESP32Servo.h>  par :
        #include <Wire.h>
        #include <Adafruit_PWMServoDriver.h>
        Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

   2) Supprimer  Servo doigts[NB_DOIGTS];  et  PIN_SERVO[]

   3) Remplacer ecrireServo() par :
        void ecrireServo(int n, float pourcent) {
          float angle = angleOuvert[n] + (angleFerme[n] - angleOuvert[n]) * pourcent / 100.0;
          int us = US_MIN + (int)(angle / 180.0 * (US_MAX - US_MIN));
          pca.writeMicroseconds(n, us);          // canal n = doigt n
        }

   4) Dans setup(), remplacer setPeriodHertz/attach par (une seule fois, avant la boucle) :
        Wire.begin(21, 22);
        pca.begin();
        pca.setOscillatorFrequency(27000000);
        pca.setPWMFreq(50);
   ===================================================================== */
