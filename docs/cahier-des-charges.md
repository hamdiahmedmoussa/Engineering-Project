# Cahier des charges

**Sujet :** Design and Development of an Arduino-Based Driver Drowsiness Alert System
**Auteur :** Eng. Hamda Abdi — Projet de fin d'année, 3e année

## 1. Contexte et problématique

La somnolence au volant est l'une des causes majeures d'accidents de la route.
Un conducteur fatigué ne se rend souvent pas compte qu'il s'endort. Un dispositif
simple, embarqué et peu coûteux qui détecte les premiers signes d'endormissement
et réveille le conducteur peut sauver des vies.

## 2. Besoins fonctionnels

| Réf. | Exigence |
|---|---|
| F1 | Mesurer en continu l'état des yeux (ouverts / fermés). |
| F2 | Ignorer les clignements normaux (≈ 100–400 ms). |
| F3 | Niveau 1 (avertissement) : yeux fermés ≥ 1,5 s → LED + bips intermittents. |
| F4 | Niveau 2 (alarme) : yeux fermés ≥ 3 s → buzzer continu + vibreur. |
| F5 | L'alarme de niveau 2 reste active jusqu'à acquittement (bouton). |
| F6 | Journaliser les événements sur le port série (tests, calibration). |
| F7 | (Option) Afficher l'état sur un écran LCD I2C 16×2. |
| F8 | (Option) Commander un relais (ex. feux de détresse / ralentissement). |

### Exigences de la version 2

| Réf. | Exigence |
|---|---|
| F9 | Détecter par caméra et IA : yeux fermés (EAR), bâillements (MAR), tête qui tombe, PERCLOS. |
| F10 | Calibrer automatiquement le seuil de fermeture des yeux pour chaque conducteur. |
| F11 | Fusionner IR et IA ; se replier sur l'IR si l'IA ne répond plus (> 2 s). |
| F12 | Niveau 3 (arrêt sécurisé) : inattention ≥ 5 s → décélération progressive jusqu'à l'arrêt de la maquette + feux de détresse. |
| F13 | Envoyer un SMS d'urgence avec la position GPS lors d'un arrêt sécurisé. |
| F14 | Calculer un score de fatigue (bâillements, PERCLOS, avertissements) ; conseiller une pause et abaisser les seuils. |
| F15 | Autoriser le redémarrage uniquement véhicule arrêté, yeux ouverts, appui long de 3 s. |

## 3. Contraintes non fonctionnelles

- Temps de réaction < 100 ms après dépassement d'un seuil.
- Alimentation 5 V (USB ou allume-cigare 12 V → régulateur 5 V).
- Coût total du prototype réduit (< 30 € indicatif).
- Porté confortable (capteur fixé sur une monture de lunettes).
- Code non bloquant (`millis()`), seuils facilement configurables.

## 4. Architecture

```
 [Capteur IR clignement] --> [Arduino Uno] --> [LED d'alerte]
                                   |  |-----> [Buzzer]
         [Bouton reset] ---------->|  |-----> [Vibreur (via transistor)]
                                   |--------> [Moniteur série / LCD (option)]
```

## 5. Planning prévisionnel

| Phase | Tâches | Durée indicative |
|---|---|---|
| 1 | Étude bibliographique, état de l'art | 2 semaines |
| 2 | Cahier des charges, choix des composants | 1 semaine |
| 3 | Prototype breadboard + firmware de base | 2 semaines |
| 4 | Tests, calibration des seuils | 2 semaines |
| 5 | Intégration (lunettes, boîtier) | 1 semaine |
| 6 | Rédaction du rapport, préparation soutenance | 2 semaines |

## 6. Plan de test

1. Clignements volontaires rapides → aucune alerte.
2. Yeux fermés 2 s → avertissement niveau 1 uniquement.
3. Yeux fermés 4 s → alarme niveau 2, maintenue après réouverture.
4. Appui sur le bouton → arrêt de l'alarme.
5. Conditions de lumière variées (jour, nuit, soleil direct) → vérifier la fiabilité du capteur IR.
6. (v2) Yeux fermés 6 s → arrêt progressif de la maquette en ~4 s, feux de détresse, SMS reçu avec lien GPS.
7. (v2) Bâillements répétés → message « Faites une pause » et seuils abaissés.
8. (v2) Débrancher le module IA → message « IA perdue », le capteur IR continue à fonctionner.
9. (v2) Tête penchée en avant > 20° pendant 3 s → alarme.

## 7. Livrables

- Prototype fonctionnel
- Code source documenté (ce dépôt)
- Schéma de câblage
- Rapport de projet et présentation de soutenance
