# Câblage ESP32 droit

Ce document présente les câblages entre l'ESP32 et le MPU6050 dans le capteur de droite.

## MPU6050

| Broche MPU6050 | Broche ESP32 |
|---|---|
| SDA | A4 |
| SCL | A5 |

## Remarques

- Communication I2C avec le MPU6050.
- Vitesse I2C utilisée : 400 kHz.
- Adresse I2C du capteur : 0x68.

## Schéma du montage

![Schéma de câblage ESP32 droit](Montage_ESP32_Droit.png)
