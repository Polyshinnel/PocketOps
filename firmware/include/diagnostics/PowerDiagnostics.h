#pragma once

#include <cstdint>
#include "hal/Power.h"

namespace pocketops::diagnostics::power {

struct Snapshot {
    int32_t level;
    int32_t voltageMv;

    bool isLevelValid() const;
    bool isVoltageValid() const;
};

Snapshot capture(const hal::Power& power);

void print(const Snapshot& snapshot);
void print(const hal::Power& power);

}