#pragma once

#include <cstdint>

namespace pocketops::hal {

    class Power {
    public:
        int32_t batteryLevel() const;
        int32_t batteryVoltageMv() const;
    };

}