
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>
#include <math.h>

// Bibliotheques BLE ESP32
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ==================================================
// CONFIGURATION ESP32
// ==================================================

// Identification du boitier
#define SKI_SIDE "SKI_LEFT"

// MPU6050 : I2C
#define SDA_PIN 22
#define SCL_PIN 23
#define I2C_FREQUENCY 400000

// GPS NEO-M8N : UART2
#define GPS_ENABLED true
#define GPS_RX_PIN 16
#define GPS_TX_PIN 17
#define GPS_BAUD 9600

// Frequences
#define LOG_INTERVAL_MS 20       // Acquisition MPU : 50 Hz
#define BLE_INTERVAL_MS 50       // Transmission BLE : 20 Hz

#define SERIAL_BAUD 115200

// ==================================================
// IDENTIFIANTS BLUETOOTH
// ==================================================

#define BLE_DEVICE_NAME "SKI_LEFT"

#define SERVICE_UUID \
"12345678-1234-1234-1234-123456789000"

#define CHARACTERISTIC_UUID \
"12345678-1234-1234-1234-123456789001"

// ==================================================
// OBJETS
// ==================================================

Adafruit_MPU6050 mpu;
TinyGPSPlus gps;
HardwareSerial GPS(2);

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
// GPS
// ==================================================

uint32_t gpsBytesReceived = 0;
uint32_t gpsCharsProcessed = 0;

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
    Serial.println("MPU6050 absent sur 0x68.");
    return false;
  }

  if (!mpu.begin(0x68, &Wire)) {
    Serial.println("Echec initialisation MPU6050.");
    return false;
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_1000_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

  Serial.println("MPU6050 initialise !");
  return true;
}

// ==================================================
// INITIALISATION BLE
// ==================================================

void initBLE() {

  Serial.println();
  Serial.println("Initialisation Bluetooth BLE...");

  BLEDevice::init(BLE_DEVICE_NAME);

  // MTU augmente pour transmettre les donnees GPS + MPU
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

  pCharacteristic->setValue("SKI_COACH_READY");

  // Demarrage service
  pService->start();

  // Publicite BLE
  BLEAdvertising *pAdvertising =
    BLEDevice::getAdvertising();

  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);

  BLEDevice::startAdvertising();

  Serial.println("BLE initialise !");
  Serial.println("Nom Bluetooth : " BLE_DEVICE_NAME);
  Serial.println("En attente du telephone...");
}

// ==================================================
// LECTURE GPS
// ==================================================

void readGPS() {

  if (!GPS_ENABLED) return;

  while (GPS.available() > 0) {

    char c = GPS.read();
    gpsBytesReceived++;

    if (gps.encode(c)) {
      gpsCharsProcessed++;
    }
  }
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

    (GPS_ENABLED && gps.location.isValid()) ? 1 : 0,

    (GPS_ENABLED && gps.location.isValid())
      ? gps.location.lat() : 0.0,

    (GPS_ENABLED && gps.location.isValid())
      ? gps.location.lng() : 0.0,

    (GPS_ENABLED && gps.altitude.isValid())
      ? gps.altitude.meters() : -1.0,

    (GPS_ENABLED && gps.speed.isValid())
      ? gps.speed.kmph() : -1.0,

    (GPS_ENABLED && gps.satellites.isValid())
      ? gps.satellites.value() : 0,

    (GPS_ENABLED && gps.hdop.isValid())
      ? gps.hdop.hdop() : -1.0
  );

  if (length <= 0 || length >= (int)sizeof(payload)) {
    Serial.println("Erreur : paquet BLE trop long !");
    return;
  }

  // Mise a jour de la caracteristique
  pCharacteristic->setValue(
    (uint8_t*)payload,
    length
  );

  // Envoi notification
  pCharacteristic->notify();
}

// ==================================================
// ENREGISTREMENT SERIE CSV
// ==================================================

void logCSV() {

  Serial.printf(
    "%lu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f,",
    millis(),
    ax, ay, az,
    gx, gy, gz,
    temperature
  );

  Serial.printf("%d,",
    (GPS_ENABLED && gps.location.isValid()) ? 1 : 0
  );

  if (GPS_ENABLED && gps.location.isValid()) {

    Serial.printf("%.6f,%.6f,",
      gps.location.lat(),
      gps.location.lng()
    );

  } else {
    Serial.print("0,0,");
  }

  Serial.printf("%.2f,",
    (GPS_ENABLED && gps.altitude.isValid())
      ? gps.altitude.meters() : -1.0
  );

  Serial.printf("%.2f,",
    (GPS_ENABLED && gps.speed.isValid())
      ? gps.speed.kmph() : -1.0
  );

  Serial.printf("%lu,",
    (GPS_ENABLED && gps.satellites.isValid())
      ? gps.satellites.value() : 0
  );

  Serial.printf("%.2f\n",
    (GPS_ENABLED && gps.hdop.isValid())
      ? gps.hdop.hdop() : -1.0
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
  Serial.println("       SKI COACH - BOITIER GAUCHE");
  Serial.println("======================================");

  // Initialisation I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(I2C_FREQUENCY);

  // Initialisation GPS
  if (GPS_ENABLED) {

    GPS.begin(
      GPS_BAUD,
      SERIAL_8N1,
      GPS_RX_PIN,
      GPS_TX_PIN
    );

    Serial.println("GPS UART2 initialise.");
  }

  // Initialisation MPU
  if (!initMPU()) {

    Serial.println("ERREUR MPU6050 !");
    while (true) {
      readGPS();
      delay(10);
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

  // Lecture continue du GPS
  readGPS();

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

    // Conservation du CSV sur le moniteur serie
    logCSV();
  }

  // Transmission BLE toutes les 50 ms
  if (now - lastBLE >= BLE_INTERVAL_MS) {

    lastBLE = now;

    sendBLEData();
  }
}
