# Câblage ESP32 droit

Ce document présente les connexions entre l'ESP32 droit et le MPU6050.

## MPU6050

| Broche MPU6050 | Broche ESP32 |
|---|---|
| SDA | GPIO 22 |
| SCL | GPIO 23 |

## Remarques

- Communication I2C avec le MPU6050.
- Vitesse I2C utilisée : 400 kHz.
- Adresse I2C du capteur : 0x68.

## Schéma du montage

![Schéma de câblage ESP32 droit](Montage_ESP32_Right.png)
