#pragma once

#include <cstdint>
#include "hal/KeyEvent.h"

namespace pocketops::hal {

    class Keyboard {
    public:
        void update();

        bool pollEvent(PhysicalKeyEvent& event);

        uint64_t current() const;
        uint64_t previous() const;

        uint64_t pressed() const;
        uint64_t released() const;
        uint64_t changed() const;

    private:
        uint64_t _current = 0;
        uint64_t _previous = 0;

        uint64_t _pendingPressed = 0;
        uint64_t _pendingReleased = 0;

        uint32_t _timestamp = 0;
    };

}