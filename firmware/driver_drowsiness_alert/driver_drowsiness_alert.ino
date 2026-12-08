/*
 * Design and Development of an Arduino-Based Driver Drowsiness Alert System
 * Projet de fin d'année - 3e année
 * Auteur : Eng. Hamda Abdi
 *
 * Principe :
 *   Un capteur IR de clignement (monté sur lunettes) indique si l'oeil est
 *   ouvert ou fermé. Si l'oeil reste fermé trop longtemps :
 *     - Niveau 1 (>= WARNING_MS) : LED + bips intermittents
 *     - Niveau 2 (>= ALARM_MS)   : buzzer continu + vibreur, maintenu jusqu'à
 *                                  appui sur le bouton d'acquittement.
 *   Code non bloquant (millis()).
 */

// ---------------- Broches ----------------
const uint8_t SENSOR_PIN  = 2;  // sortie numérique du capteur IR
const uint8_t BUTTON_PIN  = 3;  // bouton d'acquittement (vers GND)
const uint8_t LED_PIN     = 7;
const uint8_t BUZZER_PIN  = 8;  // buzzer actif
const uint8_t VIBRATOR_PIN = 9; // via transistor NPN

// ---------------- Réglages ----------------
// Niveau logique du capteur quand l'oeil est FERMÉ (à vérifier selon le module)
const uint8_t EYE_CLOSED_LEVEL = HIGH;

const unsigned long DEBOUNCE_MS   = 30;    // filtrage du capteur
const unsigned long WARNING_MS    = 1500;  // fermeture -> avertissement
const unsigned long ALARM_MS      = 3000;  // fermeture -> alarme
const unsigned long BEEP_PERIOD_MS = 300;  // période des bips du niveau 1

// ---------------- États ----------------
enum AlertLevel { NORMAL, WARNING, ALARM };

AlertLevel level = NORMAL;
bool eyeClosed = false;            // état filtré
bool lastRawClosed = false;
unsigned long lastRawChange = 0;
unsigned long closedSince = 0;
unsigned long blinkCount = 0;

void setOutputs(bool led, bool buzzer, bool vibrator) {
  digitalWrite(LED_PIN, led);
  digitalWrite(BUZZER_PIN, buzzer);
  digitalWrite(VIBRATOR_PIN, vibrator);
}

void setLevel(AlertLevel newLevel) {
  if (newLevel == level) return;
  level = newLevel;
  switch (level) {
    case NORMAL:  Serial.println(F("[ETAT] Normal"));                      break;
    case WARNING: Serial.println(F("[ETAT] Avertissement : yeux fermes"));  break;
    case ALARM:   Serial.println(F("[ETAT] ALARME : somnolence detectee")); break;
  }
}

void updateEyeState(unsigned long now) {
  bool rawClosed = (digitalRead(SENSOR_PIN) == EYE_CLOSED_LEVEL);
  if (rawClosed != lastRawClosed) {
    lastRawClosed = rawClosed;
    lastRawChange = now;
  }
  if (now - lastRawChange >= DEBOUNCE_MS && rawClosed != eyeClosed) {
    eyeClosed = rawClosed;
    if (eyeClosed) {
      closedSince = now;
    } else {
      unsigned long duration = now - closedSince;
      if (duration < WARNING_MS) blinkCount++;
      Serial.print(F("Oeil ouvert apres "));
      Serial.print(duration);
      Serial.print(F(" ms | clignements : "));
      Serial.println(blinkCount);
    }
  }
}

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATOR_PIN, OUTPUT);
  setOutputs(LOW, LOW, LOW);

  Serial.begin(9600);
  Serial.println(F("Driver Drowsiness Alert System - demarrage"));

  // Petit test des sorties au démarrage
  setOutputs(HIGH, HIGH, HIGH);
  delay(200);
  setOutputs(LOW, LOW, LOW);
}

void loop() {
  unsigned long now = millis();
  updateEyeState(now);

  unsigned long closedFor = eyeClosed ? (now - closedSince) : 0;
  bool ackPressed = (digitalRead(BUTTON_PIN) == LOW);

  // --- Machine d'états ---
  if (level == ALARM) {
    // L'alarme est maintenue jusqu'à acquittement, yeux ouverts
    if (ackPressed && !eyeClosed) setLevel(NORMAL);
  } else if (closedFor >= ALARM_MS) {
    setLevel(ALARM);
  } else if (closedFor >= WARNING_MS) {
    setLevel(WARNING);
  } else {
    setLevel(NORMAL);
  }

  // --- Sorties ---
  switch (level) {
    case NORMAL:
      setOutputs(LOW, LOW, LOW);
      break;
    case WARNING: {
      bool beepOn = ((now / BEEP_PERIOD_MS) % 2) == 0;
      setOutputs(HIGH, beepOn, LOW);
      break;
    }
    case ALARM:
      setOutputs(HIGH, HIGH, HIGH);
      break;
  }
}
