#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <stdint.h>
#include <stddef.h>

namespace telemetry {

enum class Type : uint8_t {
    TEXT = 0,
    DATA = 1,
    VEC3 = 2,
};

enum class Topic : uint8_t {
    TEXT = 0,
    GEO_DATA = 1,
    ACC_DATA = 2,
    GYR_DATA = 3,
    MAG_DATA = 4,
};

void send_packet(Type type, Topic topic, uint8_t* payload, size_t length);

}

#endif
