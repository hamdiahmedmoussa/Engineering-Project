"""Module IA de détection de somnolence par caméra.

Driver Drowsiness Alert System v2 - Projet de fin d'année - Eng. Hamda Abdi

Le script analyse le visage du conducteur (MediaPipe Face Mesh, 468 points) :
  * yeux fermés      -> EAR (Eye Aspect Ratio) sous un seuil calibré
  * bâillements      -> MAR (Mouth Aspect Ratio) élevé pendant > 0,8 s
  * tête qui tombe   -> angle de la tête (solvePnP) qui s'écarte de > 20°
                        ou visage qui disparaît de l'image
  * fatigue globale  -> PERCLOS (% du temps yeux fermés sur 60 s)
et envoie l'état à l'Arduino ~15 fois par seconde par le port USB.

Exemples :
    python drowsiness_detector.py --port COM3          (Windows)
    python drowsiness_detector.py --port /dev/ttyACM0  (Linux / Raspberry Pi)
    python drowsiness_detector.py --no-serial          (démo sans Arduino)
"""
import argparse
import sys
import time

import cv2
import numpy as np

import drowsiness_metrics as dm

try:
    import mediapipe as mp
except ImportError:  # message clair si l'installation est incomplète
    sys.exit("MediaPipe manquant : pip install -r requirements.txt")

YAWN_MAR = 0.6          # seuil d'ouverture de bouche
YAWN_MIN_S = 0.8        # durée minimale d'un bâillement
HEAD_ANGLE_DEG = 20.0   # écart d'angle de tête considéré comme "tête tombée"
FACE_LOST_S = 1.0       # visage absent -> considéré comme inattentif
SEND_PERIOD_S = 1 / 15  # fréquence d'envoi vers l'Arduino
LEVEL_NAMES = ["NORMAL", "ATTENTION", "ALARME", "ARRET SECURISE"]


def landmarks_to_pixels(face_landmarks, width, height):
    return np.array([(p.x * width, p.y * height) for p in face_landmarks.landmark])


def head_pitch(points, width, height):
    """Angle de tangage (haut/bas) de la tête en degrés, via solvePnP."""
    image_points = points[dm.HEAD_POSE_POINTS].astype(np.float64)
    focal = width
    camera = np.array([[focal, 0, width / 2], [0, focal, height / 2], [0, 0, 1]], dtype=np.float64)
    ok, rvec, _ = cv2.solvePnP(dm.HEAD_MODEL_3D, image_points, camera, np.zeros((4, 1)),
                               flags=cv2.SOLVEPNP_ITERATIVE)
    if not ok:
        return None
    rotation, _ = cv2.Rodrigues(rvec)
    angles, *_ = cv2.RQDecomp3x3(rotation)
    return float(angles[0])


def open_serial(port, baud):
    import serial  # pyserial
    link = serial.Serial(port, baud, timeout=0)
    time.sleep(2.0)  # l'Arduino redémarre à l'ouverture du port
    return link


