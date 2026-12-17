
# SKI COACH

## Présentation du projet

Ski Coach est un projet de développement d'un système embarqué destiné à mesurer et analyser les performances d'un skieur.

L'objectif est de concevoir un dispositif électronique capable de collecter des données lors de la pratique du ski afin de mieux comprendre les mouvements et la technique du skieur.

Le système repose sur deux modules électroniques indépendants, fixés au niveau des chaussures de ski.

## Objectifs du projet

- Mesurer les mouvements et les accélérations de chaque pied.
- Analyser les rotations et l'orientation des chaussures.
- Collecter des données GPS pour suivre les déplacements.
- Transmettre les données sans fil.
- Exploiter les mesures pour évaluer les performances du skieur.
- Développer à terme un système de retour d'information destiné au skieur.

## Architecture du système

Le dispositif est composé de deux modules indépendants :

### Module gauche
- ESP32
- Capteur inertiel MPU6050
- Module GPS NEO-M8N

### Module droit
- ESP32
- Capteur inertiel MPU6050

Les deux modules permettent de mesurer indépendamment les mouvements de chaque pied.

Une communication sans fil Bluetooth Low Energy (BLE) est prévue pour transmettre les données et permettre leur exploitation sur un ordinateur ou un téléphone.

## Matériel utilisé

| Composant | Fonction |
|---|---|
| ESP32-S3 nano | Microcontrôleur |
| MPU6050 | Mesure des accélérations et rotations |
| GPS NEO-M8N | Géolocalisation |
| Batterie LiPo | Alimentation autonome |

## Développement

Le projet comprend plusieurs étapes :

1. Étude des composants électroniques.
2. Mise en place et programmation des capteurs.
3. Acquisition des données avec les ESP32.
4. Développement de la communication sans fil.
5. Conception des boîtiers électroniques.
6. Tests et validation du système.
7. Analyse des données et développement des fonctionnalités de suivi des performances.

## Organisation du dépôt

Le dépôt GitHub regroupe les différents éléments du projet :

- `hardware/` : conception électronique et matérielle.
- `software/` : programmes et développement logiciel.
- `tests/` : essais et validation du système.
- `documentation/` : documentation technique et ressources.
- `app/` : application web et application téléphone.

## État d'avancement

Projet en cours de développement.

Les prochaines étapes concernent notamment la finalisation des modules électroniques, la conception des boîtiers et les essais sur le terrain.

