# Composants et câblage

## Liste des composants (BOM)

| Qté | Composant | Rôle |
|---|---|---|
| 1 | Arduino Uno R3 (ou Nano) | Microcontrôleur |
| 1 | Capteur IR de clignement des yeux (eye-blink sensor, sortie numérique) | Détection yeux ouverts/fermés |
| 1 | Monture de lunettes | Support du capteur |
| 1 | Buzzer actif 5 V | Alarme sonore |
| 1 | LED rouge + résistance 220 Ω | Alerte visuelle |
| 1 | Moteur vibreur 5 V (type téléphone) | Alerte haptique |
| 1 | Transistor NPN 2N2222 + résistance 1 kΩ + diode 1N4007 | Commande du vibreur |
| 1 | Bouton poussoir | Acquittement de l'alarme |
| 1 | Breadboard + fils Dupont | Prototypage |
| 1 | (Option) LCD 16×2 I2C | Affichage d'état |
| 1 | (Option) Régulateur 12 V → 5 V (allume-cigare) | Alimentation véhicule |

## Brochage

| Arduino | Élément |
|---|---|
| D2 | Sortie (OUT) du capteur IR |
| D3 | Bouton poussoir (autre patte → GND, pull-up interne) |
| D7 | LED (+ résistance 220 Ω vers GND) |
| D8 | Buzzer actif (+), (−) → GND |
| D9 | Base du 2N2222 via 1 kΩ (vibreur entre 5 V et collecteur, diode en parallèle inversée) |
| 5V / GND | Alimentation du capteur, du vibreur, etc. |

## Remarques

- Selon le modèle de capteur IR, la sortie peut être **HIGH** ou **LOW** quand l'œil
  est fermé : ajuster `EYE_CLOSED_LEVEL` dans le firmware après un test au moniteur série.
- Régler le potentiomètre de sensibilité du capteur pour que la LED du module
  change d'état uniquement à la fermeture de la paupière.
