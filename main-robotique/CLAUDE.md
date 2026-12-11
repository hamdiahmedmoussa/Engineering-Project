# Projet : Bras robotique (phase 1 : la main)

Projet de Hamdi (aussi projet E-02 du dossier de classe), étudiant en 3e année de génie électrique et énergétique (Université de Djibouti).
Langue de travail : **français**. Avancer **étape par étape**, avec des explications simples.

## Objectif
Construire un **bras robotique complet**, en commençant par la **main**.

| Phase | Partie | Statut |
|---|---|---|
| 1 | Main + avant-bras (5 doigts, à tendons) | **En cours** : code fait et testé sur Wokwi, matériel en commande |
| 2 | Poignet (rotation) | À faire |
| 3 | Coude (biceps), servo à fort couple ou moteur avec réducteur | À faire |
| 4 | Épaule (2 à 3 axes) | À faire |

## Décisions prises
- **Mécanique** : main à **tendons** (fil de pêche tressé, 20–30 kg) tirés par des servos placés dans l'avant-bras, avec un retour par élastique. Base de conception prévue : **InMoov** (open source, conçu pour le bras entier).
- **Fabrication** : accès à un **fablab** (alimentation, interrupteur, fils Dupont, fil de pêche et élastiques disponibles sur place). La présence d'une imprimante 3D au fablab **reste à confirmer**.
- **Microcontrôleur** : **ESP32** (Wi-Fi/Bluetooth, marge pour la suite).
- **Driver de servos** : **PCA9685** (16 canaux en I²C, suffit pour tout le bras).
- **Alimentation des servos** : séparée de l'ESP32, avec les **GND communs** et un **interrupteur d'arrêt d'urgence** sur le +.
- **Architecture du code** : la logique de la main fonctionne en **pourcentage** (0 % = doigt tendu, 100 % = plié). Une seule fonction parle aux servos : `ecrireServo()`. Le passage au PCA9685 ne modifie que cette fonction.
- **Pas de `delay()`** : tâche périodique avec `millis()` (20 ms) et mouvement fluide (position qui avance vers la cible à une `vitesse` en % par pas).

## Matériel
**À commander (validé) :**
- Kit ESP32 Elegoo (ESP32, breadboards, fils, 1 SG90, 1 potentiomètre 10 kΩ)
- Pack de 3 PCA9685 (une seule carte nécessaire)
- 6 servos diymore « 15 kg digital », engrenages métal, **180° avec des impulsions de 500 à 2500 µs**, 9 kg·cm à 4,8 V et 15 kg·cm à 6 V
- 10 potentiomètres **B10K linéaires** rotatifs, axe cranté de 6 mm (pattes à souder, pas compatibles breadboard)

**Alimentation envisagée :** TopChargeur **6 V / 6 A** (36 W), fiche **5,5 × 2,5 mm**. Acceptable pour la main si chaque doigt est bien calibré pour qu'aucun servo ne force en butée. Une 6 V / 10 A serait mieux. Il faudra plus de puissance pour le bras complet.
- Rejetés : chargeur de batterie de voiture (tension non régulée, mode repair) et Ledmo 12 V (grillerait les servos).
- L'adaptateur jack vers bornier doit être en **5,5 × 2,5 mm**.
- Ne jamais alimenter les servos avec le module d'alimentation pour breadboard du kit ni avec la pile 9 V.

**Plus tard :** 5 capteurs de flexion (gant), boutons pour potentiomètres, multimètre et fer à souder si besoin.

## Câblage

### Simulation Wokwi / premiers tests (servos directement sur l'ESP32)
| Doigt | Servo (signal) | Potentiomètre (SIG) |
|---|---|---|
| 0 Pouce | D13 | D32 |
| 1 Index | D14 | D33 |
| 2 Majeur | D25 | D34 |
| 3 Annulaire | D26 | D35 |
| 4 Auriculaire | D27 | VP (GPIO36) |

- Potentiomètres : VCC sur **3V3** (l'ADC de l'ESP32 accepte au maximum 3,3 V), GND sur GND.
- Les potentiomètres sont sur l'**ADC1**, parce que l'ADC2 ne fonctionne pas quand le Wi-Fi est actif.
- **D21 et D22 restent libres** pour l'I²C du PCA9685.
- Servos sur VIN dans la simulation uniquement. En vrai, ce branchement ne vaut que pour un SG90 en test.

### Montage réel avec le PCA9685
| PCA9685 | Branché sur |
|---|---|
| VCC | ESP32 3V3 |
| GND | ESP32 GND |
| SDA | ESP32 D21 |
| SCL | ESP32 D22 |
| Bornier V+ | Alimentation 6 V (+), via l'interrupteur d'arrêt d'urgence |
| Bornier GND | Alimentation (−), reliée aussi au GND de l'ESP32 |
| Canaux 0 à 4 | Servos du pouce à l'auriculaire |

## Code
- `firmware/main_robotique_wokwi/` : version de simulation (ESP32Servo, testée sur Wokwi) : 5 doigts, mode manuel par potentiomètres, gestes (ouverte, poing, pointer, paix, rock), mouvement fluide, vitesse `+`/`-`.
- `firmware/main_robotique_pca9685/` : version pour le montage réel (bibliothèque **Adafruit PWM Servo Driver**). En plus : filtre des potentiomètres (lissage + zone morte 2 %), démarrage main ouverte en mode gestes, calibration au clavier enregistrée en mémoire (Preferences), arrêt logiciel `x`, vérification de la présence du PCA9685. Canal 5 réservé au poignet.
- Commandes : `m` manuel, `o` ouverte, `f` poing, `p` pointer, `v` paix, `r` rock, `+`/`-` vitesse, `c` calibration, `i` infos, `x` relâcher. En calibration : `0`-`4` doigt, `a`/`z`/`e`/`r` = −5/−1/+1/+5°, `o` ouvert, `f` fermé, `w` sauvegarder, `q` quitter.
- Le rapport complet est dans `README.md` et `docs/`. Le mettre à jour à chaque avancée (journal, essais, photos).
- Attention : `bras-gestes/` (branche `claude/projets-ingenierie`) utilise d'autres canaux (0-3 bras, 4-8 doigts) et 500-2400 µs : à harmoniser au moment de relier la main au bras.

## Prochaines étapes possibles
1. **Gant** : simulé sur Wokwi avec les potentiomètres, puis en sans-fil avec un 2e ESP32 et des capteurs de flexion.
2. **Modèle 3D d'un doigt** (Tinkercad ou Onshape), ou préparation de l'impression des fichiers InMoov si le fablab a une imprimante 3D.
3. À l'arrivée du matériel : tester 1 servo seul, sans fil ni doigt attaché, pour vérifier sa course réelle, puis calibrer `angleOuvert` et `angleFerme` doigt par doigt.
