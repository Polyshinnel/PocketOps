#include "hal/Hardware.h"
#include <M5Cardputer.h>

namespace pocketops::hal {

    void Hardware::begin() {
        auto cfg = M5.config();

        M5Cardputer.begin(cfg, true);
    }

    void Hardware::update() {
        M5Cardputer.update();
    }
}