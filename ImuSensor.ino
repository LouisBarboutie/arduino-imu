#include "Adafruit_LSM9DS1.h"
#include <Wire.h>

#include <string.h>

#include "telemetry.hpp"

// Using I2C
Adafruit_LSM9DS1 sensor = Adafruit_LSM9DS1();

void setupSensor() {
  // accelerometer (2G, 10Hz), (4G, 119Hz), (8G, 476Hz), (16G, 952Hz) available
  sensor.setupAccel(sensor.LSM9DS1_ACCELRANGE_2G, sensor.LSM9DS1_ACCELDATARATE_10HZ);

  // gyrometer: 245, 500, 2000 DPS available
  sensor.setupGyro(sensor.LSM9DS1_GYROSCALE_245DPS);

  // magnetometer: 4, 8, 12, 16 Gauss available
  sensor.setupMag(sensor.LSM9DS1_MAGGAIN_4GAUSS);
}

void setup() {
  Wire.begin();
  Serial.begin(115200);

  while (!Serial) {
    delay(1);
  }

  String msg;
  if (!sensor.begin()) {
    msg = "Error: failed to initialize LSM9DS1";
  } else {
    msg = "Initialized LSM9DS1";
  }

  uint8_t length = msg.length();
  uint8_t* buffer = new uint8_t[length + 1];
  buffer[0] = length;
  memcpy(&buffer[1], msg.c_str(), length);
  telemetry::send_packet(telemetry::Type::TEXT, telemetry::Topic::TEXT, buffer, length + 1);
  delete[] buffer;

  setupSensor();
}

void loop() {

  sensor.read();
  sensors_event_t a, m, g, temp;
  sensor.getEvent(&a, &m, &g, &temp);

  uint8_t acc_data[3 * sizeof(float)];
  memcpy(&acc_data[0 * sizeof(float)], &a.acceleration.x, sizeof(float));
  memcpy(&acc_data[1 * sizeof(float)], &a.acceleration.y, sizeof(float));
  memcpy(&acc_data[2 * sizeof(float)], &a.acceleration.z, sizeof(float));
  telemetry::send_packet(telemetry::Type::VEC3, telemetry::Topic::ACC_DATA, acc_data, 3 * sizeof(float));

  uint8_t gyr_data[3 * sizeof(float)];
  memcpy(&gyr_data[0 * sizeof(float)], &g.gyro.x, sizeof(float));
  memcpy(&gyr_data[1 * sizeof(float)], &g.gyro.y, sizeof(float));
  memcpy(&gyr_data[2 * sizeof(float)], &g.gyro.z, sizeof(float));
  telemetry::send_packet(telemetry::Type::VEC3, telemetry::Topic::GYR_DATA, gyr_data, 3 * sizeof(float));

  uint8_t mag_data[3 * sizeof(float)];
  memcpy(&mag_data[0 * sizeof(float)], &m.magnetic.x, sizeof(float));
  memcpy(&mag_data[1 * sizeof(float)], &m.magnetic.y, sizeof(float));
  memcpy(&mag_data[2 * sizeof(float)], &m.magnetic.z, sizeof(float));
  telemetry::send_packet(telemetry::Type::VEC3, telemetry::Topic::MAG_DATA, mag_data, 3 * sizeof(float));

  delay(20);
}
