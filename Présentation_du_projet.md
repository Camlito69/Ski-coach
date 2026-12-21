
# SKI COACH

## Présentation du projet

Tout mon projet par d'une semaine de ski à la Plagne avec des conditions formidables. Le matin, j'étais en cours avec moniteur pour me donner des conseils et améliorer mon carving et mon ski en général. Cependant, je skiais seule l'après-midi et j'avais du mal à savoir si je skiais correctement et si j'appliquais correctement les conseils reçus le matin. 

 
Dans un premier temps, j'utilisais des applications (comme "slopes") qui donnent la vitesse max, le nombre de kilomètres de pistes parcourus, le nombre de pistes ... Tout d'abord, je doutais fortement sur certaines informations données par l'applications (des vitesses bien trop élevées par rapport à la vérité par exemple). De plus, je voulais de vrais conseils et une vraie analyse précise de ma façon de skier, pas des informations fausses et générales. 

 
Dans un second temps, j'ai eu à Noel des capteurs Carv. Ce sont des capteurs ultraprécis que l'on accroche aux chaussures de ski. Ils sont reliés à une application qui nous communique des informations sur comment nous skions de manière extrêmement précise. Elle est aussi agrémentée d'un coach IA, j'obtiens donc des conseils sur comment m'améliorer avec des exercices concrets et une vue de ma progression. Ces capteurs sont excellents, les données étaient fiables, un produit qui m'a fortement inspiré. 

 
C'est de là qu'est venu mon idée de créer mes propres capteurs ski coach. Je voulais comprendre comment ils fonctionnaient, quelles informations m'étaient vraiment utiles, comment des vitesses, des accélérations et des rotations pouvaient être transformées en véritable données pour progresser en ski.  

 
Mes objectifs sont de récolter les informations nécessaires à partir d'un capteur, à taille optimisée, accroché sur la chaussure de ski. Ils doivent être résistant aux températures très froides (jusqu'à -15°C). La coque extérieure doit être robustes pour protéger les composants de l'humidité de la neige et des chocs dû aux possibles chutes du skieur. Je veux ensuite que les capteurs transmettent les informations en Bluetooth au téléphone ou à l'ordinateur sur lequel il y a une application qui affiche les données. L'application doit être codée correctement et doit afficher des données claires et utilisables pour que l'utilisateur puisse progresser réellement en ski.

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
