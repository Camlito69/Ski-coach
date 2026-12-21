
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
- Afficher ces données dans une application web ou mobile
- Développer à terme un système de retour d'information destiné au skieur.

## Architecture du système

Le dispositif est composé de deux modules indépendants :

### Module gauche
- ESP32-S3 nano
- Capteur inertiel MPU6050
- Module GPS NEO-M8N

### Module droit
- ESP32-S3 nano
- Capteur inertiel MPU6050

Les deux modules permettent de mesurer indépendamment les mouvements de chaque pied. Une communication sans fil Bluetooth Low Energy (BLE) permet de transmettre les données et les exploiter sur un ordinateur ou un téléphone.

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

## Organisation du GitHub

Le GitHub regroupe les différents éléments du projet :

- `hardware/` : conception électronique et matérielle.
- `software/` : programmes et développement logiciel.
- `tests/` : essais et validation du système.
- `documentation/` : documentation technique des composants et ressources.
- `app/` : application web et application téléphone.

## État d'avancement

Actuellement, les capteurs acquièrent correctement les mesures, les envoient par Bluetooth en temps réel à l'appareil qui a l'application ouverte. Nous pouvons observer les variations des mesures dans l'application et ces variations correspondent à la réalité. 

Il reste maintenant à modéliser le boitier V0 en choisissant l'emplacement exact des capteurs. Une fois cela fait, il faudra peut-être adapter les ax, ay, az et autres mesures dans le code de l'application qui calcule par exemple l'angle de la prise de carre. 

Ensuite, j'aimerais trouver une façon de stocker ces données le temps d'une piste pour pouvoir les analyser sur le télésiège car actuellement j'ai que de l'instantané.  

Enfin, j'aimerais modéliser un boitier V1 où l'on pourrait ajouter un interrupteur on/off et un accès facile pour charger la batterie. 
En bonus, s'il me reste du temps à la fin du second semestre, j'aimerais que le capteur comprenne quand je suis sur une remontée et quand je suis sur une piste de manière à ce qu'il stocke les données pistes par pistes et que je puis analyser le tout le soir.
