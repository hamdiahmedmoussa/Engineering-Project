# Design and Development of an Arduino-Based Driver Drowsiness Alert System

**Projet de fin d'année — 3e année ingénierie**
**Auteur :** Eng. Hamda Abdi

## Présentation

Ce projet consiste à concevoir et réaliser un système embarqué, basé sur Arduino,
capable de détecter la somnolence d'un conducteur et de l'alerter avant qu'un
accident ne se produise.

Le principe : un capteur infrarouge (IR) de clignement des yeux, monté sur une
monture de lunettes, surveille l'état des paupières. Si les yeux restent fermés
plus longtemps qu'un clignement normal, le système déclenche une alerte
progressive (LED, buzzer, puis vibreur).

## Objectifs

1. Détecter la fermeture prolongée des yeux du conducteur en temps réel.
2. Distinguer un clignement normal (< 400 ms) d'un endormissement (> 1,5 s).
3. Alerter le conducteur de façon progressive (visuelle, sonore, haptique).
4. Réaliser un prototype fonctionnel, peu coûteux et facile à installer.
5. Tester et valider le système, puis documenter les résultats.

## Structure du dépôt

| Dossier | Contenu |
|---|---|
| [`docs/`](docs/) | Cahier des charges, planning, rapport |
| [`hardware/`](hardware/) | Liste des composants, schéma de câblage |
| [`firmware/`](firmware/) | Code Arduino (`.ino`) |

## Démarrage rapide

1. Câbler le montage selon [`hardware/composants-et-cablage.md`](hardware/composants-et-cablage.md).
2. Ouvrir `firmware/driver_drowsiness_alert/driver_drowsiness_alert.ino` dans l'IDE Arduino.
3. Carte : **Arduino Uno**, puis téléverser.
4. Ouvrir le moniteur série à **9600 bauds** pour suivre l'état du système.

## Avancement

- [x] Choix du sujet
- [x] Initialisation du dépôt
- [ ] Cahier des charges validé par l'encadrant
- [ ] Achat des composants
- [ ] Prototype sur breadboard
- [ ] Tests et calibration
- [ ] Boîtier / intégration sur lunettes
- [ ] Rapport final et soutenance
