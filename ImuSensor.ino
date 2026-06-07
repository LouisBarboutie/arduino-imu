#include <SD.h>
#include <SPI.h>
#include <Adafruit_LSM9DS1.h>
#include "telemetry.hpp"

const char* filename = "TEST.TXT";

Adafruit_LSM9DS1 lsm = Adafruit_LSM9DS1();
sensors_event_t a, m, g, temp;

const int chipSelect = 10;

void saveToDisk(File file, sensors_vec_t& data) {
  file.print(data.x, DEC);
  file.write(",");
  file.print(data.y, DEC);
  file.write(",");
  file.print(data.z, DEC);
  file.write(",");
}

void sendTelemetry(sensors_vec_t& data, telemetry::Topic topic) {
  uint8_t packet[3 * sizeof(float)];
  memcpy(&packet[0 * sizeof(float)], &data.x, sizeof(float));
  memcpy(&packet[1 * sizeof(float)], &data.y, sizeof(float));
  memcpy(&packet[2 * sizeof(float)], &data.z, sizeof(float));
  telemetry::send_packet(telemetry::Type::VEC3, topic, packet, 3 * sizeof(float));
}

void setup() {

  Serial.begin(115200);
  while (!Serial);

  pinMode(chipSelect, OUTPUT);
  if (!SD.begin(chipSelect)) {
    Serial.println(F("Card failed or is missing!"));
    while (true);
  }
  Serial.println(F("SD card initialised."));
  delay(500);

  if (SD.exists(filename)) {
    SD.remove(filename);
    Serial.println("File already exists, contents deleted.");
  }

  File file = SD.open(filename, FILE_WRITE);
  if (!file) {
    Serial.println(F("Error while opening file!"));
    while (true);
  }

  file.println(F("Acc X (m/s^2), Acc Y (m/s^2), Acc Z (m/s^2), Gyr X (rad/s), Gyr Y (rad/s), Gyr Z (rad/s), Mag X (uT), Mag Y (uT), Mag Z (uT)"));
  file.close();

  if (!lsm.begin()) {
    Serial.println(F("Failed to initialise LSM9DS1!"));
    while (true);
  }
  Serial.println(F("LSM9DS1 card initialised."));

  lsm.setupAccel(lsm.LSM9DS1_ACCELRANGE_2G, lsm.LSM9DS1_ACCELDATARATE_10HZ);
  lsm.setupMag(lsm.LSM9DS1_MAGGAIN_4GAUSS);
  lsm.setupGyro(lsm.LSM9DS1_GYROSCALE_245DPS);
}

void loop() {

  lsm.read();

  lsm.getEvent(&a, &m, &g, &temp);

  File file = SD.open(filename, FILE_WRITE);
  if (!file) {
    Serial.println(F("Failed to open file!"));
  } else {
    saveToDisk(file, a.acceleration);
    saveToDisk(file, g.gyro);
    saveToDisk(file, m.magnetic);
    file.write("\n");
    file.close();
  }

  sendTelemetry(a.acceleration, telemetry::Topic::ACC_DATA);
  sendTelemetry(g.gyro, telemetry::Topic::GYR_DATA);
  sendTelemetry(m.magnetic, telemetry::Topic::MAG_DATA);

  delay(20);
}
