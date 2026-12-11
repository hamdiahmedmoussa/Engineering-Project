# Matériel de la main robotique

Les prix réellement payés sont à compléter à la réception (colonne « Prix payé »), pour le budget final du rapport.

## Électronique

| Pièce | Qté | Caractéristiques utiles | Rôle | Prix payé |
|---|---|---|---|---|
| Kit ESP32 Elegoo | 1 | ESP32, breadboards, fils, 1 servo SG90, 1 potentiomètre 10 kΩ | Cerveau, premiers essais avec le SG90 | à compléter |
| PCA9685 (pack de 3) | 1 utilisée | 16 sorties PWM, I²C (adresse 0x40), résolution 12 bits | Génère les signaux de tous les servos du bras | à compléter |
| Servo diymore « 15 kg digital » | 6 | Engrenages métal, 180°, impulsions 500-2500 µs, 9 kg·cm à 4,8 V, 15 kg·cm à 6 V | 5 doigts + poignet | à compléter |
| Potentiomètre B10K linéaire | 10 | Rotatif, axe cranté 6 mm, pattes à souder (pas pour breadboard) | Commande manuelle des doigts | à compléter |
| Condensateur 1000 µF / 10 V | 1 | Sur le bornier V+ / GND du PCA9685 | Absorbe les pics de courant | à compléter |

## Alimentation

| Pièce | Caractéristiques | Remarque |
|---|---|---|
| TopChargeur 6 V / 6 A (36 W) | Fiche 5,5 × 2,5 mm | Suffit pour la main si aucun servo ne force en butée (bien calibrer). Une 6 V / 10 A serait mieux ; le bras complet demandera plus. |
| Adaptateur jack → bornier | **5,5 × 2,5 mm** (pas 5,5 × 2,1) | Relie l'alimentation au bornier du PCA9685 |
| Interrupteur | Sur le + de l'alimentation des servos | Arrêt d'urgence (fablab) |

### Matériel refusé

| Pièce | Pourquoi |
|---|---|
| Chargeur de batterie de voiture | Tension non régulée, mode « repair » qui envoie des impulsions : dangereux pour les servos |
| Alimentation Ledmo 12 V | Les servos acceptent au plus 6-7,4 V : ils grilleraient |
| Module d'alimentation pour breadboard du kit | Quelques centaines de mA : bien trop faible |
| Pile 9 V | Trop faible, et tension trop élevée |

## Mécanique

| Pièce | Qté | Rôle | Source |
|---|---|---|---|
| Filament PETG | ~1 kg | Doigts, paume, avant-bras | À acheter (imprimante du fablab à confirmer) |
| Fil de pêche tressé 20-30 kg | ~5 m | Tendons | Fablab |
| Élastiques (ou 2ᵉ fil par doigt) | 5 | Retour des doigts | Fablab |
| Vis M3 + écrous, ou filament 3 mm | — | Axes des articulations, fixation des servos | À prévoir |
| Fils Dupont | — | Câblage | Fablab |

## Plus tard

| Pièce | Rôle |
|---|---|
| 5 capteurs de flexion + gant | Gant de commande |
| 2ᵉ ESP32 | Sur le gant, envoie les mesures sans fil (ESP-NOW) |
| Boutons pour potentiomètres | Confort |
| Multimètre, fer à souder | Mesures, soudure des potentiomètres |
