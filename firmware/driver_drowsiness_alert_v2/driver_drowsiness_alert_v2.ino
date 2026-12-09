/*
 * Driver Drowsiness Alert System - VERSION 2 (avancée)
 * Projet de fin d'année - 3e année - Eng. Hamda Abdi
 *
 * Carte : Arduino MEGA 2560 (3 ports série matériels nécessaires)
 *
 * Nouveautés par rapport à la v1 :
 *   - Fusion de deux sources : capteur IR sur lunettes + IA par caméra
 *     (Raspberry Pi / PC qui envoie l'état des yeux, bâillements, tête).
 *   - 3 niveaux d'alerte + ARRÊT SÉCURISÉ du véhicule après 5 s :
 *       >= 1,5 s : avertissement (LED + bips)
 *       >= 3 s   : alarme (buzzer + vibreur + feux de détresse)
 *       >= 5 s   : arrêt sécurisé (décélération progressive du moteur,
 *                  feux de détresse, SMS d'urgence avec position GPS)
 *   - Score de fatigue (bâillements, PERCLOS, avertissements répétés) :
 *     conseille une pause et rend le système plus sensible.
 *   - Écran LCD 16x2 I2C, détection de perte du module IA (repli sur IR).
 *
 * IMPORTANT : l'arrêt du véhicule est démontré sur une MAQUETTE (voiture
 * miniature à moteurs DC). Sur une vraie voiture, on ne coupe jamais le
 * moteur/freins soi-même : voir docs/ameliorations.md.
 */

// ===================== Options (1 = activé) =====================
#define USE_IR   1   // capteur IR clignement sur lunettes
#define USE_AI   1   // module IA caméra via USB (Serial)
#define USE_LCD  1   // écran LCD I2C (bibliothèque LiquidCrystal_I2C)
#define USE_GSM  1   // module SIM800L (SMS d'urgence) sur Serial2
#define USE_GPS  1   // module GPS NEO-6M sur Serial3

#if (USE_GSM || USE_GPS) && !defined(HAVE_HWSERIAL3)
#error "GSM/GPS utilisent Serial2/Serial3 : choisir la carte Arduino Mega 2560"
#endif

#if USE_LCD
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);   // adresse 0x27 (ou 0x3F selon module)
#endif

// ===================== Broches =====================
const uint8_t IR_SENSOR_PIN = 2;
const uint8_t BUTTON_PIN    = 3;   // vers GND, pull-up interne
const uint8_t LED_PIN       = 7;
const uint8_t BUZZER_PIN    = 8;
const uint8_t VIBRATOR_PIN  = 9;   // via transistor NPN
// Pont en H L298N (2 moteurs de la maquette)
const uint8_t MOTOR_ENA = 10, MOTOR_IN1 = 22, MOTOR_IN2 = 24;
const uint8_t MOTOR_ENB = 11, MOTOR_IN3 = 26, MOTOR_IN4 = 28;
// Feux de détresse (LED orange gauche / droite)
const uint8_t HAZARD_LEFT_PIN = 30, HAZARD_RIGHT_PIN = 32;

// ===================== Réglages =====================
const uint8_t EYE_CLOSED_LEVEL = HIGH;  // niveau du capteur IR oeil fermé

// Seuils normaux / seuils quand le conducteur est déjà fatigué
const unsigned long WARNING_MS = 1500, WARNING_MS_FATIGUED = 1000;
const unsigned long ALARM_MS   = 3000, ALARM_MS_FATIGUED   = 2000;
const unsigned long SAFE_STOP_MS = 5000;   // arrêt sécurisé

const unsigned long DEBOUNCE_MS        = 30;
const unsigned long BEEP_PERIOD_MS     = 300;
const unsigned long HAZARD_PERIOD_MS   = 500;
const unsigned long AI_TIMEOUT_MS      = 2000;  // perte du module IA
const unsigned long RESTART_HOLD_MS    = 3000;  // appui long pour redémarrer
const unsigned long STOP_RAMP_MS       = 4000;  // durée de la décélération
const unsigned long START_RAMP_MS      = 3000;  // durée de la ré-accélération
const uint8_t       CRUISE_SPEED       = 180;   // PWM 0..255 de la maquette

