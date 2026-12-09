import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import drowsiness_metrics as dm  # noqa: E402


def eye(opening):
    # p1 et p4 = coins (largeur 10), p2/p3 en haut, p5/p6 en bas
    return [(0, 0), (3, opening / 2), (7, opening / 2), (10, 0), (7, -opening / 2), (3, -opening / 2)]


def test_ear_open_vs_closed():
    assert dm.eye_aspect_ratio(eye(3.0)) == 0.3
    assert dm.eye_aspect_ratio(eye(0.5)) < 0.1


def test_mar_yawn():
    closed = [(0, 0), (10, 0), (5, 0.5), (5, -0.5), (3, 0.5), (3, -0.5), (7, 0.5), (7, -0.5)]
    yawn = [(0, 0), (10, 0), (5, 4), (5, -4), (3, 4), (3, -4), (7, 4), (7, -4)]
    assert dm.mouth_aspect_ratio(closed) < 0.2
    assert dm.mouth_aspect_ratio(yawn) > 0.6


def test_perclos_window():
    p = dm.PerclosTracker(window_s=10)
    for i in range(100):
        p.update(i * 0.1, i % 5 == 0)   # 20 % fermé
    assert abs(p.value() - 20.0) < 1.5
    for i in range(100, 300):
        p.update(i * 0.1, False)        # les anciens échantillons sortent
    assert p.value() == 0.0


def test_duration_detector():
    d = dm.DurationDetector(1.0)
    assert not d.update(0.0, True)
    assert not d.update(0.5, True)
    assert d.update(1.0, True)
    assert not d.update(1.1, False)


def test_calibration_threshold():
    c = dm.Calibrator(duration_s=1.0)
    for i in range(30):
        c.add(i * 0.05, 0.30, 10.0)
    assert c.done(1.5)
    assert abs(c.ear_threshold() - 0.21) < 1e-9
    assert c.pitch_baseline() == 10.0


def test_angle_difference_wraps():
    assert dm.angle_difference(170, -170) == 20
    assert dm.angle_difference(10, 30) == 20


def test_frame_format():
    assert dm.format_frame(True, False, True, 12.6) == "S,1,0,1,13\n"
    assert dm.format_frame(0, 0, 0, 150) == "S,0,0,0,100\n"
