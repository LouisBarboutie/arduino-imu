#include <SD.h>
#include <SPI.h>
#include <Adafruit_LSM9DS1.h>

const char* filename = "TEST.TXT";

Adafruit_LSM9DS1 lsm = Adafruit_LSM9DS1(); 
sensors_event_t a, m, g, temp;

const int chipSelect = 10;

void setup() {
  
  Serial.begin(9600);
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
  }

  file.print(a.acceleration.x, DEC);
  file.write(",");
  file.print(a.acceleration.y, DEC);
  file.write(",");
  file.print(a.acceleration.z, DEC);
  file.write(",");

  file.print(g.gyro.x, DEC);
  file.write(",");
  file.print(g.gyro.y, DEC);
  file.write(",");
  file.print(g.gyro.z, DEC);
  file.write(",");
  
  file.print(m.magnetic.x, DEC);
  file.write(",");
  file.print(m.magnetic.y, DEC);
  file.write(",");
  file.print(m.magnetic.z, DEC);
  file.println(",");

  file.close();

  delay(200);
}
