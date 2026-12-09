# Composants et câblage — Version 2

La v2 utilise une **Arduino Mega 2560** (3 ports série matériels : IA par USB,
GSM et GPS). La v1 (Arduino Uno) reste décrite dans
[`composants-et-cablage.md`](composants-et-cablage.md).

## Composants supplémentaires

| Qté | Composant | Rôle |
|---|---|---|
| 1 | Arduino Mega 2560 | Microcontrôleur (remplace l'Uno) |
| 1 | Raspberry Pi 4 + caméra (ou un PC portable avec webcam) | Module IA |
| 1 | Châssis de voiture miniature 2 roues motrices + 2 moteurs DC | Maquette du véhicule |
| 1 | Pont en H L298N | Commande des moteurs |
| 2 | LED orange + résistances 220 Ω | Feux de détresse |
| 1 | Module GSM SIM800L + carte SIM | SMS d'urgence |
| 1 | Module GPS NEO-6M | Position |
| 1 | Écran LCD 16×2 avec module I2C | Affichage |
| 1 | Batterie 7,4 V (2× 18650) | Alimentation moteurs |
| 1 | Régulateur abaisseur (LM2596) réglé à 4,0 V | Alimentation SIM800L |

## Brochage Arduino Mega

| Broche | Élément |
|---|---|
| USB | Raspberry Pi / PC (module IA), 115200 bauds |
| D2 | Capteur IR (OUT) |
| D3 | Bouton (autre patte → GND) |
| D7 | LED rouge d'alerte |
| D8 | Buzzer actif |
| D9 | Vibreur (via 2N2222, comme la v1) |
| D10 / D22 / D24 | L298N ENA / IN1 / IN2 (moteur gauche) |
| D11 / D26 / D28 | L298N ENB / IN3 / IN4 (moteur droit) |
| D30 / D32 | Feux de détresse gauche / droite |
| D16 (TX2) / D17 (RX2) | SIM800L RX / TX |
| D14 (TX3) / D15 (RX3) | GPS RX / TX |
| D20 (SDA) / D21 (SCL) | LCD I2C |

## Points d'attention

- **SIM800L** : alimentation 3,7–4,2 V capable de 2 A en pointe (jamais le
  5 V de l'Arduino). Mettre un pont diviseur (ex. 10 kΩ / 20 kΩ) sur la
  ligne TX2 de la Mega → RX du SIM800L (logique 2,8 V).
- **L298N** : batterie 7,4 V sur `12V`, **GND commun** avec l'Arduino ;
  retirer les cavaliers ENA/ENB pour piloter la vitesse en PWM.
- **LCD** : adresse I2C 0x27 ou 0x3F selon le module (modifiable dans le code).
- Renseigner le numéro d'urgence dans `EMERGENCY_NUMBER`.

## Bibliothèques Arduino

- `LiquidCrystal_I2C` (Frank de Brabander) — via le gestionnaire de
  bibliothèques de l'IDE Arduino. Les autres fonctions n'ont besoin
  d'aucune bibliothèque externe.
