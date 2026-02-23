#ifndef TELEMETRY_H
#define TELEMETRY_H

namespace telemetry {

void custom();
void writeData(int topic, float value);
void writeText(int topic, const char* message, int length);

}

#endif
