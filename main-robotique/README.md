# Main robotique à 5 doigts (phase 1 du bras robotique)

Rapport de projet. Hamdi Ahmed Moussa, Electric Engineering 3, Université de Djibouti (2026-2027).
Projet E-02 du dossier de classe : bras et main robotiques.

| Phase | Partie | Statut |
|---|---|---|
| **1** | **Main + avant-bras** (5 doigts à tendons) | **En cours** : code écrit et testé sur Wokwi, matériel en commande |
| 2 | Poignet (rotation) | À faire. Le canal 5 du PCA9685 lui est déjà réservé. |
| 3 | Coude | À faire |
| 4 | Épaule (2 à 3 axes) | À faire |

La main est conçue comme un **module** qui se fixera plus tard sur le bras : elle n'a besoin que de
4 fils pour fonctionner (6 V, masse, SDA, SCL).

## Sommaire

1. [Objectif et cahier des charges](#1-objectif-et-cahier-des-charges)
2. [Principe de fonctionnement](#2-principe-de-fonctionnement)
3. [Matériel](#3-matériel) (détail : [`docs/materiel.md`](docs/materiel.md))
4. [Alimentation et câblage](#4-alimentation-et-câblage)
5. [Fabrication](#5-fabrication) (détail : [`docs/fabrication.md`](docs/fabrication.md))
6. [Programme](#6-programme)
7. [Calculs : fluidité et charge](#7-calculs--fluidité-et-charge) (détail : [`docs/calculs.md`](docs/calculs.md))
8. [Essais](#8-essais) (fiches : [`docs/essais.md`](docs/essais.md))
9. [Sécurité](#9-sécurité)
10. [Journal d'avancement et prochaines étapes](#10-journal-davancement-et-prochaines-étapes)

## 1. Objectif et cahier des charges

Construire une main robotique à 5 doigts, de la taille d'une main d'adulte, commandée d'abord par
des potentiomètres puis par un gant, et qui servira de main au futur bras robotique.

| Exigence | Valeur visée | Vérification |
|---|---|---|
| Doigts | 5 doigts de 3 phalanges, comme une vraie main | Visuelle |
| Moteurs | 5 servos (un par doigt) + 1 pour le poignet plus tard | — |
| Fluidité | Mise à jour à 50 Hz, pas de saccade visible ni de tremblement au repos | Essai E3 |
| Vitesse | Main ouverte → poing en 1 s environ (réglable) | Essai E3 |
| Charge | Tenir une bouteille de 0,5 L (500 g) en prise enveloppante | Essai E5 |
| Masse main + avant-bras | 900 g au maximum (ce que portera le bras) | Pesée |
| Climat de Djibouti | Pièces en **PETG** (le PLA ramollit vers 55-60 °C) | — |
| Sécurité | Interrupteur d'arrêt d'urgence + arrêt logiciel (touche `x`) | Essai E1 |

## 2. Principe de fonctionnement

### Les doigts : des tendons, comme une vraie main

Chaque doigt a **3 phalanges** reliées par **3 articulations** (des charnières imprimées en 3D).
Un **fil de pêche tressé** passe dans un canal à l'intérieur du doigt et s'accroche au bout.
L'autre extrémité s'enroule sur la poulie d'un **servo placé dans l'avant-bras**. Quand le servo
tourne, il tire le fil et le doigt se plie, comme nos muscles de l'avant-bras qui tirent sur nos tendons.

**Un seul servo plie les 3 articulations d'un doigt en même temps.** On ne peut pas plier une phalange
seule. C'est un avantage pour saisir : si une phalange touche l'objet, les autres continuent de se
fermer et le doigt **s'enroule tout seul autour de l'objet**. On dit que la main est sous-actionnée.

### Le retour : élastique ou deuxième fil

| | Élastique (choix actuel) | 2 fils par doigt (méthode InMoov) |
|---|---|---|
| Principe | Un élastique sur le dessus du doigt le ramène tendu | Un fil ferme, un autre ouvre, enroulés en sens inverse sur la même poulie |
| Simplicité | Très simple | Réglage de la tension plus délicat |
| Force disponible | Le servo perd une partie de sa force à étirer l'élastique | Toute la force sert à serrer |
| Servo au repos | Force en permanence | Ne force pas |
| Chaleur | L'élastique fatigue | Pas de problème |

**Recommandation : passer aux 2 fils** (prévus dans les pièces InMoov). Le programme ne change pas.

### La commande

```
 Potentiomètres / gant ──► ESP32 ──(I²C)──► PCA9685 ──► 5 servos ──► fils ──► doigts
                            ▲
 Moniteur série (gestes, calibration, arrêt)
```

Le programme raisonne en **pourcentage** : 0 % = doigt tendu, 100 % = doigt plié. Chaque doigt a sa
propre calibration (angle du servo pour 0 % et pour 100 %), réglée au clavier et gardée en mémoire.

## 3. Matériel

| Pièce | Quantité | Rôle | Statut |
|---|---|---|---|
| Kit ESP32 Elegoo (ESP32, breadboards, fils, 1 SG90, 1 potentiomètre) | 1 | Cerveau + premiers essais | À commander (validé) |
| PCA9685 (pack de 3) | 1 utilisée | Génère les signaux des 16 servos | À commander (validé) |
| Servos diymore « 15 kg digital », engrenages métal, 180°, 500-2500 µs | 6 | 5 doigts + poignet | À commander (validé) |
| Potentiomètres B10K linéaires, axe 6 mm | 10 | Commande manuelle des doigts | À commander (validé) |
| Alimentation **6 V / 6 A** (fiche 5,5 × 2,5 mm) | 1 | Alimente les servos | Envisagée (6 V / 10 A serait mieux) |
| Adaptateur jack 5,5 × 2,5 mm vers bornier | 1 | Relie l'alimentation au PCA9685 | À prévoir |
| Interrupteur (arrêt d'urgence) | 1 | Coupe le + des servos | Fablab |
| Fil de pêche tressé 20-30 kg | ~5 m | Tendons | Fablab |
| Élastiques (ou 2ᵉ fil) | — | Retour des doigts | Fablab |
| Fils Dupont | — | Câblage | Fablab |
| Filament PETG | ~1 kg | Pièces de la main et de l'avant-bras | À prévoir (imprimante du fablab à confirmer) |
| Plus tard : 5 capteurs de flexion, gant, 2ᵉ ESP32 | — | Gant de commande | Phase gant |

Matériel refusé et pourquoi, prix et caractéristiques : [`docs/materiel.md`](docs/materiel.md).

## 4. Alimentation et câblage

### Règles

- Les servos ne sont **jamais** alimentés par l'ESP32, ni par le module d'alimentation pour
  breadboard du kit, ni par une pile 9 V.
- **Masses communes** : le − de l'alimentation, le GND du PCA9685 et le GND de l'ESP32 sont reliés.
- **Interrupteur d'arrêt d'urgence** sur le + de l'alimentation des servos.
- Potentiomètres sur **3V3** (l'ADC de l'ESP32 accepte 3,3 V au maximum) et sur l'**ADC1**
  (l'ADC2 ne marche pas quand le Wi-Fi est actif).

### Montage réel (PCA9685)

| PCA9685 | Branché sur |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 D21 |
| SCL | ESP32 D22 |
| Bornier V+ | Alimentation 6 V (+), via l'interrupteur d'arrêt d'urgence |
| Bornier GND | Alimentation (−), reliée aussi au GND de l'ESP32 |
| Canaux 0 à 4 | Pouce, index, majeur, annulaire, auriculaire |
| Canal 5 | Réservé au poignet |

Un condensateur de **1000 µF / 10 V** sur le bornier V+ / GND absorbe les pics de courant des servos.

### Potentiomètres (commande manuelle)

| Doigt | Potentiomètre (curseur) | Servo (Wokwi seulement) |
|---|---|---|
| 0 Pouce | D32 | D13 |
| 1 Index | D33 | D14 |
| 2 Majeur | D34 | D25 |
| 3 Annulaire | D35 | D26 |
| 4 Auriculaire | VP (GPIO36) | D27 |

Bornes extrêmes des potentiomètres : 3V3 et GND.

## 5. Fabrication

La mécanique part de la main et de l'avant-bras **InMoov** (robot open source de Gaël Langevin,
licence Creative Commons BY-NC : usage non commercial, en citant l'auteur). Les pièces se téléchargent
sur le site d'InMoov, partie main et avant-bras.

Résumé des étapes (procédure complète et réglages d'impression : [`docs/fabrication.md`](docs/fabrication.md)) :

1. Imprimer les doigts, la paume et l'avant-bras en PETG.
2. Assembler les phalanges avec leurs axes et vérifier que chaque doigt plie **sans frottement**.
3. Fixer les 5 servos dans l'avant-bras.
4. **Calibrer les servos sans fil attaché** (aucun servo ne doit forcer).
5. Passer les fils dans les doigts, les attacher aux poulies, régler la tension.
6. Calibrer chaque doigt avec le fil attaché (touche `c` du programme).

> **Statut :** la fabrication n'a pas commencé. La présence d'une imprimante 3D au fablab reste à confirmer.
> Les photos de chaque étape iront dans `docs/photos/`.

## 6. Programme

| Fichier | Rôle |
|---|---|
| [`firmware/main_robotique_wokwi/`](firmware/main_robotique_wokwi/main_robotique_wokwi.ino) | Version de simulation (servos directement sur l'ESP32, bibliothèque ESP32Servo). Testée sur Wokwi. |
| [`firmware/main_robotique_pca9685/`](firmware/main_robotique_pca9685/main_robotique_pca9685.ino) | **Version pour le montage réel** (PCA9685). Compilation vérifiée, à essayer sur le matériel. |

Bibliothèque à installer pour la version réelle : **Adafruit PWM Servo Driver Library**.

### Commandes (moniteur série, 115200 bauds)

| Touche | Action |
|---|---|
| `m` | Mode manuel (potentiomètres, puis gant) |
| `o` `f` `p` `v` `r` | Gestes : ouverte, poing, pointer, paix, rock |
| `+` / `-` | Vitesse |
| `c` | Calibration (voir ci-dessous) |
| `i` | Afficher la calibration |
| `x` | Relâcher tous les servos (arrêt logiciel) |

**En calibration :** `0`-`4` choisit le doigt, `a`/`z`/`e`/`r` = −5°/−1°/+1°/+5°, `o` enregistre
l'angle « ouvert », `f` l'angle « fermé », `w` sauvegarde en mémoire, `q` quitte.

### Choix de conception du code

- **Une seule fonction parle aux servos** (`ecrireAngle()`) : passer de Wokwi au PCA9685, ou à un
  autre driver, ne touche qu'elle.
- **Pas de `delay()`** : une tâche toutes les 20 ms avec `millis()`, le clavier reste réactif.
- **Mouvement fluide** : chaque doigt avance vers sa cible de `vitesse` % par pas.
- **Filtre des potentiomètres** : lissage (passe-bas) + zone morte de 2 %, contre les tremblements dus
  au bruit de l'ADC.
- **Démarrage main ouverte**, en mode gestes : la main ne bouge pas toute seule à l'allumage.
- **Calibration en mémoire** (bibliothèque Preferences de l'ESP32) : pas besoin de reprogrammer.

## 7. Calculs : fluidité et charge

Détail et hypothèses : [`docs/calculs.md`](docs/calculs.md).

- **Fluidité :** 50 mises à jour par seconde, pas de 3,6° ; résolution du PCA9685 ≈ 0,44°. Le mouvement
  est fluide pour l'œil ; la limite sera le frottement des fils.
- **Force dans un fil :** ≈ 40 N utilisables (servo à 6 kg·cm en usage continu, poulie de 1,5 cm).
- **Force au bout d'un doigt :** ≈ 2 à 3 N (pertes par frottement + bras de levier des articulations).
- **Charge estimée :**

| Prise | Charge réaliste |
|---|---|
| Enveloppante (bouteille, tube) | 300 à 500 g |
| Pince pouce-index | 100 à 200 g |
| Objet suspendu aux doigts recourbés | jusqu'à ~1 kg |

Ces valeurs sont des **estimations** ; l'essai E5 donnera les vraies.

## 8. Essais

| N° | Essai | Résultat attendu | Statut |
|---|---|---|---|
| E0 | Simulation Wokwi : gestes, manuel, vitesse | Tout fonctionne | **Fait** |
| E1 | 1 servo seul, sans fil : course réelle, arrêt `x` | 180° pour 500-2500 µs, arrêt immédiat | À faire |
| E2 | 5 servos sans fil, alimentation 6 V : courant | Pas de chute de tension, ESP32 stable | À faire |
| E3 | Fluidité : gestes et potentiomètres | Pas de saccade, pas de tremblement au repos | À faire |
| E4 | Calibration de chaque doigt, fil attaché | Doigt tendu à 0 %, plié à 100 %, servo silencieux | À faire |
| E5 | Charge : masses croissantes | Mesurer la charge maximale par type de prise | À faire |
| E6 | Endurance : 100 cycles ouvert / fermé | Pas de fil qui glisse, servos tièdes | À faire |

Fiches à remplir : [`docs/essais.md`](docs/essais.md).

## 9. Sécurité

- Interrupteur d'arrêt d'urgence sur le + des servos, toujours à portée de main.
- Touche `x` : coupe le signal de tous les servos.
- Calibrer **avant** d'attacher les fils : un servo qui tire un doigt déjà fermé force, chauffe et peut
  casser le fil ou ses engrenages.
- Ne pas mettre ses doigts dans la main robot pendant les essais.
- Jamais d'alimentation 12 V sur les servos (ils grilleraient).

## 10. Journal d'avancement et prochaines étapes

| Date | Avancement |
|---|---|
| 2026 | Choix de la mécanique (tendons, InMoov), de l'ESP32 et du PCA9685 |
| 2026 | Programme écrit et testé sur Wokwi (5 doigts, gestes, manuel, vitesse) |
| 2026 | Matériel choisi et validé ; alimentation 12 V et chargeur de voiture écartés |
| Déc. 2026 | Version PCA9685 : filtre, calibration en mémoire, arrêt logiciel ; rapport du projet |

**Prochaines étapes :**

1. Confirmer l'imprimante 3D du fablab et imprimer un premier doigt.
2. À l'arrivée du matériel : essais E1 et E2, puis calibration (E4).
3. Gant : 2ᵉ ESP32 + 5 capteurs de flexion, liaison sans fil ESP-NOW.
4. Poignet (canal 5), puis coude et épaule. Voir aussi [`bras-gestes`](https://github.com/hamdiahmedmoussa/engineering-project/tree/claude/projets-ingenierie/bras-gestes)
   (même bras, piloté par webcam) : il faudra harmoniser les numéros de canaux des deux programmes.
