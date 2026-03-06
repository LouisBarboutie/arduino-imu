#include "telemetry.hpp"

#include <Arduino.h>

#include <string.h>
#include <stdint.h>

namespace telemetry {

void send_packet(Type type, Topic topic, uint8_t* payload, size_t length) {
    const size_t HEADER_LENGTH = 2 + sizeof(unsigned long);
    uint8_t header[HEADER_LENGTH]{}; 
    header[0] = static_cast<uint8_t>(type); 
    header[1] = static_cast<uint8_t>(topic); 
    unsigned long uptime = millis();
    memcpy(&header[2], &uptime, sizeof(unsigned long));

    uint8_t end[2] = {'\r', '\n'}; 

    Serial.write(header, HEADER_LENGTH);
    Serial.write(payload, length);
    Serial.write(end, 2);
}

}
