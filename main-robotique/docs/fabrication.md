# Fabrication de la main

> **Statut :** procédure prévue, pas encore réalisée. À compléter au fur et à mesure avec ce qui a
> vraiment été fait, les problèmes rencontrés et des photos (dossier `docs/photos/`).

## 1. Les pièces 3D

La main et l'avant-bras viennent du robot open source **InMoov** (Gaël Langevin). Licence
Creative Commons BY-NC : usage non commercial autorisé, en citant l'auteur. Les fichiers se
téléchargent sur le site d'InMoov, partie main et avant-bras (main droite).

Avant d'imprimer, **vérifier dans les instructions d'InMoov** les dimensions des servos prévues :
si nos servos diymore sont plus gros ou plus petits, il faudra adapter leur support dans l'avant-bras.

### Réglages d'impression conseillés

| Réglage | Valeur | Pourquoi |
|---|---|---|
| Matière | **PETG** | Le PLA ramollit vers 55-60 °C (voiture ou soleil à Djibouti) |
| Hauteur de couche | 0,2 mm | Bon compromis précision / temps |
| Parois | 3 | Solidité autour des axes et des canaux des fils |
| Remplissage | 30 % | Assez solide, reste léger |
| Supports | Seulement si la pièce en a besoin | Les supports dans les canaux des fils sont difficiles à enlever |

**Commencer par un seul doigt** (l'index) pour valider l'imprimante, les tolérances et le passage du fil
avant d'imprimer toute la main.

## 2. Assemblage d'un doigt

1. Nettoyer les pièces : enlever les fils de plastique, ébavurer les trous.
2. Vérifier que le fil de pêche passe librement dans tout le canal (le pousser avec un fil de fer fin).
3. Monter les phalanges avec leurs axes (filament 3 mm ou vis M3). Elles doivent pivoter **sans point dur** :
   chaque frottement ici est de la force perdue pour saisir.
4. Passer le fil de fermeture sous le doigt et le nouer au bout (nœud solide + une goutte de colle).
5. Retour : élastique sur le dessus, ou 2ᵉ fil (méthode InMoov).

## 3. L'avant-bras et les servos

1. Fixer les 5 servos dans l'avant-bras.
2. **Avant d'attacher les fils**, brancher l'électronique et calibrer chaque servo à vide :
   le servo doit tourner sur toute la course voulue sans forcer.
3. Placer chaque servo en position « ouvert » (0 %), puis attacher son fil à la poulie, doigt tendu,
   fil juste tendu sans être tiré.
4. Avec deux fils par doigt : enrouler le fil de fermeture et celui d'ouverture en sens inverse sur la même poulie.

## 4. Calibration finale (programme)

Avec le programme `main_robotique_pca9685` et le moniteur série :

1. `c` pour entrer en calibration, puis le numéro du doigt (`0` pouce … `4` auriculaire).
2. Ajuster avec `z`/`e` (1°) jusqu'à ce que le doigt soit bien tendu, fil juste tendu → `o`.
3. Avancer degré par degré jusqu'au doigt plié ; **s'arrêter dès que le fil est tendu** → `f`.
4. Recommencer pour chaque doigt, puis `w` pour enregistrer et `q` pour quitter.
5. Vérifier : à 0 % et à 100 %, aucun servo ne doit bourdonner (un servo qui bourdonne force).

## 5. Problèmes fréquents

| Problème | Cause probable | Solution |
|---|---|---|
| Le doigt ne se tend pas complètement | Élastique trop faible, frottement | Élastique plus fort, ou 2ᵉ fil ; poncer les points durs |
| Le servo bourdonne au repos | Il force en butée | Recalibrer l'angle de ce doigt |
| Le fil glisse sur la poulie | Nœud mal serré | Bloquer le fil avec une vis sur la poulie |
| La main tremble en mode manuel | Bruit des potentiomètres | Diminuer `LISSAGE` (0,1) ou augmenter `ZONE_MORTE` |
| L'ESP32 redémarre quand les doigts bougent | Chute de tension, masses mal reliées | Vérifier GND communs, condensateur 1000 µF, alimentation séparée |
