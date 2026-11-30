
# Développement logiciel

Ce dossier regroupe les programmes développés pour le fonctionnement du système Ski Coach.

## Organisation

- `ESP32_Left/` : programme du module électronique gauche.
- `ESP32_Right/` : programme du module électronique droit.
- `Bluetooth/` : développement de la communication sans fil BLE.
- `Data_Processing/` : traitement et exploitation des données collectées.

## Fonctionnalités

Le développement logiciel vise à permettre :

- L'acquisition des données des capteurs MPU6050.
- La récupération des coordonnées GPS sur le module gauche.
- Le traitement des mesures d'accélération et de rotation.
- La transmission des données par Bluetooth Low Energy.
- L'exploitation des données pour analyser les performances du skieur.

## Environnement de développement

- Arduino IDE
- Langage C++
- ESP32
- Bibliothèques dédiées aux capteurs et au GPS
