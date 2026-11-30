# Câblage ESP32 gauche

Ce document présente les connexions entre l'ESP32, le MPU6050 et le GPS NEO-M8N.

## MPU6050

| Broche MPU6050 | Broche ESP32 |
|---|---|
| SDA | GPIO 22 |
| SCL | GPIO 23 |

## GPS NEO-M8N

| Broche GPS | Broche ESP32 |
|---|---|
| TX | GPIO 16 (RX2) |
| RX | GPIO 17 (TX2) |

## Remarques

- Communication I2C avec le MPU6050.
- Communication UART2 avec le GPS.
- Vitesse I2C utilisée : 400 kHz.
- Vitesse série GPS utilisée : 9600 bauds.

## Schéma du montage

![Schéma de câblage ESP32 gauche](Montage_ESP32_Left.png)
