#include "diagnostics/PowerDiagnostics.h"

#include <Arduino.h>

namespace pocketops::diagnostics::power {

bool Snapshot::isVoltageValid() const
{
    return voltageMv > 0;
}

bool Snapshot::isLevelValid() const
{
    return isVoltageValid() &&
           level >= 0 &&
           level <= 100;
}

Snapshot capture(const hal::Power& power)
{
    return {
        power.batteryLevel(),
        power.batteryVoltageMv()
    };
}

void print(const Snapshot& snapshot)
{
    Serial.println("=== POWER DIAGNOSTICS ===");

    if (snapshot.isLevelValid()) {
        Serial.printf(
            "Battery level: %ld %%\n",
            static_cast<long>(snapshot.level)
        );
    } else {
        Serial.println("Battery level: N/A");
    }

    if (snapshot.isVoltageValid()) {
        Serial.printf(
            "Battery voltage: %ld mV\n",
            static_cast<long>(snapshot.voltageMv)
        );
    } else {
        Serial.println("Battery voltage: N/A");
    }

    Serial.println("=========================");
}

void print(const hal::Power& power)
{
    print(capture(power));
}

}