// Score de fatigue (fenêtre glissante de 10 minutes)
const unsigned long FATIGUE_WINDOW_MS  = 10UL * 60UL * 1000UL;
const uint8_t       YAWNS_FOR_FATIGUE  = 3;
const uint8_t       WARNS_FOR_FATIGUE  = 3;
const uint8_t       PERCLOS_FATIGUE    = 15;    // % de temps yeux fermés
const unsigned long PAUSE_REMINDER_MS  = 60000;

const char EMERGENCY_NUMBER[] = "+00000000000";  // <-- numéro du proche

// ===================== États =====================
enum AlertLevel { NORMAL, WARNING, ALARM, SAFE_STOP };
AlertLevel level = NORMAL;

// Capteur IR
bool irClosed = false, irLastRaw = false;
unsigned long irLastChange = 0;

// Module IA (trame "S,<yeux>,<baillement>,<tete>,<perclos>")
bool aiEyesClosed = false, aiYawn = false, aiHeadDown = false;
uint8_t aiPerclos = 0;
unsigned long aiLastMsg = 0;
bool aiWasAlive = false;
char aiBuf[40];
uint8_t aiLen = 0;

// Inattention fusionnée
bool inattentive = false;
unsigned long inattentiveSince = 0;

// Fatigue : historiques circulaires d'horodatages
const uint8_t HIST = 8;
unsigned long yawnTimes[HIST], warnTimes[HIST];
uint8_t yawnIdx = 0, warnIdx = 0;
bool fatigued = false;
unsigned long lastPauseReminder = 0;

// Moteur
float motorSpeed = 0;
unsigned long lastMotorUpdate = 0;

// Bouton
bool buttonDown = false;
unsigned long buttonSince = 0;
bool buttonShortPress = false;

// GPS
float gpsLat = 0, gpsLon = 0;
bool gpsFix = false;
char gpsBuf[90];
uint8_t gpsLen = 0;

// GSM (machine d'états non bloquante)
int8_t gsmStep = -1;
unsigned long gsmNextAt = 0;

// ===================== Utilitaires =====================
void logMsg(const __FlashStringHelper *msg) {
  Serial.print(F("# "));   // '#' = message d'information pour le PC/Pi
  Serial.println(msg);
}

uint8_t countRecent(const unsigned long *times, unsigned long now) {
  uint8_t n = 0;
  for (uint8_t i = 0; i < HIST; i++)
    if (times[i] != 0 && now - times[i] <= FATIGUE_WINDOW_MS) n++;
  return n;
}

void pushTime(unsigned long *times, uint8_t &idx, unsigned long now) {
  times[idx] = now ? now : 1;
  idx = (idx + 1) % HIST;
}

bool aiAlive(unsigned long now) {
  return USE_AI && aiLastMsg != 0 && now - aiLastMsg < AI_TIMEOUT_MS;
}

// ===================== Entrées =====================
void readIr(unsigned long now) {
#if USE_IR
  bool raw = (digitalRead(IR_SENSOR_PIN) == EYE_CLOSED_LEVEL);
  if (raw != irLastRaw) { irLastRaw = raw; irLastChange = now; }
  if (now - irLastChange >= DEBOUNCE_MS) irClosed = raw;
#endif
}

