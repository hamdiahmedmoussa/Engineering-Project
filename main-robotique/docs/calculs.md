# Calculs de la main

Ces calculs sont des **estimations** pour dimensionner la main. Les hypothèses sont notées ; les essais
(voir `essais.md`) donneront les vraies valeurs, à reporter ici.

## 1. Fluidité

| Grandeur | Calcul | Valeur |
|---|---|---|
| Fréquence de mise à jour | 1 / 20 ms | 50 Hz |
| Pas par mise à jour (vitesse = 2 %) | 2 % × 180° | 3,6° |
| Temps ouvert → fermé | 100 % / 2 % × 20 ms | 1 s |
| Résolution du PCA9685 à 50 Hz | 20 ms / 4096 | 4,9 µs |
| Résolution en angle | 4,9 µs / 2000 µs × 180° | ≈ 0,44° |

À 50 mises à jour par seconde, l'œil ne voit pas les pas : le mouvement paraît continu.
Le bruit de l'ADC de l'ESP32 (quelques %) est éliminé par le lissage et la zone morte de 2 %.

## 2. Force dans un fil

Hypothèses : servo à 6 V, 15 kg·cm au blocage ; en usage continu on garde environ 40 % → **6 kg·cm**.
Rayon de la poulie r = 1,5 cm (**à mesurer** sur la poulie réelle).

T = C / r = 6 kg·cm / 1,5 cm = 4 kgf ≈ **40 N** dans le fil.

### Course du fil

Course = π × r pour un demi-tour (180°) = π × 15 mm ≈ **47 mm**.
Un doigt d'adulte demande environ 40 mm de fil pour se fermer : la course est suffisante.
Si la course mesurée est trop courte, prendre une poulie plus grande (plus de course, moins de force).

## 3. Force au bout d'un doigt

- Pertes : frottement du fil dans les canaux + élastique de retour → on garde environ 50 % → T ≈ 20 N.
- Bras de levier : le fil passe à environ 7 mm de l'axe d'une articulation, alors que le bout du doigt
  est à environ 80 mm de l'articulation de la base.

F ≈ 20 N × 7 / 80 ≈ 1,8 N, soit environ **2 à 3 N par doigt** en appui du bout seul.

## 4. Charge que la main peut tenir

| Prise | Estimation | Raison |
|---|---|---|
| Enveloppante (bouteille) | 300 à 500 g | 4 doigts + pouce entourent l'objet ; la paume porte une partie du poids |
| Pince pouce-index | 100 à 200 g | Seulement 2 doigts, tenue par frottement |
| Suspendue aux doigts recourbés | jusqu'à ~1 kg | La structure des doigts porte l'essentiel du poids |

La limite vient du frottement et du faible bras de levier du fil, pas du servo.
Passer aux 2 fils par doigt (sans élastique) augmente la force disponible.

## 5. Courant consommé

| Situation | Courant estimé (5 servos) |
|---|---|
| Au repos, sans forcer | < 0,5 A |
| Les 5 doigts en mouvement | 2 à 4 A |
| Les 5 servos bloqués en butée | > 10 A : l'alimentation 6 A ne suit pas |

D'où l'importance de la calibration : aucun servo ne doit forcer en butée.
Valeurs à confirmer à l'essai E2 (multimètre en série sur le + de l'alimentation).
