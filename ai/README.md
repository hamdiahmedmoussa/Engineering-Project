# Module IA — détection de somnolence par caméra

Analyse le visage du conducteur et envoie l'état à l'Arduino (v2).
Fonctionne sur un **PC portable avec webcam** (idéal pour la démo) ou un
**Raspberry Pi 4** avec caméra.

## Installation

Python 3.9 à 3.12 :

```bash
cd ai
python -m venv .venv
# Windows : .venv\Scripts\activate   |  Linux / Pi : source .venv/bin/activate
pip install -r requirements.txt
```

## Utilisation

```bash
# Démo seule (sans Arduino) : affiche EAR, MAR, angle de tête, PERCLOS
python drowsiness_detector.py --no-serial

# Avec l'Arduino Mega branché en USB
python drowsiness_detector.py --port COM3           # Windows
python drowsiness_detector.py --port /dev/ttyACM0   # Linux / Raspberry Pi
```

Au démarrage, **regarder la caméra yeux ouverts pendant 3 s** (calibration).
Touche `q` pour quitter. Ajouter `--headless` sur un Pi sans écran.

## Protocole série (115200 bauds)

| Sens | Trame | Signification |
|---|---|---|
| IA → Arduino | `S,<yeux>,<baillement>,<tete>,<perclos>` | ex. `S,1,0,0,12` = yeux fermés, PERCLOS 12 % |
| Arduino → IA | `LVL,<n>` | niveau d'alerte 0..3 |
| Arduino → IA | `# texte` | message de journal (affiché dans la console) |

## Tests

```bash
python -m pytest tests
```

Les calculs (EAR, MAR, PERCLOS, calibration) sont dans
`drowsiness_metrics.py` et testés sans caméra.
