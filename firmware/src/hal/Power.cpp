#include "hal/Power.h"

#include <M5Unified.h>

namespace pocketops::hal {

    int32_t Power::batteryLevel() const {
        return M5.Power.getBatteryLevel();
    }

    int32_t Power::batteryVoltageMv() const {
        const int32_t voltage = M5.Power.getBatteryVoltage();

        return voltage > 0 ? voltage : -1;
    }

}