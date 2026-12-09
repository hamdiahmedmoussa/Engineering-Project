# Améliorations — Version 2

Ce document explique les améliorations apportées au système de base (v1) et
la raison de chacune. Il peut servir directement pour le chapitre
« Conception » et « Perspectives » du rapport.

## Vue d'ensemble

```
 ┌──────────── Module IA (PC / Raspberry Pi + caméra) ────────────┐
 │ MediaPipe Face Mesh → EAR (yeux) · MAR (bâillement) ·           │
 │ angle de tête · PERCLOS          → trame "S,e,y,h,p" (USB)      │
 └───────────────────────────────┬────────────────────────────────┘
                                 ▼
 [Capteur IR lunettes] ──► [ARDUINO MEGA] ──► LED · Buzzer · Vibreur
 [Bouton]              ──►   fusion +     ──► Feux de détresse
 [GPS NEO-6M]          ──►   3 niveaux    ──► Moteurs maquette (L298N)
                             + fatigue    ──► SMS d'urgence (SIM800L)
                                          ──► Écran LCD
```

## 1. Intelligence artificielle par caméra

Le capteur IR seul a des limites (il faut porter les lunettes, il est gêné
par le soleil, il ne voit que l'œil). On ajoute une caméra analysée par IA :

| Indicateur | Méthode | Signe de somnolence |
|---|---|---|
| **EAR** (Eye Aspect Ratio) | rapport hauteur/largeur de l'œil sur 6 points du visage | yeux fermés |
| **MAR** (Mouth Aspect Ratio) | ouverture de la bouche | bâillement (> 0,8 s) |
| **Pose de la tête** | `solvePnP` (OpenCV) sur 6 points 3D du visage | tête qui tombe (> 20°) |
| **PERCLOS** | % du temps yeux fermés sur 60 s | fatigue (> 15 %) |

- Le modèle **MediaPipe Face Mesh** (réseau de neurones de Google) détecte
  468 points du visage en temps réel, même sur un Raspberry Pi.
- **Calibration automatique** : au démarrage, le système mesure l'œil ouvert
  du conducteur pendant 3 s et fixe son seuil à 70 % de cette valeur. Le
  seuil est donc **personnalisé** (yeux plus ou moins ouverts selon les gens).
- Si le visage disparaît de l'image plus d'1 s (tête tombée), c'est
  considéré comme une inattention.

## 2. Fusion des capteurs (redondance)

L'Arduino considère le conducteur inattentif si **le capteur IR OU l'IA**
le signale. Si le module IA ne répond plus pendant 2 s (câble, plantage),
le système **se replie automatiquement** sur le capteur IR et l'affiche.
→ Le système reste fonctionnel si un des deux capteurs tombe en panne.

## 3. Trois niveaux d'alerte + arrêt sécurisé

| Inattention | Niveau | Actions |
|---|---|---|
| ≥ 1,5 s | 1 — Avertissement | LED, bips intermittents |
| ≥ 3 s | 2 — Alarme | buzzer continu, vibreur, **feux de détresse** |
| **≥ 5 s** | **3 — Arrêt sécurisé** | **décélération progressive (4 s)** jusqu'à l'arrêt, feux de détresse, **SMS d'urgence avec position GPS** |

- Le niveau 2 s'arrête par un appui sur le bouton (yeux ouverts).
- Après un arrêt sécurisé, le redémarrage exige : véhicule arrêté, yeux
  ouverts, **appui long de 3 s** → preuve que le conducteur est réveillé.
- La décélération est **progressive** et non brutale : un arrêt brusque
  provoquerait un risque de collision par l'arrière.

### ⚠️ Pourquoi une maquette ?

L'arrêt du véhicule est démontré sur une **voiture miniature à moteurs DC**.
Sur une vraie voiture, il ne faut **jamais** couper le moteur, la direction
assistée ou agir sur les freins avec un montage artisanal : c'est dangereux
(perte de l'assistance de direction et de freinage) et illégal. Les
constructeurs le font via des systèmes homologués (ADAS, bus CAN, régulateur
adaptatif) — ex. le « Emergency Stop Assist ». Dans le rapport, présenter la
maquette comme une **preuve de concept** de cette fonction.

## 4. Score de fatigue et sensibilité adaptative

Sur une fenêtre glissante de 10 minutes, le conducteur est déclaré **fatigué** si :
- ≥ 3 bâillements, ou
- ≥ 3 avertissements, ou
- PERCLOS ≥ 15 %.

Alors : message « Faites une pause » sur l'écran, rappel sonore toutes les
minutes, et **seuils abaissés** (avertissement à 1 s, alarme à 2 s). Le
système devient plus prudent quand le risque augmente.

## 5. Communication d'urgence (GSM + GPS)

Au passage en arrêt sécurisé, un SMS est envoyé à un proche / aux secours :

> ALERTE: conducteur endormi, vehicule arrete automatiquement.
> Position: https://maps.google.com/?q=36.806500,10.181500

La position vient du GPS (trame NMEA `$GPRMC`, décodée sans bibliothèque).

## 6. Autres améliorations

- **Écran LCD 16×2** : état, source IA connectée, PERCLOS, conseil de pause.
- **Code non bloquant** (`millis()`), y compris l'envoi du SMS : les alertes
  et la décélération continuent pendant la communication GSM.
- **Auto-test** des sorties au démarrage.
- **Options activables** (`USE_IR`, `USE_AI`, `USE_LCD`, `USE_GSM`, `USE_GPS`)
  pour construire le projet étape par étape.

## 7. Perspectives (pour la fin du rapport)

- Caméra **infrarouge** (Pi NoIR + LED IR 850 nm) pour la conduite de nuit.
- Capteur de **rythme cardiaque** (MAX30102) sur le volant : la fréquence
  cardiaque baisse quand on s'endort.
- Capteur de **pression / mains sur le volant** et analyse des mouvements
  du volant (gyroscope MPU6050).
- Modèle IA entraîné sur un jeu de données de conducteurs (ex. NTHU-DDD)
  avec un réseau CNN léger sur ESP32-S3 ou Raspberry Pi.
- Enregistrement des événements (carte SD) et application mobile Bluetooth.
- Intégration réelle via le **bus CAN** d'un véhicule, en lien avec un
  constructeur.
