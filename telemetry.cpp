#include "telemetry.hpp"

#include <Arduino.h>

#include <string.h>
#include <stdint.h>

namespace telemetry {

void custom() {
    uint8_t header[] = {1, 2};
    float value = random();
    uint8_t payload[sizeof(float)];
    memcpy(payload, &value, sizeof(float));
    Serial.write(header, 2);
    Serial.write(payload, sizeof(float));
    uint8_t end[2] = {'\r', '\n'}; 
    Serial.write(end, 2);
}

void writeData(int topic, float value) {
    uint8_t header[] = {1, static_cast<uint8_t>(topic)};
    Serial.write(header, 2);

    unsigned long uptime_measured = millis();
    uint8_t uptime_sent[sizeof(unsigned long)];
    memcpy(uptime_sent, &uptime_measured, sizeof(unsigned long));
    Serial.write(uptime_sent, sizeof(unsigned long));

    uint8_t payload[sizeof(float)];
    memcpy(payload, &value, sizeof(float));
    Serial.write(payload, sizeof(float));
    
    uint8_t end[2] = {'\r', '\n'}; 
    Serial.write(end, 2);
}

void writeText(int topic, const char* message, int length){

    uint8_t header[] = {0, static_cast<uint8_t>(topic), static_cast<uint8_t>(length)};
    Serial.write(header, 3);

    unsigned long uptime_measured = millis();
    uint8_t uptime_sent[sizeof(unsigned long)];
    memcpy(uptime_sent, &uptime_measured, sizeof(unsigned long));
    Serial.write(uptime_sent, sizeof(unsigned long));

    Serial.write(message, length);

    uint8_t end[2] = {'\r', '\n'}; 
    Serial.write(end, 2);
}

}
