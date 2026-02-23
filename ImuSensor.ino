#include <Adafruit_LSM9DS1.h>
#include <Wire.h>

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

  if (!sensor.begin()) {
    Serial.println("Error: failed to initialize LSM9DS1");
  }
  Serial.println("Initialized LSM9DS1");

  setupSensor();
}

void loop() {

  sensor.read();
  sensors_event_t a, m, g, temp;
  sensor.getEvent(&a, &m, &g, &temp);

  Serial.print("Accelerometer: ");
  Serial.print("a_x="); Serial.print(a.acceleration.x); Serial.print(" m/s^2\t");
  Serial.print("a_y="); Serial.print(a.acceleration.y); Serial.print(" m/s^2\t");
  Serial.print("a_z="); Serial.print(a.acceleration.z); Serial.print(" m/s^2\t");
  Serial.println();

  Serial.print("Gyrometer: ");
  Serial.print("g_x="); Serial.print(g.gyro.x); Serial.print(" rad/s\t");
  Serial.print("g_y="); Serial.print(g.gyro.y); Serial.print(" rad/s\t");
  Serial.print("g_z="); Serial.print(g.gyro.z); Serial.print(" rad/s\t");
  Serial.println();

  Serial.print("Magnetometer: ");
  Serial.print("m_x="); Serial.print(m.magnetic.x); Serial.print(" uT\t");
  Serial.print("m_y="); Serial.print(m.magnetic.y); Serial.print(" uT\t");
  Serial.print("m_z="); Serial.print(m.magnetic.z); Serial.print(" uT\t");
  Serial.println();

  delay(200);
}