def draw_overlay(frame, lines, alert):
    color = (0, 0, 255) if alert else (0, 200, 0)
    for i, text in enumerate(lines):
        cv2.putText(frame, text, (10, 25 + 25 * i), cv2.FONT_HERSHEY_SIMPLEX, 0.6, color, 2)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--port", help="port série de l'Arduino (ex. COM3, /dev/ttyACM0)")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--camera", type=int, default=0, help="index de la caméra")
    parser.add_argument("--no-serial", action="store_true", help="démo sans Arduino")
    parser.add_argument("--headless", action="store_true", help="sans fenêtre (Raspberry Pi sans écran)")
    args = parser.parse_args()

    if not args.no_serial and not args.port:
        parser.error("indiquer --port, ou --no-serial pour une démo sans Arduino")
    link = None if args.no_serial else open_serial(args.port, args.baud)

    cap = cv2.VideoCapture(args.camera)
    if not cap.isOpened():
        sys.exit(f"Impossible d'ouvrir la caméra {args.camera}")

    calib = dm.Calibrator(duration_s=3.0)
    perclos = dm.PerclosTracker(window_s=60.0)
    yawn_detector = dm.DurationDetector(YAWN_MIN_S)
    closed_since = None
    last_face = time.monotonic()
    last_send = 0.0
    arduino_level = 0
    rx_buffer = b""

    print("Calibration : regardez la route, yeux ouverts, pendant 3 secondes...")
    face_mesh = mp.solutions.face_mesh.FaceMesh(
        max_num_faces=1, refine_landmarks=True,
        min_detection_confidence=0.5, min_tracking_confidence=0.5)

    try:
        while True:
            ok, frame = cap.read()
            if not ok:
                print("Image caméra perdue")
                break
            now = time.monotonic()
            h, w = frame.shape[:2]
            result = face_mesh.process(cv2.cvtColor(frame, cv2.COLOR_BGR2RGB))

            eyes_closed = yawning = head_down = False
            ear = mar = pitch = None
            if result.multi_face_landmarks:
                last_face = now
                pts = landmarks_to_pixels(result.multi_face_landmarks[0], w, h)
                ear = (dm.eye_aspect_ratio(pts[dm.LEFT_EYE]) + dm.eye_aspect_ratio(pts[dm.RIGHT_EYE])) / 2
                mar = dm.mouth_aspect_ratio(pts[dm.MOUTH])
                pitch = head_pitch(pts, w, h)

                if not calib.done(now):
                    if pitch is not None:
                        calib.add(now, ear, pitch)
                    if not args.headless:
                        draw_overlay(frame, ["CALIBRATION... regardez la route"], False)
                        cv2.imshow("Drowsiness AI", frame)
                        if cv2.waitKey(1) & 0xFF == ord("q"):
                            break
                    if calib.done(now):
                        print(f"Calibration OK : seuil EAR = {calib.ear_threshold():.3f}, "
                              f"tete = {calib.pitch_baseline():.1f} deg")
                    continue

                eyes_closed = ear < calib.ear_threshold()
                yawning = yawn_detector.update(now, mar > YAWN_MAR)
                if pitch is not None:
                    head_down = dm.angle_difference(pitch, calib.pitch_baseline()) > HEAD_ANGLE_DEG
            else:
                yawn_detector.update(now, False)
                # Visage absent (tête tombée, regard ailleurs) après calibration
                head_down = calib.done(now) and now - last_face > FACE_LOST_S

            if not calib.done(now):
                continue

            p = perclos.update(now, eyes_closed)
            inattentive = eyes_closed or head_down
            closed_since = (closed_since or now) if inattentive else None
            closed_for = now - closed_since if closed_since else 0.0

            # Envoi vers l'Arduino
            if link and now - last_send >= SEND_PERIOD_S:
                link.write(dm.format_frame(eyes_closed, yawning, head_down, p).encode())
                last_send = now
            # Lecture des messages de l'Arduino ("# ..." = journal, "LVL,n" = niveau)
            if link and link.in_waiting:
                rx_buffer += link.read(link.in_waiting)
                *lines, rx_buffer = rx_buffer.split(b"\n")
                for raw in lines:
                    line = raw.decode(errors="ignore").strip()
                    if line.startswith("LVL,"):
                        arduino_level = int(line[4:] or 0)
                    elif line:
                        print("Arduino", line)

            if not args.headless:
                fmt = lambda v: "--" if v is None else f"{v:.2f}"
                lines = [
                    f"EAR {fmt(ear)} (seuil {calib.ear_threshold():.2f})  MAR {fmt(mar)}",
                    f"Tete {fmt(pitch)} deg  PERCLOS {p:.0f}%",
                    f"Yeux {'FERMES' if eyes_closed else 'ouverts'}  "
                    f"{'BAILLEMENT ' if yawning else ''}{'TETE ' if head_down else ''}",
                    f"Inattention : {closed_for:.1f} s",
                ]
                if link:
                    lines.append(f"Arduino : {LEVEL_NAMES[min(arduino_level, 3)]}")
                elif closed_for >= 1.5:
                    lines.append("SOMNOLENCE !")
                draw_overlay(frame, lines, closed_for >= 1.5 or arduino_level > 0)
                cv2.imshow("Drowsiness AI", frame)
                if cv2.waitKey(1) & 0xFF == ord("q"):
                    break
    finally:
        face_mesh.close()
        cap.release()
        cv2.destroyAllWindows()
        if link:
            link.close()


if __name__ == "__main__":
    main()
