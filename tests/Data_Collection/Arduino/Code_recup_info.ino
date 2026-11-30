
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>
#include <math.h>

// ==================================================
// CONFIGURATION ESP32
// ==================================================

// MPU-6050 : I2C
#define SDA_PIN 22
#define SCL_PIN 23
#define I2C_FREQUENCY 400000

// GPS NEO-M8N : UART2
#define GPS_RX_PIN 16  // ESP32 recoit depuis TX du GPS
#define GPS_TX_PIN 17  // ESP32 transmet vers RX du GPS
#define GPS_BAUD 9600

#define LOG_INTERVAL_MS 20  // 50 Hz

#define SERIAL_BAUD 115200
#define REPORT_INTERVAL 1000

Adafruit_MPU6050 mpu;
TinyGPSPlus gps;
HardwareSerial GPS(2);

// ==================================================
// STATISTIQUES MPU-6050
// ==================================================

uint32_t samples = 0;
uint64_t totalReadTime = 0;
uint32_t minReadTime = UINT32_MAX;
uint32_t maxReadTime = 0;

double meanTime = 0.0;
double m2Time = 0.0;

// Mesures MPU
float ax = 0, ay = 0, az = 0;
float gx = 0, gy = 0, gz = 0;
float temperature = 0;

// GPS : nombre d'octets recus et statistiques
uint32_t gpsBytesReceived = 0;
uint32_t gpsCharsProcessed = 0;
uint32_t gpsI2CErrors = 0; // Non utilise : reserve

unsigned long lastReport = 0;
unsigned long benchmarkStart = 0;
unsigned long lastLog = 0;

// ==================================================
// DETECTION I2C
// ==================================================

bool checkI2C(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

bool initMPU() {
  Serial.println("Recherche du MPU6050...");

  if (!checkI2C(0x68)) {
    if (checkI2C(0x69)) {
      Serial.println("MPU detecte a l'adresse 0x69.");
      Serial.println("Verifier la broche AD0.");
    } else {
      Serial.println("MPU6050 absent sur 0x68 et 0x69.");
    }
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
// RESET STATISTIQUES
// ==================================================

void resetStatistics() {
  samples = 0;
  totalReadTime = 0;
  minReadTime = UINT32_MAX;
  maxReadTime = 0;
  meanTime = 0.0;
  m2Time = 0.0;
}

// ==================================================
// LECTURE GPS
// ==================================================

void readGPS() {
  while (GPS.available() > 0) {
    char c = GPS.read();
    gpsBytesReceived++;

    if (gps.encode(c)) {
      gpsCharsProcessed++;
    }
  }
}

void logCSV() {
  Serial.printf(
    "%lu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f,",
    millis(),
    ax, ay, az,
    gx, gy, gz,
    temperature
  );

  // GPS
  Serial.printf("%d,", gps.location.isValid() ? 1 : 0);

  if (gps.location.isValid()) {
    Serial.printf("%.6f,%.6f,", 
      gps.location.lat(),
      gps.location.lng()
    );
  } else {
    Serial.print("0,0,");
  }

  Serial.printf("%.2f,", 
    gps.altitude.isValid() ? gps.altitude.meters() : -1.0
  );

  Serial.printf("%.2f,", 
    gps.speed.isValid() ? gps.speed.kmph() : -1.0
  );

  Serial.printf("%lu,",
    gps.satellites.isValid() ? gps.satellites.value() : 0
  );

  Serial.printf("%.2f\n",
    gps.hdop.isValid() ? gps.hdop.hdop() : -1.0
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
  Serial.println(" BENCHMARK ESP32 + MPU6050 + GPS");
  Serial.println("======================================");

  Serial.printf("I2C SDA : GPIO %d\n", SDA_PIN);
  Serial.printf("I2C SCL : GPIO %d\n", SCL_PIN);
  Serial.printf("I2C : %d Hz\n", I2C_FREQUENCY);
  Serial.printf("GPS RX ESP32 : GPIO %d\n", GPS_RX_PIN);
  Serial.printf("GPS TX ESP32 : GPIO %d\n", GPS_TX_PIN);
  Serial.printf("GPS UART : %d bauds\n", GPS_BAUD);

  // Initialisation I2C
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(I2C_FREQUENCY);

  // Initialisation GPS sur UART2
  GPS.begin(
    GPS_BAUD,
    SERIAL_8N1,
    GPS_RX_PIN,
    GPS_TX_PIN
  );

  if (!initMPU()) {
    Serial.println("Verifier les fils et l'alimentation.");
    while (true) {
      readGPS();
      delay(10);
    }
  }

  Serial.println();
  Serial.println("Demarrage du benchmark...");
  Serial.println("Rapport toutes les secondes.");
  Serial.println("Le GPS peut necessiter du temps pour obtenir");
  Serial.println("une position valide, surtout en interieur.");

  resetStatistics();
  benchmarkStart = millis();
  lastReport = benchmarkStart;

  Serial.println("time_ms,ax,ay,az,gx,gy,gz,temp,"
  "gps_valid,latitude,longitude,altitude,"
  "speed_kmh,satellites,hdop");
}

// ==================================================
// BOUCLE PRINCIPALE
// ==================================================

void loop() {

  // Lecture GPS en continu
  readGPS();

  unsigned long now = millis();

  // Acquisition toutes les 20 ms
  if (now - lastLog >= LOG_INTERVAL_MS) {

    lastLog = now;

    // Lecture MPU6050
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);

    // Stockage des mesures
    ax = accel.acceleration.x;
    ay = accel.acceleration.y;
    az = accel.acceleration.z;

    gx = gyro.gyro.x;
    gy = gyro.gyro.y;
    gz = gyro.gyro.z;

    temperature = temp.temperature;

    // Enregistrement CSV via le port série
    logCSV();
  }
}