void parseAiLine(unsigned long now) {
  // Format attendu : S,e,y,h,p   (e,y,h = 0/1 ; p = 0..100)
  if (aiBuf[0] != 'S' || aiBuf[1] != ',') return;
  int e, y, h, p;
  if (sscanf(aiBuf + 2, "%d,%d,%d,%d", &e, &y, &h, &p) != 4) return;
  bool newYawn = (y != 0);
  if (newYawn && !aiYawn) {
    pushTime(yawnTimes, yawnIdx, now);
    logMsg(F("Baillement detecte"));
  }
  aiEyesClosed = (e != 0);
  aiYawn = newYawn;
  aiHeadDown = (h != 0);
  aiPerclos = (uint8_t)constrain(p, 0, 100);
  aiLastMsg = now;
}

void readAi(unsigned long now) {
#if USE_AI
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (aiLen > 0) { aiBuf[aiLen] = '\0'; parseAiLine(now); aiLen = 0; }
    } else if (aiLen < sizeof(aiBuf) - 1) {
      aiBuf[aiLen++] = c;
    } else {
      aiLen = 0;  // ligne trop longue : on jette
    }
  }
  bool alive = aiAlive(now);
  if (alive != aiWasAlive) {
    aiWasAlive = alive;
    if (alive) logMsg(F("Module IA connecte"));
    else       logMsg(F("Module IA perdu : repli sur capteur IR"));
  }
#endif
}

void readButton(unsigned long now) {
  bool down = (digitalRead(BUTTON_PIN) == LOW);
  buttonShortPress = false;
  if (down && !buttonDown) buttonSince = now;
  if (!down && buttonDown && now - buttonSince >= DEBOUNCE_MS) buttonShortPress = true;
  buttonDown = down;
}

// --- GPS : lecture des trames NMEA $GPRMC / $GNRMC ---
float nmeaToDegrees(const char *val, char hemi) {
  float raw = atof(val);              // ddmm.mmmm
  int deg = (int)(raw / 100);
  float d = deg + (raw - deg * 100) / 60.0;
  return (hemi == 'S' || hemi == 'W') ? -d : d;
}

void parseGpsLine() {
  if (strncmp(gpsBuf, "$GPRMC", 6) != 0 && strncmp(gpsBuf, "$GNRMC", 6) != 0) return;
  char *fields[8] = {0};
  uint8_t n = 0;
  char *p = gpsBuf;
  while (n < 8) {
    fields[n++] = p;
    p = strchr(p, ',');
    if (!p) break;
    *p++ = '\0';
  }
  if (n < 7) return;
  if (fields[2][0] != 'A') { gpsFix = false; return; }   // A = position valide
  gpsLat = nmeaToDegrees(fields[3], fields[4][0]);
  gpsLon = nmeaToDegrees(fields[5], fields[6][0]);
  gpsFix = true;
}

void readGps() {
#if USE_GPS
  while (Serial3.available()) {
    char c = Serial3.read();
    if (c == '\n') { gpsBuf[gpsLen] = '\0'; parseGpsLine(); gpsLen = 0; }
    else if (c != '\r' && gpsLen < sizeof(gpsBuf) - 1) gpsBuf[gpsLen++] = c;
  }
#endif
}

// ===================== GSM : SMS d'urgence =====================
void startEmergencySms(unsigned long now) {
#if USE_GSM
  gsmStep = 0;
  gsmNextAt = now;
#endif
}

void updateGsm(unsigned long now) {
#if USE_GSM
  if (gsmStep < 0 || now < gsmNextAt) return;
  switch (gsmStep) {
    case 0:
      Serial2.print(F("AT+CMGF=1\r"));          // mode texte
      gsmNextAt = now + 500; gsmStep = 1; break;
    case 1:
      Serial2.print(F("AT+CMGS=\""));
      Serial2.print(EMERGENCY_NUMBER);
      Serial2.print(F("\"\r"));
      gsmNextAt = now + 500; gsmStep = 2; break;
    case 2:
      Serial2.print(F("ALERTE: conducteur endormi, vehicule arrete automatiquement. "));
      if (gpsFix) {
        Serial2.print(F("Position: https://maps.google.com/?q="));
        Serial2.print(gpsLat, 6);
        Serial2.print(',');
        Serial2.print(gpsLon, 6);
      } else {
        Serial2.print(F("Position GPS indisponible."));
      }
      Serial2.write(26);                         // Ctrl+Z = envoi
      logMsg(F("SMS d'urgence envoye"));
      gsmStep = -1; break;
  }
#endif
}

