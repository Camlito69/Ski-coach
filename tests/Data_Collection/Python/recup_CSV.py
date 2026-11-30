import serial
import csv
from datetime import datetime

# Configuration
PORT = "COM4"
BAUDRATE = 115200

filename = "ski_coach_" + datetime.now().strftime("%Y%m%d_%H%M%S") + ".csv"

ser = serial.Serial(PORT, BAUDRATE, timeout=2)

print("Connexion à l'ESP32...")
print("En attente des données...")

with open(filename, "w", newline="", encoding="utf-8") as file:

    writer = csv.writer(file)

    # Attendre l'en-tête envoyé par l'ESP32
    while True:
        line = ser.readline().decode("utf-8", errors="ignore").strip()

        if line.startswith("time_ms,"):
            writer.writerow(line.split(","))
            print("Enregistrement démarré !")
            break

    try:
        while True:
            line = ser.readline().decode("utf-8", errors="ignore").strip()

            if line:
                values = line.split(",")

                if len(values) == 15:
                    writer.writerow(values)

    except KeyboardInterrupt:
        print("\nArrêt de l'enregistrement.")

ser.close()

print("Fichier créé :", filename)
