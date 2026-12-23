
# Conception matérielle

Ce dossier regroupe les éléments liés à la conception électronique et mécanique du système Ski Coach.

## Organisation

- `ESP32_Gauche/` : composants et montage du module gauche.
- `ESP32_Droit/` : composants et montage du module droit.
- `Modelisation/` : conception des boîtiers de protection des composants. (pour l'instant vide)

## Architecture électronique

Le système repose sur deux modules indépendants :

**Module gauche :**
- ESP32-S3 nano
- MPU6050
- GPS NEO-M8N

**Module droit :**
- ESP32-S3 nano
- MPU6050

Chaque module dispose de son propre microcontrôleur afin d'assurer l'acquisition indépendante des données.
