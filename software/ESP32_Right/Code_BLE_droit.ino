
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>

// Bibliotheques Bluetooth BLE
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ==================================================
// CONFIGURATION ESP32 DROIT
// ==================================================

#define SKI_SIDE "SKI_RIGHT"
#define BLE_DEVICE_NAME "SKI_RIGHT"

// MPU6050 : I2C
#define SDA_PIN A4
#define SCL_PIN A5
#define I2C_FREQUENCY 400000

// Frequences
#define LOG_INTERVAL_MS 20
#define BLE_INTERVAL_MS 50

#define SERIAL_BAUD 115200

// ==================================================
// IDENTIFIANTS BLE
// Identiques au boitier gauche
// ==================================================

#define SERVICE_UUID \
"12345678-1234-1234-1234-123456789100"

#define CHARACTERISTIC_UUID \
"12345678-1234-1234-1234-123456789001"

// ==================================================
// OBJETS
// ==================================================

Adafruit_MPU6050 mpu;

BLEServer *pServer = nullptr;
BLECharacteristic *pCharacteristic = nullptr;

bool deviceConnected = false;

// ==================================================
// MESURES MPU6050
// ==================================================

float ax = 0, ay = 0, az = 0;
float gx = 0, gy = 0, gz = 0;
float temperature = 0;

// ==================================================
// TEMPS
// ==================================================

unsigned long lastLog = 0;
unsigned long lastBLE = 0;

// ==================================================
// GESTION CONNEXION BLE
// ==================================================

class MyServerCallbacks : public BLEServerCallbacks {

  void onConnect(BLEServer *server) override {
    deviceConnected = true;
    Serial.println("Telephone connecte !");
  }

  void onDisconnect(BLEServer *server) override {
    deviceConnected = false;
    Serial.println("Telephone deconnecte !");
    BLEDevice::startAdvertising();
    Serial.println("BLE en attente de connexion...");
  }
};

// ==================================================
// DETECTION I2C
// ==================================================

bool checkI2C(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

// ==================================================
// INITIALISATION MPU6050
// ==================================================

bool initMPU() {

  Serial.println("Recherche du MPU6050...");

  if (!checkI2C(0x68)) {
    if (checkI2C(0x69)) {
      Serial.println("MPU detecte a l'adresse 0x69.");
      return false;
    }

    Serial.println("MPU6050 absent sur 0x68 et 0x69.");
    return false;
  }

  if (!mpu.begin(0x68, &Wire)) {
    Serial.println("Echec initialisation MPU6050.");
    return false;
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_1000_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

  Serial.println("MPU6050 initialise avec succes !");
  return true;
}

// ==================================================
// INITIALISATION BLE
// ==================================================

void initBLE() {

  Serial.println();
  Serial.println("Initialisation Bluetooth BLE...");

  BLEDevice::init(BLE_DEVICE_NAME);
  BLEDevice::setMTU(185);

  // Creation serveur
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Creation service
  BLEService *pService =
    pServer->createService(SERVICE_UUID);

  // Creation caracteristique
  pCharacteristic =
    pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ |
      BLECharacteristic::PROPERTY_NOTIFY
    );

  // Activation notifications
  pCharacteristic->addDescriptor(new BLE2902());

  pCharacteristic->setValue("SKI_RIGHT_READY");

  pService->start();

  // Publicite BLE
  BLEAdvertising *pAdvertising =
    BLEDevice::getAdvertising();

  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);

  BLEDevice::startAdvertising();

  Serial.println("BLE initialise !");
  Serial.println("Nom Bluetooth : SKI_RIGHT");
  Serial.println("En attente du telephone...");
}

// ==================================================
// TRANSMISSION BLE
// ==================================================

void sendBLEData() {

  if (!deviceConnected) return;

  char payload[185];

  int length = snprintf(
    payload,
    sizeof(payload),

    "%s,%lu,"
    "%.3f,%.3f,%.3f,"
    "%.3f,%.3f,%.3f,"
    "%.2f,"
    "%d,%.6f,%.6f,"
    "%.2f,%.2f,%lu,%.2f",

    SKI_SIDE,
    millis(),

    ax, ay, az,
    gx, gy, gz,
    temperature,

    0,       // GPS invalide
    0.0,     // Latitude
    0.0,     // Longitude
    -1.0,    // Altitude indisponible
    -1.0,    // Vitesse indisponible
    0UL,     // Satellites
    -1.0     // HDOP
  );

  if (length <= 0 || length >= (int)sizeof(payload)) {
    Serial.println("Erreur : paquet BLE trop long !");
    return;
  }

  pCharacteristic->setValue(
    (uint8_t*)payload,
    length
  );

  pCharacteristic->notify();
}

// ==================================================
// ENREGISTREMENT SERIE CSV
// ==================================================

void logCSV() {

  Serial.printf(
    "%lu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f,"
    "0,0,0,-1,-1,0,-1\n",

    millis(),
    ax, ay, az,
    gx, gy, gz,
    temperature
  );
}

// ==================================================
// INITIALISATION
// ==================================================

void setup() {

  Serial.begin(SERIAL_BAUD);
  delay(1000);

  Serial.println();
  Serial.println("======================================");
  Serial.println("       SKI COACH - BOITIER DROIT");
  Serial.println("======================================");

  // Initialisation I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(I2C_FREQUENCY);

  // Initialisation MPU
  if (!initMPU()) {

    Serial.println("Verifier les fils et l'alimentation.");

    while (true) {
      delay(1000);
    }
  }

  // Initialisation Bluetooth
  initBLE();

  Serial.println();
  Serial.println("SKI COACH operationnel !");
  Serial.println("Acquisition MPU : 50 Hz");
  Serial.println("Transmission BLE : 20 Hz");

  Serial.println(
    "time_ms,ax,ay,az,gx,gy,gz,temp,"
    "gps_valid,latitude,longitude,altitude,"
    "speed_kmh,satellites,hdop"
  );
}

// ==================================================
// BOUCLE PRINCIPALE
// ==================================================

void loop() {

  unsigned long now = millis();

  // Acquisition MPU toutes les 20 ms
  if (now - lastLog >= LOG_INTERVAL_MS) {

    lastLog = now;

    sensors_event_t accel, gyro, temp;

    mpu.getEvent(&accel, &gyro, &temp);

    ax = accel.acceleration.x;
    ay = accel.acceleration.y;
    az = accel.acceleration.z;

    gx = gyro.gyro.x;
    gy = gyro.gyro.y;
    gz = gyro.gyro.z;

    temperature = temp.temperature;

    // Enregistrement CSV
    logCSV();
  }

  // Transmission BLE toutes les 50 ms
  if (now - lastBLE >= BLE_INTERVAL_MS) {

    lastBLE = now;

    sendBLEData();
  }
}