// ===================== Sorties =====================
void setMotor(uint8_t pwm) {
  analogWrite(MOTOR_ENA, pwm);
  analogWrite(MOTOR_ENB, pwm);
}

void updateMotor(unsigned long now) {
  float dt = now - lastMotorUpdate;
  lastMotorUpdate = now;
  float target = (level == SAFE_STOP) ? 0 : CRUISE_SPEED;
  float rate = (target < motorSpeed) ? (float)CRUISE_SPEED / STOP_RAMP_MS
                                     : (float)CRUISE_SPEED / START_RAMP_MS;
  float step = rate * dt;
  if (motorSpeed < target) motorSpeed = min(target, motorSpeed + step);
  else                     motorSpeed = max(target, motorSpeed - step);
  setMotor((uint8_t)motorSpeed);
}

void setAlerts(bool led, bool buzzer, bool vibrator, bool hazard) {
  digitalWrite(LED_PIN, led);
  digitalWrite(BUZZER_PIN, buzzer);
  digitalWrite(VIBRATOR_PIN, vibrator);
  digitalWrite(HAZARD_LEFT_PIN, hazard);
  digitalWrite(HAZARD_RIGHT_PIN, hazard);
}

void updateAlerts(unsigned long now) {
  bool blink  = ((now / BEEP_PERIOD_MS) % 2) == 0;
  bool hazard = ((now / HAZARD_PERIOD_MS) % 2) == 0;
  switch (level) {
    case NORMAL: {
      // Rappel de pause : 3 bips courts quand le conducteur est fatigué
      bool reminder = fatigued && (now - lastPauseReminder < 900) &&
                      ((now - lastPauseReminder) / 150) % 2 == 0;
      setAlerts(fatigued, reminder, false, false);
      break;
    }
    case WARNING:   setAlerts(true, blink, false, false);  break;
    case ALARM:     setAlerts(true, true, true, hazard);   break;
    case SAFE_STOP: setAlerts(true, true, true, hazard);   break;
  }
}

// ===================== Logique principale =====================
void setLevel(AlertLevel newLevel, unsigned long now) {
  if (newLevel == level) return;
  level = newLevel;
  switch (level) {
    case NORMAL:
      logMsg(F("ETAT: Normal"));
      break;
    case WARNING:
      logMsg(F("ETAT: Avertissement"));
      pushTime(warnTimes, warnIdx, now);
      break;
    case ALARM:
      logMsg(F("ETAT: ALARME somnolence"));
      break;
    case SAFE_STOP:
      logMsg(F("ETAT: ARRET SECURISE du vehicule"));
      startEmergencySms(now);
      break;
  }
  Serial.print(F("LVL,"));          // état renvoyé au module IA (affichage)
  Serial.println((int)level);
}

void updateFatigue(unsigned long now) {
  bool f = countRecent(yawnTimes, now) >= YAWNS_FOR_FATIGUE ||
           countRecent(warnTimes, now) >= WARNS_FOR_FATIGUE ||
           (aiAlive(now) && aiPerclos >= PERCLOS_FATIGUE);
  if (f && !fatigued) {
    logMsg(F("FATIGUE detectee : pause conseillee, seuils abaisses"));
    lastPauseReminder = now;
  }
  if (!f && fatigued) logMsg(F("Fatigue : retour a la normale"));
  fatigued = f;
  if (fatigued && now - lastPauseReminder >= PAUSE_REMINDER_MS) lastPauseReminder = now;
}

