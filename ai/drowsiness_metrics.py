"""Calculs de somnolence (sans caméra) : EAR, MAR, PERCLOS, calibration.

Ce module ne dépend que de numpy pour pouvoir être testé facilement.
"""
from collections import deque

import numpy as np

# Indices des points du maillage facial MediaPipe Face Mesh (468 points)
LEFT_EYE = [362, 385, 387, 263, 373, 380]   # p1..p6
RIGHT_EYE = [33, 160, 158, 133, 153, 144]
MOUTH = [61, 291, 13, 14, 81, 178, 311, 402]  # coins, puis paires haut/bas
# Points utilisés pour estimer l'orientation de la tête (solvePnP)
HEAD_POSE_POINTS = [1, 152, 263, 33, 287, 57]  # nez, menton, yeux, bouche
HEAD_MODEL_3D = np.array([
    (0.0, 0.0, 0.0),          # bout du nez
    (0.0, -330.0, -65.0),     # menton
    (-225.0, 170.0, -135.0),  # coin externe oeil gauche
    (225.0, 170.0, -135.0),   # coin externe oeil droit
    (-150.0, -150.0, -125.0), # coin gauche bouche
    (150.0, -150.0, -125.0),  # coin droit bouche
], dtype=np.float64)


def _dist(a, b):
    return float(np.linalg.norm(np.asarray(a, float) - np.asarray(b, float)))


def eye_aspect_ratio(eye):
    """EAR (Soukupová & Čech, 2016) à partir de 6 points p1..p6.

    EAR = (|p2-p6| + |p3-p5|) / (2 |p1-p4|)
    ~0,25-0,35 oeil ouvert, < 0,2 oeil fermé.
    """
    p1, p2, p3, p4, p5, p6 = eye
    horizontal = _dist(p1, p4)
    if horizontal == 0:
        return 0.0
    return (_dist(p2, p6) + _dist(p3, p5)) / (2.0 * horizontal)


def mouth_aspect_ratio(mouth):
    """MAR : ouverture verticale moyenne / largeur de la bouche.

    > ~0,6 pendant près d'une seconde = bâillement.
    """
    left, right, t1, b1, t2, b2, t3, b3 = mouth
    width = _dist(left, right)
    if width == 0:
        return 0.0
    return (_dist(t1, b1) + _dist(t2, b2) + _dist(t3, b3)) / (3.0 * width)


class PerclosTracker:
    """PERCLOS : pourcentage du temps où les yeux sont fermés sur une fenêtre.

    Indicateur de fatigue reconnu : > 15 % sur une minute = fatigue.
    """

    def __init__(self, window_s=60.0):
        self.window_s = window_s
        self.samples = deque()  # (t, fermé)

    def update(self, t, closed):
        self.samples.append((t, bool(closed)))
        while self.samples and t - self.samples[0][0] > self.window_s:
            self.samples.popleft()
        return self.value()

    def value(self):
        if not self.samples:
            return 0.0
        closed = sum(1 for _, c in self.samples if c)
        return 100.0 * closed / len(self.samples)


class DurationDetector:
    """Vrai seulement si une condition reste vraie au moins `min_s` secondes."""

    def __init__(self, min_s):
        self.min_s = min_s
        self.since = None

    def update(self, t, condition):
        if not condition:
            self.since = None
            return False
        if self.since is None:
            self.since = t
        return t - self.since >= self.min_s


class Calibrator:
    """Calibration au démarrage : le conducteur regarde la route, yeux ouverts.

    Le seuil EAR est adapté à chaque personne (70 % de son EAR normal), ce
    qui est plus fiable qu'un seuil fixe.
    """

    def __init__(self, duration_s=3.0):
        self.duration_s = duration_s
        self.start = None
        self.ears, self.pitches = [], []

    def add(self, t, ear, pitch):
        if self.start is None:
            self.start = t
        self.ears.append(ear)
        self.pitches.append(pitch)

    def done(self, t):
        return self.start is not None and t - self.start >= self.duration_s and len(self.ears) >= 10

    def ear_threshold(self):
        baseline = float(np.median(self.ears))
        return float(np.clip(0.7 * baseline, 0.15, 0.30))

    def pitch_baseline(self):
        return float(np.median(self.pitches))


def angle_difference(a, b):
    """Écart d'angle en degrés, ramené dans [0, 180]."""
    d = abs(a - b) % 360.0
    return 360.0 - d if d > 180.0 else d


def format_frame(eyes_closed, yawning, head_down, perclos):
    """Trame envoyée à l'Arduino : 'S,<yeux>,<baillement>,<tete>,<perclos>'."""
    p = int(round(max(0.0, min(100.0, perclos))))
    return f"S,{int(bool(eyes_closed))},{int(bool(yawning))},{int(bool(head_down))},{p}\n"
