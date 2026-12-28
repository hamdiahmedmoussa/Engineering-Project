# Liste d'achats

Prix **indicatifs** relevés fin 2026, en euros. Ils varient selon le pays et le vendeur.
- **AliExpress / sites chinois** : le moins cher, mais 2 à 4 semaines de livraison.
- **Boutique locale / Amazon** : environ 1,5 à 2 fois plus cher, mais livré en quelques jours.

Cases à cocher : ☐ à acheter · ☑ acheté / déjà disponible.

## Priorité 1 — Base (v1) — à commander tout de suite

| ☐ | Qté | Composant | Prix AliExpress | Prix local | Remarque |
|---|---|---|---|---|---|
| ☐ | 1 | Arduino **Mega 2560** (clone CH340) + câble USB | 9 – 12 € | 15 – 22 € | Sert pour la v1 et la v2 |
| ☐ | 1 | Capteur IR clignement des yeux (« eye blink sensor ») | 6 – 12 € | 10 – 18 € | À défaut : module **TCRT5000** (1 – 2 €), en prendre 2 |
| ☐ | 1 | Monture de lunettes (sans verres ou verres neutres) | 2 – 5 € | 3 – 8 € | |
| ☐ | 1 | Buzzer **actif** 5 V | 0,5 – 1 € | 1 – 2 € | « actif » = il sonne seul en 5 V |
| ☐ | 1 | Moteur vibreur 5 V (module) | 1 – 2 € | 2 – 4 € | |
| ☐ | 1 | Kit LED + résistances assorties | 3 – 5 € | 5 – 8 € | Contient rouge, orange, 220 Ω, 1 kΩ, 10 kΩ, 20 kΩ |
| ☐ | 5 | Transistors 2N2222 + diodes 1N4007 | 1 € | 2 – 3 € | |
| ☐ | 2 | Boutons poussoirs | 0,5 € | 1 € | |
| ☐ | 1 | Breadboard 830 points + fils Dupont (M-M, M-F, F-F) | 4 – 6 € | 6 – 10 € | |
| | | **Sous-total** | **≈ 27 – 45 €** | **≈ 45 – 75 €** | |

> 💡 Un « Arduino Mega starter kit » (30 – 45 €) contient presque tout ce tableau, sauf le capteur IR et les lunettes.

## Priorité 2 — Maquette du véhicule (arrêt sécurisé)

| ☐ | Qté | Composant | Prix AliExpress | Prix local | Remarque |
|---|---|---|---|---|---|
| ☐ | 1 | Kit châssis voiture 2WD (2 moteurs TT, roues, support pile) | 8 – 12 € | 12 – 20 € | |
| ☐ | 1 | Pont en H **L298N** | 2 – 3 € | 4 – 6 € | |
| ☐ | 2 | Batteries **18650** (vraies, ~2500 mAh) | 6 – 10 € | 8 – 14 € | Éviter les « 9900 mAh » (fausses) |
| ☐ | 1 | Support 2× 18650 + chargeur USB 18650 | 3 – 6 € | 6 – 10 € | |
| ☐ | 1 | Interrupteur marche/arrêt | 0,5 € | 1 € | |
| | | **Sous-total** | **≈ 20 – 32 €** | **≈ 31 – 51 €** | |

## Priorité 3 — Extras (GPS, SMS, écran)

| ☐ | Qté | Composant | Prix AliExpress | Prix local | Remarque |
|---|---|---|---|---|---|
| ☐ | 1 | Écran **LCD 1602 avec module I2C** | 2 – 4 € | 4 – 7 € | Prendre la version I2C déjà soudée |
| ☐ | 1 | Module GPS **NEO-6M** avec antenne | 4 – 7 € | 8 – 12 € | |
| ☐ | 1 | Module GSM **SIM800L** | 4 – 7 € | 7 – 12 € | Vérifier que le réseau 2G existe encore dans ton pays, sinon prendre un **SIM7600** (4G, 20 – 35 €) |
| ☐ | 1 | Carte SIM prépayée avec crédit SMS | 2 – 5 € | 2 – 5 € | |
| ☐ | 1 | Régulateur abaisseur **LM2596** | 1 – 2 € | 2 – 4 € | Réglé à 4,0 V pour le SIM800L |
| ☐ | 1 | Condensateur 1000 µF 10 V | 0,3 € | 0,5 € | Stabilise le SIM800L |
| | | **Sous-total** | **≈ 14 – 25 €** | **≈ 24 – 41 €** | (hors SIM7600) |

## Module IA

| ☐ | Composant | Prix | Remarque |
|---|---|---|---|
| ☑ | **PC portable avec webcam** | 0 € | ✅ **Recommandé** : suffisant pour la démo |
| ☐ | Webcam USB (si celle du PC est mauvaise) | 10 – 20 € | |
| ☐ | *(Option)* Raspberry Pi 4 (2 Go) + alim + carte microSD 32 Go | 70 – 90 € | Seulement pour un système autonome dans la voiture |
| ☐ | *(Option)* Caméra Pi **NoIR** + éclairage LED IR 850 nm | 15 – 30 € | Pour la détection de nuit |

## Outils (à emprunter au labo si possible)

| ☐ | Outil | Prix |
|---|---|---|
| ☐ | Multimètre | 10 – 15 € |
| ☐ | Fer à souder + étain | 15 – 25 € |
| ☐ | Pistolet à colle / scotch double face (fixer le capteur sur les lunettes) | 5 – 8 € |

## Récapitulatif du budget

| Version | AliExpress | Boutique locale |
|---|---|---|
| **v1 seule** (priorité 1) | ≈ 27 – 45 € | ≈ 45 – 75 € |
| **v2 sans extras** (priorités 1 + 2, IA sur PC) | ≈ 47 – 77 € | ≈ 76 – 126 € |
| **v2 complète** (priorités 1 + 2 + 3, IA sur PC) | ≈ 61 – 102 € | ≈ 100 – 167 € |
| + Raspberry Pi (option) | + 70 – 90 € | + 80 – 110 € |

## Conseils

- **Achète 2 exemplaires des pièces fragiles ou peu chères** : capteur IR, LED, transistors, SIM800L. Une pièce grillée la veille de la démo peut bloquer tout le projet.
- **Demande d'abord au labo de l'école** : Arduino, breadboard, multimètre et alimentations y sont souvent disponibles gratuitement.
- **Garde les factures** pour la partie « coût du projet » du rapport.