void updateLevel(unsigned long now) {
  bool alive = aiAlive(now);
  bool closed = (USE_IR && irClosed) || (alive && (aiEyesClosed || aiHeadDown));
  if (closed && !inattentive) inattentiveSince = now;
  inattentive = closed;
  unsigned long closedFor = inattentive ? now - inattentiveSince : 0;

  unsigned long warnMs  = fatigued ? WARNING_MS_FATIGUED : WARNING_MS;
  unsigned long alarmMs = fatigued ? ALARM_MS_FATIGUED   : ALARM_MS;

  if (closedFor >= SAFE_STOP_MS && level != SAFE_STOP) {
    setLevel(SAFE_STOP, now);
    return;
  }

  switch (level) {
    case SAFE_STOP:
      // Redémarrage : véhicule à l'arrêt, yeux ouverts, appui long 3 s
      if (motorSpeed == 0 && !inattentive && buttonDown &&
          now - buttonSince >= RESTART_HOLD_MS) {
        logMsg(F("Redemarrage autorise par le conducteur"));
        setLevel(NORMAL, now);
      }
      break;
    case ALARM:
      // Alarme maintenue jusqu'à acquittement, yeux ouverts
      if (buttonShortPress && !inattentive) setLevel(NORMAL, now);
      break;
    default:
      if (closedFor >= alarmMs)      setLevel(ALARM, now);
      else if (closedFor >= warnMs)  setLevel(WARNING, now);
      else                           setLevel(NORMAL, now);
  }
}

// ===================== Affichage LCD =====================
void updateLcd(unsigned long now) {
#if USE_LCD
  static unsigned long last = 0;
  if (now - last < 250) return;
  last = now;
  static const char *names[] = {"NORMAL      ", "ATTENTION ! ", "REVEILLEZ-VOUS",
                                "ARRET SECURISE"};
  lcd.setCursor(0, 0);
  lcd.print(names[level]);
  lcd.print(F("                "));
  lcd.setCursor(0, 1);
  if (level == NORMAL && fatigued) {
    lcd.print(F("Faites une pause"));
    return;
  }
  char line[17];
  snprintf(line, sizeof(line), "%c IA:%s P:%02u%%  ",
           inattentive ? 'F' : 'O',
           aiAlive(now) ? "ok" : "--", aiPerclos);
  lcd.print(line);
#endif
}

// ===================== Setup / Loop =====================
void setup() {
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  const uint8_t outs[] = {LED_PIN, BUZZER_PIN, VIBRATOR_PIN, MOTOR_ENA, MOTOR_IN1,
                          MOTOR_IN2, MOTOR_ENB, MOTOR_IN3, MOTOR_IN4,
                          HAZARD_LEFT_PIN, HAZARD_RIGHT_PIN};
  for (uint8_t i = 0; i < sizeof(outs); i++) {
    pinMode(outs[i], OUTPUT);
    digitalWrite(outs[i], LOW);
  }
  // Sens de rotation : marche avant
  digitalWrite(MOTOR_IN1, HIGH); digitalWrite(MOTOR_IN2, LOW);
  digitalWrite(MOTOR_IN3, HIGH); digitalWrite(MOTOR_IN4, LOW);

  Serial.begin(115200);              // USB : module IA + journal
#if USE_GSM
  Serial2.begin(9600);
#endif
#if USE_GPS
  Serial3.begin(9600);
#endif
#if USE_LCD
  lcd.init();
  lcd.backlight();
  lcd.print(F("Drowsiness Alert"));
  lcd.setCursor(0, 1);
  lcd.print(F("v2 - demarrage"));
#endif
  logMsg(F("Driver Drowsiness Alert System v2 - demarrage"));

  setAlerts(true, true, true, true);  // auto-test des sorties
  delay(300);
  setAlerts(false, false, false, false);
  lastMotorUpdate = millis();
}

void loop() {
  unsigned long now = millis();
  readIr(now);
  readAi(now);
  readGps();
  readButton(now);

  updateFatigue(now);
  updateLevel(now);

  updateMotor(now);
  updateAlerts(now);
  updateGsm(now);
  updateLcd(now);
}
