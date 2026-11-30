
# Conception matérielle

Ce dossier regroupe les éléments liés à la conception électronique et mécanique du système Ski Coach.

## Organisation

- `ESP32_Left/` : composants et montage du module gauche.
- `ESP32_Right/` : composants et montage du module droit.
- `Enclosure/` : conception des boîtiers de protection des composants.

## Architecture électronique

Le système repose sur deux modules indépendants :

**Module gauche :**
- ESP32 DevKit V1
- MPU6050
- GPS NEO-M8N

**Module droit :**
- ESP32 DevKit V1
- MPU6050

Chaque module dispose de son propre microcontrôleur afin d'assurer l'acquisition indépendante des données.
